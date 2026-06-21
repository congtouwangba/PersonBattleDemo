#include "PBDPlayerController.h"

#include "PBDGameMode.h"
#include "PBDGameState.h"
#include "PBDPlayerState.h"
#include "InputCoreTypes.h"

APBDPlayerController::APBDPlayerController()
{
	PrimaryActorTick.bCanEverTick = true;
	bLastMatchStarted = false;
}

void APBDPlayerController::BeginPlay()
{
	Super::BeginPlay();

	RefreshMouseMode();
}

void APBDPlayerController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (WasInputKeyJustPressed(EKeys::One))
	{
		SelectBluePressed();
	}
	if (WasInputKeyJustPressed(EKeys::Two))
	{
		SelectOrangePressed();
	}
	if (WasInputKeyJustPressed(EKeys::Enter))
	{
		StartPressed();
	}
	if (WasInputKeyJustPressed(EKeys::Escape))
	{
		QuitPressed();
	}
	if (WasInputKeyJustPressed(EKeys::LeftMouseButton))
	{
		HandleLobbyClick();
	}

	RefreshMouseMode();
}

void APBDPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	InputComponent->BindAction(TEXT("StartGame"), IE_Pressed, this, &APBDPlayerController::StartPressed);
	InputComponent->BindAction(TEXT("QuitGame"), IE_Pressed, this, &APBDPlayerController::QuitPressed);
	InputComponent->BindAction(TEXT("SelectBlue"), IE_Pressed, this, &APBDPlayerController::SelectBluePressed);
	InputComponent->BindAction(TEXT("SelectOrange"), IE_Pressed, this, &APBDPlayerController::SelectOrangePressed);
}

void APBDPlayerController::StartPressed()
{
	ServerStartMatch();
}

void APBDPlayerController::QuitPressed()
{
	ConsoleCommand(TEXT("quit"));
}

void APBDPlayerController::SelectBluePressed()
{
	ServerSelectTeam(1);
}

void APBDPlayerController::SelectOrangePressed()
{
	ServerSelectTeam(2);
}

void APBDPlayerController::ServerStartMatch_Implementation()
{
	if (APBDPlayerState* PBDPlayerState = GetPlayerState<APBDPlayerState>())
	{
		if (PBDPlayerState->TeamIndex == 0)
		{
			PBDPlayerState->SetTeam(PBDPlayerState->GetPlayerId() % 2 == 0 ? 1 : 2);
		}
		PBDPlayerState->SetReady(true);
	}

	if (APBDGameMode* GameMode = GetWorld() ? GetWorld()->GetAuthGameMode<APBDGameMode>() : nullptr)
	{
		GameMode->StartDemoMatch();
	}
}

void APBDPlayerController::ServerSelectTeam_Implementation(int32 TeamIndex)
{
	if (APBDPlayerState* PBDPlayerState = GetPlayerState<APBDPlayerState>())
	{
		PBDPlayerState->SetTeam(TeamIndex);
	}

	if (APBDGameMode* GameMode = GetWorld() ? GetWorld()->GetAuthGameMode<APBDGameMode>() : nullptr)
	{
		GameMode->PlacePlayerInArena(this);
	}
}

void APBDPlayerController::HandleLobbyClick()
{
	const APBDGameState* PBDGameState = GetWorld() ? GetWorld()->GetGameState<APBDGameState>() : nullptr;
	if (PBDGameState && PBDGameState->bMatchStarted)
	{
		return;
	}

	float MouseX = 0.f;
	float MouseY = 0.f;
	int32 SizeX = 0;
	int32 SizeY = 0;
	if (!GetMousePosition(MouseX, MouseY))
	{
		return;
	}
	GetViewportSize(SizeX, SizeY);

	const float MenuW = FMath::Min(900.f, static_cast<float>(SizeX) - 60.f);
	const float MenuH = 430.f;
	const float MenuX = (static_cast<float>(SizeX) - MenuW) * 0.5f;
	const float MenuY = (static_cast<float>(SizeY) - MenuH) * 0.5f;
	const float ButtonY = MenuY + 250.f;
	const float ButtonW = (MenuW - 124.f) * 0.5f;
	const float ButtonH = 58.f;
	const FBox2D BlueButton(FVector2D(MenuX + 52.f, ButtonY), FVector2D(MenuX + 52.f + ButtonW, ButtonY + ButtonH));
	const FBox2D OrangeButton(FVector2D(MenuX + 72.f + ButtonW, ButtonY), FVector2D(MenuX + 72.f + ButtonW * 2.f, ButtonY + ButtonH));
	const FBox2D ReadyButton(FVector2D(MenuX + 52.f, ButtonY + 78.f), FVector2D(MenuX + MenuW - 52.f, ButtonY + 138.f));
	const FBox2D QuitButton(FVector2D(MenuX + 52.f, ButtonY + 154.f), FVector2D(MenuX + MenuW - 52.f, ButtonY + 204.f));
	const FVector2D Mouse(MouseX, MouseY);

	if (BlueButton.IsInside(Mouse))
	{
		SelectBluePressed();
	}
	else if (OrangeButton.IsInside(Mouse))
	{
		SelectOrangePressed();
	}
	else if (ReadyButton.IsInside(Mouse))
	{
		StartPressed();
	}
	else if (QuitButton.IsInside(Mouse))
	{
		QuitPressed();
	}
}

void APBDPlayerController::RefreshMouseMode()
{
	const APBDGameState* PBDGameState = GetWorld() ? GetWorld()->GetGameState<APBDGameState>() : nullptr;
	const bool bMatchStarted = PBDGameState && PBDGameState->bMatchStarted;
	if (bMatchStarted == bLastMatchStarted && bShowMouseCursor == !bMatchStarted)
	{
		return;
	}

	bLastMatchStarted = bMatchStarted;
	bShowMouseCursor = !bMatchStarted;
	if (bMatchStarted)
	{
		SetInputMode(FInputModeGameOnly());
	}
	else
	{
		FInputModeGameAndUI InputMode;
		InputMode.SetHideCursorDuringCapture(false);
		SetInputMode(InputMode);
	}
}
