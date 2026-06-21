#include "PBDPlayerState.h"
#include "Net/UnrealNetwork.h"

APBDPlayerState::APBDPlayerState()
{
	Kills = 0;
	TeamIndex = 0;
	bReady = false;
}

void APBDPlayerState::AddKill()
{
	++Kills;
	SetScore(static_cast<float>(Kills));
}

void APBDPlayerState::SetTeam(int32 NewTeam)
{
	TeamIndex = FMath::Clamp(NewTeam, 0, 2);
	bReady = false;
}

void APBDPlayerState::SetReady(bool bNewReady)
{
	bReady = bNewReady;
}

void APBDPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(APBDPlayerState, Kills);
	DOREPLIFETIME(APBDPlayerState, TeamIndex);
	DOREPLIFETIME(APBDPlayerState, bReady);
}
