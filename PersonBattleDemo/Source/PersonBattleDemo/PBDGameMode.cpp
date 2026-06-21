#include "PBDGameMode.h"

#include "GameFramework/PlayerStart.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerState.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "PBDCharacter.h"
#include "PBDEnemyCharacter.h"
#include "PBDFriendlyNPC.h"
#include "PBDGameState.h"
#include "PBDHUD.h"
#include "PBDPlayerController.h"
#include "PBDPlayerState.h"

APBDGameMode::APBDGameMode()
{
	DefaultPawnClass = APBDCharacter::StaticClass();
	GameStateClass = APBDGameState::StaticClass();
	PlayerStateClass = APBDPlayerState::StaticClass();
	PlayerControllerClass = APBDPlayerController::StaticClass();
	HUDClass = APBDHUD::StaticClass();

	EnemiesToSpawn = 14;
	TargetKills = 8;
	ScoreToWin = 10;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderAsset(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> MaterialAsset(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));

	CubeMesh = CubeAsset.Succeeded() ? CubeAsset.Object : nullptr;
	CylinderMesh = CylinderAsset.Succeeded() ? CylinderAsset.Object : nullptr;
	ArenaMaterial = MaterialAsset.Succeeded() ? MaterialAsset.Object : nullptr;
}

void APBDGameMode::BeginPlay()
{
	Super::BeginPlay();

	ClearTemplateGeometry();
	BuildArena();
	SpawnFriendlyNPCs();

	if (APBDGameState* PBDGameState = GetGameState<APBDGameState>())
	{
		PBDGameState->TargetKills = TargetKills;
		PBDGameState->ScoreToWin = ScoreToWin;
	}
}

void APBDGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);
	PlacePlayerInArena(NewPlayer);
}

void APBDGameMode::ClearTemplateGeometry()
{
	TArray<AActor*> MeshActors;
	UGameplayStatics::GetAllActorsOfClass(this, AStaticMeshActor::StaticClass(), MeshActors);
	for (AActor* Actor : MeshActors)
	{
		if (Actor)
		{
			Actor->Destroy();
		}
	}
}

void APBDGameMode::StartDemoMatch()
{
	APBDGameState* PBDGameState = GetGameState<APBDGameState>();
	if (!PBDGameState || PBDGameState->bMatchStarted)
	{
		return;
	}

	int32 ReadyPlayers = 0;
	int32 TotalPlayers = 0;
	for (APlayerState* PlayerState : PBDGameState->PlayerArray)
	{
		if (APBDPlayerState* PBDPlayerState = Cast<APBDPlayerState>(PlayerState))
		{
			++TotalPlayers;
			if (PBDPlayerState->TeamIndex != 0 && PBDPlayerState->bReady)
			{
				++ReadyPlayers;
			}
		}
	}

	if (ReadyPlayers < 2)
	{
		return;
	}

	for (APlayerState* PlayerState : PBDGameState->PlayerArray)
	{
		if (APBDPlayerState* PBDPlayerState = Cast<APBDPlayerState>(PlayerState))
		{
			if (PBDPlayerState->TeamIndex == 0)
			{
				PBDPlayerState->SetTeam(PBDPlayerState->GetPlayerId() % 2 == 0 ? 1 : 2);
				PBDPlayerState->SetReady(true);
			}
		}
	}

	PBDGameState->bMatchStarted = true;
	PBDGameState->bGameWon = false;
	PBDGameState->EnemiesKilled = 0;
	PBDGameState->BlueScore = 0;
	PBDGameState->OrangeScore = 0;
	PBDGameState->WinningTeam = 0;
	PBDGameState->WinnerName = TEXT("");
	SpawnInitialEnemies();
}

