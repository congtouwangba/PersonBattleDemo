#include "PBDEnemyCharacter.h"

#include "AIController.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/DamageEvents.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "Net/UnrealNetwork.h"
#include "PBDCharacter.h"
#include "PBDGameMode.h"

APBDEnemyCharacter::APBDEnemyCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;
	SetReplicateMovement(true);

	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	AIControllerClass = AAIController::StaticClass();

	GetCapsuleComponent()->InitCapsuleSize(44.f, 88.f);
	GetCharacterMovement()->MaxWalkSpeed = 360.f;

	EnemyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("EnemyMesh"));
	EnemyMesh->SetupAttachment(GetCapsuleComponent());
	EnemyMesh->SetRelativeLocation(FVector(0.f, 0.f, -38.f));
	EnemyMesh->SetRelativeScale3D(FVector(0.9f, 0.9f, 1.45f));
	EnemyMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	EnemyMesh->SetHiddenInGame(true);

	CoreMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CoreMesh"));
	CoreMesh->SetupAttachment(GetCapsuleComponent());
	CoreMesh->SetRelativeLocation(FVector(0.f, 0.f, 8.f));
	CoreMesh->SetRelativeScale3D(FVector(0.42f, 0.42f, 0.42f));
	CoreMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> ConeMesh(TEXT("/Engine/BasicShapes/Cone.Cone"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	static ConstructorHelpers::FObjectFinder<USkeletalMesh> EnemyHumanMesh(TEXT("/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple.SKM_Manny_Simple"));
	if (EnemyHumanMesh.Succeeded())
	{
		GetMesh()->SetSkeletalMesh(EnemyHumanMesh.Object);
		GetMesh()->SetRelativeLocation(FVector(0.f, 0.f, -92.f));
		GetMesh()->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
		GetMesh()->SetRelativeScale3D(FVector(1.05f));
	}
	if (ConeMesh.Succeeded())
	{
		EnemyMesh->SetStaticMesh(ConeMesh.Object);
	}
	if (SphereMesh.Succeeded())
	{
		CoreMesh->SetStaticMesh(SphereMesh.Object);
	}

	MaxHealth = 90.f;
	Health = MaxHealth;
	AttackDamage = 18.f;
	AttackRange = 150.f;
	AttackCooldown = 1.0f;
	ChaseSpeed = 420.f;
	LastAttackTime = -1000.0;
}

void APBDEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	Health = MaxHealth;
	GetCharacterMovement()->MaxWalkSpeed = ChaseSpeed;
	ApplyVisualMaterials();
}

void APBDEnemyCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!HasAuthority() || Health <= 0.f)
	{
		return;
	}

	AActor* Target = FindTarget();
	if (!Target)
	{
		return;
	}

	const float Distance = FVector::Dist(Target->GetActorLocation(), GetActorLocation());
	if (Distance <= AttackRange)
	{
		Attack(Target);
		return;
	}

	const FVector Direction = (Target->GetActorLocation() - GetActorLocation()).GetSafeNormal2D();
	AddMovementInput(Direction, 1.f);
	SetActorRotation(Direction.Rotation());
}

AActor* APBDEnemyCharacter::FindTarget() const
{
	AActor* BestTarget = nullptr;
	float BestDistanceSq = TNumericLimits<float>::Max();

	TArray<AActor*> Players;
	UGameplayStatics::GetAllActorsOfClass(this, APBDCharacter::StaticClass(), Players);
	for (AActor* Player : Players)
	{
		const APBDCharacter* Character = Cast<APBDCharacter>(Player);
		if (!Character || !Character->IsAlive())
		{
			continue;
		}

		const float DistanceSq = FVector::DistSquared(Player->GetActorLocation(), GetActorLocation());
		if (DistanceSq < BestDistanceSq)
		{
			BestDistanceSq = DistanceSq;
			BestTarget = Player;
		}
	}

	return BestTarget;
}

void APBDEnemyCharacter::Attack(AActor* Target)
{
	const double Now = GetWorld()->GetTimeSeconds();
	if (Now - LastAttackTime < AttackCooldown)
	{
		return;
	}
	LastAttackTime = Now;

	UGameplayStatics::ApplyDamage(Target, AttackDamage, GetController(), this, nullptr);
}

float APBDEnemyCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	if (!HasAuthority() || Health <= 0.f || DamageAmount <= 0.f)
	{
		return 0.f;
	}

	const float AppliedDamage = FMath::Min(Health, DamageAmount);
	Health -= AppliedDamage;

	if (Health <= 0.f)
	{
		Die(EventInstigator);
	}

	return AppliedDamage;
}

void APBDEnemyCharacter::Die(AController* KillerController)
{
	if (APBDGameMode* GameMode = GetWorld()->GetAuthGameMode<APBDGameMode>())
	{
		GameMode->HandleEnemyKilled(this, KillerController);
	}

	Destroy();
}

void APBDEnemyCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(APBDEnemyCharacter, Health);
}

void APBDEnemyCharacter::ApplyVisualMaterials()
{
	UMaterialInterface* BaseMaterial = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	if (!BaseMaterial)
	{
		return;
	}

	auto ApplyColor = [BaseMaterial](UStaticMeshComponent* Mesh, const FLinearColor& Color)
	{
		if (!Mesh)
		{
			return;
		}

		UMaterialInstanceDynamic* Material = UMaterialInstanceDynamic::Create(BaseMaterial, Mesh);
		Material->SetVectorParameterValue(TEXT("Color"), Color);
		Mesh->SetMaterial(0, Material);
	};

	ApplyColor(EnemyMesh, FLinearColor(0.82f, 0.05f, 0.03f));
	ApplyColor(CoreMesh, FLinearColor(1.f, 0.45f, 0.0f));
}
