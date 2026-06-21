#include "PBDFriendlyNPC.h"

#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"

APBDFriendlyNPC::APBDFriendlyNPC()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;
	SetReplicateMovement(true);

	GetCapsuleComponent()->InitCapsuleSize(38.f, 88.f);
	GetCharacterMovement()->MaxWalkSpeed = 120.f;

	BodyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FriendlyBody"));
	BodyMesh->SetupAttachment(GetCapsuleComponent());
	BodyMesh->SetRelativeLocation(FVector(0.f, 0.f, -38.f));
	BodyMesh->SetRelativeScale3D(FVector(0.7f, 0.7f, 1.35f));
	BodyMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	BodyMesh->SetHiddenInGame(true);

	HeadMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FriendlyHead"));
	HeadMesh->SetupAttachment(GetCapsuleComponent());
	HeadMesh->SetRelativeLocation(FVector(0.f, 0.f, 64.f));
	HeadMesh->SetRelativeScale3D(FVector(0.32f, 0.32f, 0.32f));
	HeadMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	HeadMesh->SetHiddenInGame(true);

	MarkerMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FriendlyMarker"));
	MarkerMesh->SetupAttachment(GetCapsuleComponent());
	MarkerMesh->SetRelativeLocation(FVector(0.f, 0.f, 118.f));
	MarkerMesh->SetRelativeScale3D(FVector(0.18f, 0.18f, 0.18f));
	MarkerMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	static ConstructorHelpers::FObjectFinder<USkeletalMesh> FriendlyHumanMesh(TEXT("/Game/Characters/Mannequins/Meshes/SKM_Quinn_Simple.SKM_Quinn_Simple"));
	if (FriendlyHumanMesh.Succeeded())
	{
		GetMesh()->SetSkeletalMesh(FriendlyHumanMesh.Object);
		GetMesh()->SetRelativeLocation(FVector(0.f, 0.f, -92.f));
		GetMesh()->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
	}
	if (CylinderMesh.Succeeded())
	{
		BodyMesh->SetStaticMesh(CylinderMesh.Object);
	}
	if (SphereMesh.Succeeded())
	{
		HeadMesh->SetStaticMesh(SphereMesh.Object);
		MarkerMesh->SetStaticMesh(SphereMesh.Object);
	}

	PatrolPhase = FMath::FRandRange(0.f, 6.28f);
}

void APBDFriendlyNPC::BeginPlay()
{
	Super::BeginPlay();
	HomeLocation = GetActorLocation();
	ApplyVisualMaterials();
}

void APBDFriendlyNPC::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!HasAuthority())
	{
		return;
	}

	PatrolPhase += DeltaSeconds * 0.8f;
	const FVector Offset(0.f, FMath::Sin(PatrolPhase) * 320.f, 0.f);
	const FVector Target = HomeLocation + Offset;
	const FVector Current = GetActorLocation();
	const FVector Next = FMath::VInterpTo(Current, Target, DeltaSeconds, 1.8f);
	const FVector Direction = (Next - Current).GetSafeNormal2D();
	SetActorLocation(Next, true);
	if (!Direction.IsNearlyZero())
	{
		SetActorRotation(Direction.Rotation());
	}
}

void APBDFriendlyNPC::ApplyVisualMaterials()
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

	ApplyColor(BodyMesh, FLinearColor(0.05f, 0.65f, 0.28f));
	ApplyColor(HeadMesh, FLinearColor(0.08f, 0.9f, 0.42f));
	ApplyColor(MarkerMesh, FLinearColor(0.0f, 1.f, 0.55f));
}