void APBDGameMode::BuildArena()
{
	// Clean, symmetrical three-lane arena: readable spawns, mid objective, two flank lanes.
	const FLinearColor FloorColor(0.025f, 0.03f, 0.04f);
	const FLinearColor WallColor(0.055f, 0.065f, 0.08f);
	const FLinearColor CoverColor(0.12f, 0.13f, 0.15f);
	const FLinearColor BlueColor(0.0f, 0.42f, 1.f);
	const FLinearColor OrangeColor(1.f, 0.35f, 0.05f);

	SpawnArenaCube(FVector(0.f, 0.f, -80.f), FVector(48.f, 34.f, 1.6f), FloorColor, TEXT("ArenaFloor"));
	SpawnArenaCube(FVector(0.f, 2050.f, 210.f), FVector(50.f, 1.1f, 4.8f), WallColor, TEXT("NorthBoundary"));
	SpawnArenaCube(FVector(0.f, -2050.f, 210.f), FVector(50.f, 1.1f, 4.8f), WallColor, TEXT("SouthBoundary"));
	SpawnArenaCube(FVector(2450.f, 0.f, 210.f), FVector(1.1f, 42.f, 4.8f), WallColor, TEXT("EastBoundary"));
	SpawnArenaCube(FVector(-2450.f, 0.f, 210.f), FVector(1.1f, 42.f, 4.8f), WallColor, TEXT("WestBoundary"));

	SpawnArenaCube(FVector(-1900.f, 0.f, 8.f), FVector(6.f, 7.f, 0.25f), BlueColor, TEXT("BlueSpawn"));
	SpawnArenaCube(FVector(1900.f, 0.f, 8.f), FVector(6.f, 7.f, 0.25f), OrangeColor, TEXT("OrangeSpawn"));
	SpawnArenaCube(FVector(-2220.f, 0.f, 150.f), FVector(0.7f, 11.f, 3.1f), FLinearColor(0.02f, 0.1f, 0.22f), TEXT("BlueSpawnWall"));
	SpawnArenaCube(FVector(2220.f, 0.f, 150.f), FVector(0.7f, 11.f, 3.1f), FLinearColor(0.22f, 0.07f, 0.02f), TEXT("OrangeSpawnWall"));

	SpawnArenaCube(FVector(0.f, 0.f, 38.f), FVector(6.f, 6.f, 0.8f), FLinearColor(0.08f, 0.1f, 0.13f), TEXT("CentralPoint"));
	SpawnArenaCylinder(FVector(0.f, 0.f, 205.f), FVector(1.1f, 1.1f, 3.3f), FLinearColor(0.0f, 0.78f, 1.f), TEXT("CentralBeacon"));

	// Two long dividers shape clear north/mid/south lanes but leave entrances at spawn and mid.
	SpawnArenaCube(FVector(-760.f, 650.f, 105.f), FVector(7.5f, 0.75f, 2.0f), WallColor, TEXT("NorthDividerA"));
	SpawnArenaCube(FVector(760.f, 650.f, 105.f), FVector(7.5f, 0.75f, 2.0f), WallColor, TEXT("NorthDividerB"));
	SpawnArenaCube(FVector(-760.f, -650.f, 105.f), FVector(7.5f, 0.75f, 2.0f), WallColor, TEXT("SouthDividerA"));
	SpawnArenaCube(FVector(760.f, -650.f, 105.f), FVector(7.5f, 0.75f, 2.0f), WallColor, TEXT("SouthDividerB"));

	// Sparse, deliberate cover: one safe step out of spawn, two mid anchors, two flank anchors.
	SpawnArenaCube(FVector(-1320.f, 0.f, 70.f), FVector(2.8f, 1.2f, 1.35f), CoverColor, TEXT("BlueMidCover"));
	SpawnArenaCube(FVector(1320.f, 0.f, 70.f), FVector(2.8f, 1.2f, 1.35f), CoverColor, TEXT("OrangeMidCover"));
	SpawnArenaCube(FVector(-420.f, 300.f, 70.f), FVector(2.2f, 1.0f, 1.3f), CoverColor, TEXT("MidCoverA"));
	SpawnArenaCube(FVector(420.f, -300.f, 70.f), FVector(2.2f, 1.0f, 1.3f), CoverColor, TEXT("MidCoverB"));
	SpawnArenaCube(FVector(-1280.f, 1320.f, 78.f), FVector(3.2f, 1.4f, 1.5f), CoverColor, TEXT("NorthFlankCoverA"));
	SpawnArenaCube(FVector(1280.f, 1320.f, 78.f), FVector(3.2f, 1.4f, 1.5f), CoverColor, TEXT("NorthFlankCoverB"));
	SpawnArenaCube(FVector(-1280.f, -1320.f, 78.f), FVector(3.2f, 1.4f, 1.5f), CoverColor, TEXT("SouthFlankCoverA"));
	SpawnArenaCube(FVector(1280.f, -1320.f, 78.f), FVector(3.2f, 1.4f, 1.5f), CoverColor, TEXT("SouthFlankCoverB"));

	// Low side platforms create a simple high/low decision without awkward ramp clutter.
	SpawnArenaCube(FVector(0.f, 1510.f, 105.f), FVector(8.5f, 2.8f, 0.45f), FLinearColor(0.1f, 0.14f, 0.18f), TEXT("NorthPlatform"));
	SpawnArenaCube(FVector(0.f, -1510.f, 105.f), FVector(8.5f, 2.8f, 0.45f), FLinearColor(0.1f, 0.14f, 0.18f), TEXT("SouthPlatform"));
	SpawnArenaCube(FVector(-680.f, 1510.f, 50.f), FVector(4.8f, 2.8f, 0.32f), FLinearColor(0.11f, 0.13f, 0.15f), TEXT("NorthStepA"));
	SpawnArenaCube(FVector(680.f, 1510.f, 50.f), FVector(4.8f, 2.8f, 0.32f), FLinearColor(0.11f, 0.13f, 0.15f), TEXT("NorthStepB"));
	SpawnArenaCube(FVector(-680.f, -1510.f, 50.f), FVector(4.8f, 2.8f, 0.32f), FLinearColor(0.11f, 0.13f, 0.15f), TEXT("SouthStepA"));
	SpawnArenaCube(FVector(680.f, -1510.f, 50.f), FVector(4.8f, 2.8f, 0.32f), FLinearColor(0.11f, 0.13f, 0.15f), TEXT("SouthStepB"));

	for (const FVector& MarkerLocation : {
		FVector(-1850.f, 1550.f, 155.f), FVector(1850.f, 1550.f, 155.f),
		FVector(-1850.f, -1550.f, 155.f), FVector(1850.f, -1550.f, 155.f)
	})
	{
		SpawnArenaCylinder(MarkerLocation, FVector(0.55f, 0.55f, 2.5f), FLinearColor(0.0f, 0.55f, 0.95f), TEXT("LaneLight"));
	}

	for (const FVector& LightLocation : { FVector(0.f, 0.f, 900.f), FVector(-1300.f, 1300.f, 650.f), FVector(1300.f, -1300.f, 650.f) })
	{
		AActor* LightActor = GetWorld()->SpawnActor<AActor>(AActor::StaticClass(), LightLocation, FRotator::ZeroRotator);
		if (!LightActor)
		{
			continue;
		}

		UPointLightComponent* Light = NewObject<UPointLightComponent>(LightActor, TEXT("ArenaPointLight"));
		Light->Intensity = 8500.f;
		Light->AttenuationRadius = 2200.f;
		Light->LightColor = FColor(90, 190, 255);
		Light->RegisterComponent();
		LightActor->SetRootComponent(Light);
	}
}

