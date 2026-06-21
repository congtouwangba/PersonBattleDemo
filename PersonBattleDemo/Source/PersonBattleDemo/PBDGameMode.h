#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "PBDGameMode.generated.h"

class APBDEnemyCharacter;
class APBDCharacter;

UCLASS()
class PERSONBATTLEDEMO_API APBDGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	APBDGameMode();

	virtual void BeginPlay() override;
	virtual void PostLogin(APlayerController* NewPlayer) override;

	void HandleEnemyKilled(APBDEnemyCharacter* Enemy, AController* KillerController);
	void HandlePlayerKilled(APBDCharacter* Victim, AController* KillerController);
	void StartDemoMatch();
	void PlacePlayerInArena(AController* Controller) const;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Rules")
	int32 EnemiesToSpawn;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Rules")
	int32 TargetKills;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Rules")
	int32 ScoreToWin;

protected:
	void ClearTemplateGeometry();
	void BuildArena();
	void SpawnInitialEnemies();
	void SpawnFriendlyNPCs();
	void AddTeamScore(int32 TeamIndex, int32 Points, const FString& WinnerFallback);
	void CheckWinCondition(const FString& WinnerFallback);
	FVector PickSpawnLocation(int32 Index) const;

	void SpawnArenaCube(const FVector& Location, const FVector& Scale, const FLinearColor& Color, const FString& Name, const FRotator& Rotation = FRotator::ZeroRotator) const;
	void SpawnArenaCylinder(const FVector& Location, const FVector& Scale, const FLinearColor& Color, const FString& Name) const;

	UPROPERTY()
	UStaticMesh* CubeMesh;

	UPROPERTY()
	UStaticMesh* CylinderMesh;

	UPROPERTY()
	UMaterialInterface* ArenaMaterial;
};
