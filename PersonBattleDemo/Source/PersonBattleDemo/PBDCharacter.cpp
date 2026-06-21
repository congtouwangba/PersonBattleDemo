#include "PBDCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/DamageEvents.h"
#include "Engine/StaticMesh.h"
#include "Engine/SkeletalMesh.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerStart.h"
#include "GameFramework/PlayerState.h"
#include "InputCoreTypes.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "Net/UnrealNetwork.h"
#include "PBDEnemyCharacter.h"
#include "PBDGameMode.h"
#include "PBDGameState.h"
#include "PBDPlayerState.h"

APBDCharacter::APBDCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;
	SetReplicateMovement(true);

	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);
	GetCapsuleComponent()->SetCollisionProfileName(TEXT("Pawn"));
	GetCharacterMovement()->MaxWalkSpeed = 650.f;
	GetCharacterMovement()->JumpZVelocity = 520.f;
	GetCharacterMovement()->AirControl = 0.45f;
	bUseControllerRotationYaw = true;

	FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
	FirstPersonCamera->SetRelativeLocation(FVector(-10.f, 0.f, 74.f));
	FirstPersonCamera->bUsePawnControlRotation = true;

	BodyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("NetworkBody"));
	BodyMesh->SetupAttachment(GetCapsuleComponent());
	BodyMesh->SetRelativeLocation(FVector(0.f, 0.f, -38.f));
	BodyMesh->SetRelativeScale3D(FVector(0.75f, 0.75f, 1.55f));
	BodyMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	BodyMesh->SetOwnerNoSee(true);
	BodyMesh->SetHiddenInGame(true);

	HeadMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RemoteHead"));
	HeadMesh->SetupAttachment(GetCapsuleComponent());
	HeadMesh->SetRelativeLocation(FVector(0.f, 0.f, 68.f));
	HeadMesh->SetRelativeScale3D(FVector(0.36f, 0.36f, 0.36f));
	HeadMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	HeadMesh->SetOwnerNoSee(true);
	HeadMesh->SetHiddenInGame(true);

	RemoteRifleMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RemoteRifle"));
	RemoteRifleMesh->SetupAttachment(GetCapsuleComponent());
	RemoteRifleMesh->SetRelativeLocation(FVector(50.f, 22.f, 28.f));
	RemoteRifleMesh->SetRelativeScale3D(FVector(0.52f, 0.12f, 0.12f));
	RemoteRifleMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	RemoteRifleMesh->SetOwnerNoSee(true);

	GunMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GunMesh"));
	GunMesh->SetupAttachment(FirstPersonCamera);
	GunMesh->SetRelativeLocation(FVector(58.f, 24.f, -28.f));
	GunMesh->SetRelativeRotation(FRotator(0.f, 0.f, 0.f));
	GunMesh->SetRelativeScale3D(FVector(0.54f, 0.16f, 0.18f));
	GunMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GunMesh->SetOnlyOwnerSee(true);

	BarrelMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BarrelMesh"));
	BarrelMesh->SetupAttachment(FirstPersonCamera);
	BarrelMesh->SetRelativeLocation(FVector(98.f, 24.f, -25.f));
	BarrelMesh->SetRelativeRotation(FRotator(0.f, 90.f, 0.f));
	BarrelMesh->SetRelativeScale3D(FVector(0.09f, 0.09f, 0.7f));
	BarrelMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	BarrelMesh->SetOnlyOwnerSee(true);

	GripMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GripMesh"));
	GripMesh->SetupAttachment(FirstPersonCamera);
	GripMesh->SetRelativeLocation(FVector(48.f, 31.f, -42.f));
	GripMesh->SetRelativeRotation(FRotator(-18.f, 0.f, 0.f));
	GripMesh->SetRelativeScale3D(FVector(0.13f, 0.12f, 0.34f));
	GripMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GripMesh->SetOnlyOwnerSee(true);

	SightMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SightMesh"));
	SightMesh->SetupAttachment(FirstPersonCamera);
	SightMesh->SetRelativeLocation(FVector(62.f, 24.f, -13.f));
	SightMesh->SetRelativeScale3D(FVector(0.23f, 0.08f, 0.08f));
	SightMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SightMesh->SetOnlyOwnerSee(true);

	MuzzleMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MuzzleMesh"));
	MuzzleMesh->SetupAttachment(FirstPersonCamera);
	MuzzleMesh->SetRelativeLocation(FVector(132.f, 24.f, -25.f));
	MuzzleMesh->SetRelativeRotation(FRotator(0.f, 90.f, 0.f));
	MuzzleMesh->SetRelativeScale3D(FVector(0.14f, 0.14f, 0.12f));
	MuzzleMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	MuzzleMesh->SetOnlyOwnerSee(true);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	static ConstructorHelpers::FObjectFinder<USkeletalMesh> PlayerMesh(TEXT("/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple.SKM_Manny_Simple"));
	if (PlayerMesh.Succeeded())
	{
		GetMesh()->SetSkeletalMesh(PlayerMesh.Object);
		GetMesh()->SetRelativeLocation(FVector(0.f, 0.f, -96.f));
		GetMesh()->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
		GetMesh()->SetOwnerNoSee(true);
	}
	if (CylinderMesh.Succeeded())
	{
		BodyMesh->SetStaticMesh(CylinderMesh.Object);
	}
	if (CubeMesh.Succeeded())
	{
		RemoteRifleMesh->SetStaticMesh(CubeMesh.Object);
		GunMesh->SetStaticMesh(CubeMesh.Object);
		GripMesh->SetStaticMesh(CubeMesh.Object);
		SightMesh->SetStaticMesh(CubeMesh.Object);
	}
	if (SphereMesh.Succeeded())
	{
		HeadMesh->SetStaticMesh(SphereMesh.Object);
	}
	if (CylinderMesh.Succeeded())
	{
		BarrelMesh->SetStaticMesh(CylinderMesh.Object);
		MuzzleMesh->SetStaticMesh(CylinderMesh.Object);
	}

	MaxHealth = 100.f;
	Health = MaxHealth;
	WeaponDamage = 55.f;
	WeaponRange = 6000.f;
	FireCooldown = 0.18f;
	TurnSensitivity = 0.32f;
	LookSensitivity = 0.24f;
	LastFireTime = -1000.0;
}