void APBDGameMode::SpawnArenaCube(const FVector& Location, const FVector& Scale, const FLinearColor& Color, const FString& Name, const FRotator& Rotation) const
{
	if (!CubeMesh)
	{
		return;
	}

	AStaticMeshActor* Actor = GetWorld()->SpawnActor<AStaticMeshActor>(AStaticMeshActor::StaticClass(), Location, Rotation);
	if (!Actor)
	{
		return;
	}

	Actor->SetActorLabel(Name);
	Actor->SetActorScale3D(Scale);
	UStaticMeshComponent* Mesh = Actor->GetStaticMeshComponent();
	Mesh->SetStaticMesh(CubeMesh);
	Mesh->SetCollisionProfileName(TEXT("BlockAll"));
	Mesh->SetMobility(EComponentMobility::Static);

	if (ArenaMaterial)
	{
		UMaterialInstanceDynamic* Material = UMaterialInstanceDynamic::Create(ArenaMaterial, Actor);
		Material->SetVectorParameterValue(TEXT("Color"), Color);
		Mesh->SetMaterial(0, Material);
	}
}

void APBDGameMode::SpawnArenaCylinder(const FVector& Location, const FVector& Scale, const FLinearColor& Color, const FString& Name) const
{
	if (!CylinderMesh)
	{
		return;
	}

	AStaticMeshActor* Actor = GetWorld()->SpawnActor<AStaticMeshActor>(AStaticMeshActor::StaticClass(), Location, FRotator::ZeroRotator);
	if (!Actor)
	{
		return;
	}

	Actor->SetActorLabel(Name);
	Actor->SetActorScale3D(Scale);
	UStaticMeshComponent* Mesh = Actor->GetStaticMeshComponent();
	Mesh->SetStaticMesh(CylinderMesh);
	Mesh->SetCollisionProfileName(TEXT("BlockAll"));
	Mesh->SetMobility(EComponentMobility::Static);

	if (ArenaMaterial)
	{
		UMaterialInstanceDynamic* Material = UMaterialInstanceDynamic::Create(ArenaMaterial, Actor);
		Material->SetVectorParameterValue(TEXT("Color"), Color);
		Mesh->SetMaterial(0, Material);
	}
}

