#include "PBDGameState.h"
#include "Net/UnrealNetwork.h"

APBDGameState::APBDGameState()
{
	EnemiesKilled = 0;
	TargetKills = 8;
	BlueScore = 0;
	OrangeScore = 0;
	ScoreToWin = 10;
	bGameWon = false;
	bMatchStarted = false;
	WinnerName = TEXT("");
	WinningTeam = 0;
}

void APBDGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(APBDGameState, EnemiesKilled);
	DOREPLIFETIME(APBDGameState, TargetKills);
	DOREPLIFETIME(APBDGameState, BlueScore);
	DOREPLIFETIME(APBDGameState, OrangeScore);
	DOREPLIFETIME(APBDGameState, ScoreToWin);
	DOREPLIFETIME(APBDGameState, bGameWon);
	DOREPLIFETIME(APBDGameState, bMatchStarted);
	DOREPLIFETIME(APBDGameState, WinnerName);
	DOREPLIFETIME(APBDGameState, WinningTeam);
}
