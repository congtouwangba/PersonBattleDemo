#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "PBDPlayerController.generated.h"

UCLASS()
class PERSONBATTLEDEMO_API APBDPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	APBDPlayerController();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupInputComponent() override;

protected:
	void StartPressed();
	void QuitPressed();
	void SelectBluePressed();
	void SelectOrangePressed();
	void HandleLobbyClick();
	void RefreshMouseMode();

	bool bLastMatchStarted;

	UFUNCTION(Server, Reliable)
	void ServerStartMatch();

	UFUNCTION(Server, Reliable)
	void ServerSelectTeam(int32 TeamIndex);
};