void APBDCharacter::BeginPlay()
{
	Super::BeginPlay();
	Health = MaxHealth;
	ApplyVisualMaterials();

	if (HasAuthority())
	{
		RespawnAtStart();
	}
}

void APBDCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (HasAuthority() && GetActorLocation().Z < -400.f)
	{
		RespawnAtStart();
	}

	PollKeyboardMovement();
}

void APBDCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAxis(TEXT("Turn"), this, &APBDCharacter::Turn);
	PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &APBDCharacter::LookUp);
	PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ACharacter::Jump);
	PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ACharacter::StopJumping);
	PlayerInputComponent->BindAction(TEXT("Fire"), IE_Pressed, this, &APBDCharacter::Fire);
}

void APBDCharacter::PollKeyboardMovement()
{
	if (!IsLocallyControlled() || !IsAlive())
	{
		return;
	}

	const APBDGameState* PBDGameState = GetWorld() ? GetWorld()->GetGameState<APBDGameState>() : nullptr;
	if (!PBDGameState || !PBDGameState->bMatchStarted)
	{
		return;
	}

	APlayerController* PlayerController = Cast<APlayerController>(Controller);
	if (!PlayerController)
	{
		return;
	}

	const float Forward =
		(PlayerController->IsInputKeyDown(EKeys::W) ? 1.f : 0.f) +
		(PlayerController->IsInputKeyDown(EKeys::S) ? -1.f : 0.f);
	const float Right =
		(PlayerController->IsInputKeyDown(EKeys::D) ? 1.f : 0.f) +
		(PlayerController->IsInputKeyDown(EKeys::A) ? -1.f : 0.f);

	MoveForward(Forward);
	MoveRight(Right);

	if (PlayerController->IsInputKeyDown(EKeys::SpaceBar))
	{
		Jump();
	}
	else
	{
		StopJumping();
	}
}

void APBDCharacter::MoveForward(float Value)
{
	if (Controller && Value != 0.f && IsAlive())
	{
		const FRotator YawRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);
		AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Value);
	}
}

void APBDCharacter::MoveRight(float Value)
{
	if (Controller && Value != 0.f && IsAlive())
	{
		const FRotator YawRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);
		AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Value);
	}
}

void APBDCharacter::Turn(float Value)
{
	AddControllerYawInput(Value * TurnSensitivity);
}

