#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "PBDGameState.generated.h"

UCLASS()
class PERSONBATTLEDEMO_API APBDGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	APBDGameState();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Score")
	int32 EnemiesKilled;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Score")
	int32 TargetKills;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Score")
	int32 BlueScore;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Score")
	int32 OrangeScore;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Score")
	int32 ScoreToWin;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Score")
	bool bGameWon;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Rules")
	bool bMatchStarted;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Score")
	FString WinnerName;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Score")
	int32 WinningTeam;
};