void APBDGameMode::SpawnInitialEnemies()
{
	for (int32 Index = 0; Index < EnemiesToSpawn; ++Index)
	{
		const FVector Location = PickSpawnLocation(Index);
		const FRotator Rotation(0.f, FMath::FRandRange(0.f, 360.f), 0.f);

		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
		GetWorld()->SpawnActor<APBDEnemyCharacter>(APBDEnemyCharacter::StaticClass(), Location, Rotation, SpawnParams);
	}
}

void APBDGameMode::SpawnFriendlyNPCs()
{
	const TArray<FVector> GuardLocations = {
		FVector(-1680.f, -420.f, 160.f),
		FVector(-1680.f, 420.f, 160.f),
		FVector(1680.f, -420.f, 160.f),
		FVector(1680.f, 420.f, 160.f)
	};

	for (int32 Index = 0; Index < GuardLocations.Num(); ++Index)
	{
		const bool bRightSide = GuardLocations[Index].X > 0.f;
		const FRotator Rotation(0.f, bRightSide ? 180.f : 0.f, 0.f);
		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
		GetWorld()->SpawnActor<APBDFriendlyNPC>(APBDFriendlyNPC::StaticClass(), GuardLocations[Index], Rotation, SpawnParams);
	}
}

void APBDGameMode::PlacePlayerInArena(AController* Controller) const
{
	if (!Controller || !Controller->GetPawn())
	{
		return;
	}

	const TArray<FVector> ArenaSpawns = {
		FVector(-2050.f, -260.f, 180.f),
		FVector(-2050.f, 260.f, 180.f),
		FVector(2050.f, 260.f, 180.f),
		FVector(2050.f, -260.f, 180.f)
	};

	const APBDPlayerState* PBDPlayerState = Controller->PlayerState ? Cast<APBDPlayerState>(Controller->PlayerState) : nullptr;
	const int32 PlayerId = Controller->PlayerState ? Controller->PlayerState->GetPlayerId() : 0;
	int32 Index = FMath::Abs(PlayerId) % 2;
	if (PBDPlayerState && PBDPlayerState->TeamIndex == 2)
	{
		Index += 2;
	}
	const bool bOrangeSide = PBDPlayerState && PBDPlayerState->TeamIndex == 2;
	Controller->GetPawn()->SetActorLocation(ArenaSpawns[Index]);
	Controller->GetPawn()->SetActorRotation(bOrangeSide ? FRotator(0.f, 180.f, 0.f) : FRotator::ZeroRotator);
	Controller->SetControlRotation(Controller->GetPawn()->GetActorRotation());
}