void APBDCharacter::LookUp(float Value)
{
	AddControllerPitchInput(Value * LookSensitivity);
}

bool APBDCharacter::IsAlive() const
{
	return Health > 0.f;
}

void APBDCharacter::Fire()
{
	if (!IsAlive())
	{
		return;
	}

	const APBDGameState* PBDGameState = GetWorld() ? GetWorld()->GetGameState<APBDGameState>() : nullptr;
	if (!PBDGameState || !PBDGameState->bMatchStarted)
	{
		return;
	}

	const double Now = GetWorld()->GetTimeSeconds();
	if (Now - LastFireTime < FireCooldown)
	{
		return;
	}
	LastFireTime = Now;

	const FVector Start = FirstPersonCamera->GetComponentLocation();
	const FVector Direction = FirstPersonCamera->GetForwardVector();
	ServerFire(Start, Direction);
}

void APBDCharacter::ServerFire_Implementation(FVector_NetQuantize TraceStart, FVector_NetQuantizeNormal ShotDirection)
{
	if (!IsAlive())
	{
		return;
	}

	const FVector End = TraceStart + FVector(ShotDirection) * WeaponRange;

	FCollisionQueryParams Params(SCENE_QUERY_STAT(PBDWeaponTrace), true, this);
	Params.AddIgnoredActor(this);

	TArray<FHitResult> PawnHits;
	FHitResult BestEnemyHit;
	APBDEnemyCharacter* HitEnemy = nullptr;
	APBDCharacter* HitPlayer = nullptr;
	FHitResult BestPlayerHit;
	GetWorld()->SweepMultiByChannel(PawnHits, TraceStart, End, FQuat::Identity, ECC_Pawn, FCollisionShape::MakeSphere(45.f), Params);
	for (const FHitResult& PawnHit : PawnHits)
	{
		APBDEnemyCharacter* Enemy = Cast<APBDEnemyCharacter>(PawnHit.GetActor());
		if (Enemy)
		{
			HitEnemy = Enemy;
			BestEnemyHit = PawnHit;
			break;
		}

		APBDCharacter* OtherPlayer = Cast<APBDCharacter>(PawnHit.GetActor());
		if (OtherPlayer && OtherPlayer != this && OtherPlayer->IsAlive())
		{
			const APBDPlayerState* MyState = GetPlayerState<APBDPlayerState>();
			const APBDPlayerState* OtherState = OtherPlayer->GetPlayerState<APBDPlayerState>();
			if (!MyState || !OtherState || MyState->TeamIndex == 0 || OtherState->TeamIndex == 0 || MyState->TeamIndex != OtherState->TeamIndex)
			{
				HitPlayer = OtherPlayer;
				BestPlayerHit = PawnHit;
				break;
			}
		}
	}

	if (HitEnemy)
	{
		const FVector TraceEnd = BestEnemyHit.ImpactPoint.IsNearlyZero() ? HitEnemy->GetActorLocation() : BestEnemyHit.ImpactPoint;
		MulticastFireFX(TraceStart, TraceEnd);
		UGameplayStatics::ApplyPointDamage(HitEnemy, WeaponDamage, FVector(ShotDirection), BestEnemyHit, Controller, this, nullptr);
		return;
	}

	if (HitPlayer)
	{
		const FVector TraceEnd = BestPlayerHit.ImpactPoint.IsNearlyZero() ? HitPlayer->GetActorLocation() : BestPlayerHit.ImpactPoint;
		MulticastFireFX(TraceStart, TraceEnd);
		UGameplayStatics::ApplyPointDamage(HitPlayer, WeaponDamage, FVector(ShotDirection), BestPlayerHit, Controller, this, nullptr);
		return;
	}

	FHitResult Hit;
	GetWorld()->LineTraceSingleByChannel(Hit, TraceStart, End, ECC_Visibility, Params);
	const FVector TraceEnd = Hit.bBlockingHit ? Hit.ImpactPoint : End;
	MulticastFireFX(TraceStart, TraceEnd);

	if (Hit.GetActor())
	{
		UGameplayStatics::ApplyPointDamage(Hit.GetActor(), WeaponDamage, FVector(ShotDirection), Hit, Controller, this, nullptr);
	}
}

void APBDCharacter::MulticastFireFX_Implementation(FVector_NetQuantize TraceStart, FVector_NetQuantize TraceEnd)
{
	DrawDebugLine(GetWorld(), TraceStart, TraceEnd, FColor::Cyan, false, 0.08f, 0, 3.f);
}

float APBDCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	if (!HasAuthority() || !IsAlive() || DamageAmount <= 0.f)
	{
		return 0.f;
	}

	const float AppliedDamage = FMath::Min(Health, DamageAmount);
	Health -= AppliedDamage;

	if (Health <= 0.f)
	{
		HandleDeath(EventInstigator);
	}

	return AppliedDamage;
}

void APBDCharacter::HandleDeath(AController* KillerController)
{
	if (HasAuthority())
	{
		if (APBDGameMode* GameMode = GetWorld() ? GetWorld()->GetAuthGameMode<APBDGameMode>() : nullptr)
		{
			GameMode->HandlePlayerKilled(this, KillerController);
		}
	}

	GetCharacterMovement()->DisableMovement();
	SetActorEnableCollision(false);

	FTimerHandle RespawnTimer;
	GetWorldTimerManager().SetTimer(RespawnTimer, this, &APBDCharacter::RespawnAtStart, 2.0f, false);
}

void APBDCharacter::RespawnAtStart()
{
	if (!HasAuthority())
	{
		return;
	}

	TArray<AActor*> Starts;
	UGameplayStatics::GetAllActorsOfClass(this, APlayerStart::StaticClass(), Starts);
	const TArray<FVector> ArenaSpawns = {
		FVector(-2150.f, -360.f, 180.f),
		FVector(-2150.f, 360.f, 180.f),
		FVector(2150.f, 360.f, 180.f),
		FVector(2150.f, -360.f, 180.f)
	};

	if (ArenaSpawns.Num() > 0)
	{
		const APBDPlayerState* PBDPlayerState = GetPlayerState<APBDPlayerState>();
		const int32 PlayerId = GetPlayerState() ? GetPlayerState()->GetPlayerId() : FMath::Rand();
		int32 Index = FMath::Abs(PlayerId) % 2;
		if (PBDPlayerState && PBDPlayerState->TeamIndex == 2)
		{
			Index += 2;
		}
		const bool bOrangeSide = PBDPlayerState && PBDPlayerState->TeamIndex == 2;
		SetActorLocation(ArenaSpawns[Index]);
		SetActorRotation(bOrangeSide ? FRotator(0.f, 180.f, 0.f) : FRotator::ZeroRotator);
		if (Controller)
		{
			Controller->SetControlRotation(GetActorRotation());
		}
	}
	else if (Starts.Num() > 0)
	{
		const int32 Index = FMath::RandRange(0, Starts.Num() - 1);
		FVector SafeLocation = Starts[Index]->GetActorLocation() + FVector(0.f, 0.f, 90.f);
		SafeLocation.X = FMath::Clamp(SafeLocation.X, -1800.f, 1800.f);
		SafeLocation.Y = FMath::Clamp(SafeLocation.Y, -1800.f, 1800.f);
		SafeLocation.Z = FMath::Max(SafeLocation.Z, 180.f);
		SetActorLocation(SafeLocation);
		SetActorRotation(Starts[Index]->GetActorRotation());
	}
	else
	{
		SetActorLocation(FVector(0.f, 0.f, 180.f));
		SetActorRotation(FRotator::ZeroRotator);
	}

	Health = MaxHealth;
	SetActorEnableCollision(true);
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);
}

void APBDCharacter::OnRep_Health()
{
}

void APBDCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(APBDCharacter, Health);
}

void APBDCharacter::ApplyVisualMaterials()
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

	ApplyColor(BodyMesh, FLinearColor(0.05f, 0.42f, 0.85f));
	ApplyColor(HeadMesh, FLinearColor(0.0f, 0.85f, 1.f));
	ApplyColor(RemoteRifleMesh, FLinearColor(0.06f, 0.07f, 0.09f));
	ApplyColor(GunMesh, FLinearColor(0.06f, 0.07f, 0.09f));
	ApplyColor(BarrelMesh, FLinearColor(0.6f, 0.72f, 0.82f));
	ApplyColor(GripMesh, FLinearColor(0.025f, 0.03f, 0.04f));
	ApplyColor(SightMesh, FLinearColor(0.0f, 0.8f, 1.f));
	ApplyColor(MuzzleMesh, FLinearColor(1.f, 0.55f, 0.08f));
}
