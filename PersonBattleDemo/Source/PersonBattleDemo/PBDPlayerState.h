#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "PBDPlayerState.generated.h"

UCLASS()
class PERSONBATTLEDEMO_API APBDPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	APBDPlayerState();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	void AddKill();
	void SetTeam(int32 NewTeam);
	void SetReady(bool bNewReady);

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Score")
	int32 Kills;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Lobby")
	int32 TeamIndex;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Lobby")
	bool bReady;
};