FVector APBDGameMode::PickSpawnLocation(int32 Index) const
{
	const TArray<FVector> EnemySpawns = {
		FVector(-650.f, 0.f, 160.f),
		FVector(650.f, 0.f, 160.f),
		FVector(0.f, 820.f, 160.f),
		FVector(0.f, -820.f, 160.f),
		FVector(-950.f, 1250.f, 160.f),
		FVector(950.f, -1250.f, 160.f),
		FVector(-950.f, -1250.f, 160.f),
		FVector(950.f, 1250.f, 160.f)
	};

	return EnemySpawns[Index % EnemySpawns.Num()];
}

void APBDGameMode::HandleEnemyKilled(APBDEnemyCharacter* Enemy, AController* KillerController)
{
	APBDGameState* PBDGameState = GetGameState<APBDGameState>();
	if (!PBDGameState || PBDGameState->bGameWon)
	{
		return;
	}

	++PBDGameState->EnemiesKilled;

	if (KillerController)
	{
		if (APBDPlayerState* KillerState = KillerController->GetPlayerState<APBDPlayerState>())
		{
			KillerState->AddKill();
			AddTeamScore(KillerState->TeamIndex, 1, KillerState->GetPlayerName());
			if (PBDGameState->EnemiesKilled >= TargetKills)
			{
				CheckWinCondition(KillerState->GetPlayerName());
			}
		}
	}

	if (PBDGameState->EnemiesKilled >= TargetKills && !PBDGameState->bGameWon)
	{
		CheckWinCondition(TEXT("Players"));
	}
}

void APBDGameMode::HandlePlayerKilled(APBDCharacter* Victim, AController* KillerController)
{
	APBDGameState* PBDGameState = GetGameState<APBDGameState>();
	if (!PBDGameState || PBDGameState->bGameWon || !KillerController || !Victim)
	{
		return;
	}

	APBDPlayerState* KillerState = KillerController->GetPlayerState<APBDPlayerState>();
	APBDPlayerState* VictimState = Victim->GetPlayerState<APBDPlayerState>();
	if (!KillerState || !VictimState || KillerState == VictimState || KillerState->TeamIndex == VictimState->TeamIndex)
	{
		return;
	}

	KillerState->AddKill();
	AddTeamScore(KillerState->TeamIndex, 2, KillerState->GetPlayerName());
}

void APBDGameMode::AddTeamScore(int32 TeamIndex, int32 Points, const FString& WinnerFallback)
{
	APBDGameState* PBDGameState = GetGameState<APBDGameState>();
	if (!PBDGameState || PBDGameState->bGameWon || TeamIndex == 0)
	{
		return;
	}

	if (TeamIndex == 1)
	{
		PBDGameState->BlueScore += Points;
	}
	else if (TeamIndex == 2)
	{
		PBDGameState->OrangeScore += Points;
	}

	CheckWinCondition(WinnerFallback);
}

void APBDGameMode::CheckWinCondition(const FString& WinnerFallback)
{
	APBDGameState* PBDGameState = GetGameState<APBDGameState>();
	if (!PBDGameState || PBDGameState->bGameWon)
	{
		return;
	}

	if (PBDGameState->BlueScore >= ScoreToWin || PBDGameState->OrangeScore >= ScoreToWin || PBDGameState->EnemiesKilled >= TargetKills)
	{
		PBDGameState->bGameWon = true;
		PBDGameState->WinningTeam = PBDGameState->BlueScore >= PBDGameState->OrangeScore ? 1 : 2;
		PBDGameState->WinnerName = PBDGameState->WinningTeam == 1 ? TEXT("Blue Team") : TEXT("Orange Team");
		if (PBDGameState->BlueScore == PBDGameState->OrangeScore && !WinnerFallback.IsEmpty())
		{
			PBDGameState->WinnerName = WinnerFallback;
		}
	}
}
