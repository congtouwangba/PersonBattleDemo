#include "PBDHUD.h"

#include "CanvasItem.h"
#include "Engine/Canvas.h"
#include "Kismet/GameplayStatics.h"
#include "PBDCharacter.h"
#include "PBDGameState.h"
#include "PBDPlayerState.h"

void APBDHUD::DrawHUD()
{
	Super::DrawHUD();

	if (!Canvas)
	{
		return;
	}

	const float CenterX = Canvas->ClipX * 0.5f;
	const float CenterY = Canvas->ClipY * 0.5f;
	const FLinearColor Accent(0.0f, 0.85f, 1.f, 0.95f);
	const FLinearColor Panel(0.01f, 0.015f, 0.025f, 0.72f);
	const FLinearColor Stroke(0.0f, 0.7f, 1.f, 0.55f);

	// Tactical crosshair with a small gap so enemies remain visible at the center.
	DrawLine(CenterX - 18.f, CenterY, CenterX - 7.f, CenterY, Accent, 1.6f);
	DrawLine(CenterX + 7.f, CenterY, CenterX + 18.f, CenterY, Accent, 1.6f);
	DrawLine(CenterX, CenterY - 18.f, CenterX, CenterY - 7.f, Accent, 1.6f);
	DrawLine(CenterX, CenterY + 7.f, CenterX, CenterY + 18.f, Accent, 1.6f);
	DrawRect(FLinearColor(1.f, 1.f, 1.f, 0.85f), CenterX - 1.5f, CenterY - 1.5f, 3.f, 3.f);

	const APBDCharacter* Character = Cast<APBDCharacter>(GetOwningPawn());
	const APBDPlayerState* PBDPlayerState = GetOwningPlayerController() ? GetOwningPlayerController()->GetPlayerState<APBDPlayerState>() : nullptr;
	const APBDGameState* PBDGameState = GetWorld() ? GetWorld()->GetGameState<APBDGameState>() : nullptr;

	if (!PBDGameState || !PBDGameState->bMatchStarted)
	{
		int32 BluePlayers = 0;
		int32 OrangePlayers = 0;
		int32 ReadyPlayers = 0;
		int32 TotalPlayers = 0;
		if (PBDGameState)
		{
			TotalPlayers = PBDGameState->PlayerArray.Num();
			for (APlayerState* PlayerState : PBDGameState->PlayerArray)
			{
				const APBDPlayerState* OtherState = Cast<APBDPlayerState>(PlayerState);
				if (!OtherState)
				{
					continue;
				}
				if (OtherState->TeamIndex == 1)
				{
					++BluePlayers;
				}
				else if (OtherState->TeamIndex == 2)
				{
					++OrangePlayers;
				}
				if (OtherState->bReady)
				{
					++ReadyPlayers;
				}
			}
		}

		const FString TeamText = !PBDPlayerState || PBDPlayerState->TeamIndex == 0 ? TEXT("NO SIDE") : (PBDPlayerState->TeamIndex == 1 ? TEXT("BLUE SIDE") : TEXT("ORANGE SIDE"));
		const FString ReadyText = PBDPlayerState && PBDPlayerState->bReady ? TEXT("READY") : TEXT("NOT READY");
		const float MenuW = FMath::Min(900.f, Canvas->ClipX - 60.f);
		const float MenuH = 430.f;
		const float MenuX = (Canvas->ClipX - MenuW) * 0.5f;
		const float MenuY = (Canvas->ClipY - MenuH) * 0.5f;
		DrawPanel(MenuX, MenuY, MenuW, MenuH, FLinearColor(0.005f, 0.01f, 0.018f, 0.9f), FLinearColor(0.0f, 0.8f, 1.f, 0.8f));
		float MenuTextY = MenuY + 34.f;
		DrawTextLine(TEXT("PERSON BATTLE"), MenuX + 46.f, MenuTextY, FLinearColor(0.0f, 0.85f, 1.f), 2.7f);
		MenuTextY += 18.f;
		DrawTextLine(TEXT("2 PLAYER SIDE SELECT"), MenuX + 52.f, MenuTextY, FLinearColor::White, 1.25f);
		MenuTextY += 26.f;
		DrawTextLine(FString::Printf(TEXT("Your side: %s     Status: %s"), *TeamText, *ReadyText), MenuX + 52.f, MenuTextY, FLinearColor(0.82f, 0.9f, 0.95f), 1.15f);
		DrawTextLine(FString::Printf(TEXT("Blue: %d     Orange: %d     Ready: %d / %d"), BluePlayers, OrangePlayers, ReadyPlayers, TotalPlayers), MenuX + 52.f, MenuTextY, FLinearColor(0.82f, 0.9f, 0.95f), 1.15f);
		MenuTextY += 34.f;
		const float ButtonY = MenuY + 250.f;
		const float ButtonW = (MenuW - 124.f) * 0.5f;
		const float ButtonH = 58.f;
		DrawPanel(MenuX + 52.f, ButtonY, ButtonW, ButtonH, FLinearColor(0.0f, 0.12f, 0.32f, 0.88f), FLinearColor(0.0f, 0.75f, 1.f, 0.9f));
		DrawPanel(MenuX + 72.f + ButtonW, ButtonY, ButtonW, ButtonH, FLinearColor(0.32f, 0.09f, 0.0f, 0.88f), FLinearColor(1.f, 0.45f, 0.05f, 0.9f));
		float BlueY = ButtonY + 12.f;
		float OrangeY = ButtonY + 12.f;
		DrawTextLine(TEXT("CLICK BLUE SIDE"), MenuX + 82.f, BlueY, FLinearColor(0.0f, 0.85f, 1.f), 1.15f);
		DrawTextLine(TEXT("CLICK ORANGE SIDE"), MenuX + 102.f + ButtonW, OrangeY, FLinearColor(1.f, 0.55f, 0.05f), 1.15f);

		DrawPanel(MenuX + 52.f, ButtonY + 78.f, MenuW - 104.f, 60.f, FLinearColor(0.0f, 0.22f, 0.09f, 0.88f), FLinearColor(0.0f, 1.f, 0.45f, 0.95f));
		float ReadyY = ButtonY + 91.f;
		DrawTextLine(TEXT("CLICK READY / START MATCH"), MenuX + 82.f, ReadyY, FLinearColor(0.0f, 1.f, 0.45f), 1.2f);

		DrawPanel(MenuX + 52.f, ButtonY + 154.f, MenuW - 104.f, 50.f, FLinearColor(0.22f, 0.03f, 0.02f, 0.82f), FLinearColor(1.f, 0.3f, 0.18f, 0.9f));
		float QuitY = ButtonY + 163.f;
		DrawTextLine(TEXT("QUIT"), MenuX + 82.f, QuitY, FLinearColor(1.f, 0.45f, 0.25f), 1.1f);
		return;
	}

	const float TopW = FMath::Min(650.f, Canvas->ClipX - 80.f);
	const float TopX = (Canvas->ClipX - TopW) * 0.5f;
	DrawPanel(TopX, 24.f, TopW, 90.f, Panel, Stroke);
	float TopTextY = 38.f;
	DrawTextLine(TEXT("BLUE VS ORANGE  |  ELIMINATE HOSTILES"), TopX + 20.f, TopTextY, FLinearColor::White, 1.05f);
	if (PBDGameState)
	{
		const float Percent = PBDGameState->TargetKills > 0 ? static_cast<float>(PBDGameState->EnemiesKilled) / static_cast<float>(PBDGameState->TargetKills) : 0.f;
		DrawBar(TopX + 20.f, 82.f, TopW - 40.f, 16.f, Percent, Accent, FLinearColor(0.12f, 0.14f, 0.16f, 0.9f));
		float ProgressY = 54.f;
		DrawTextLine(FString::Printf(TEXT("Blue %d   Orange %d   NPC %d/%d"), PBDGameState->BlueScore, PBDGameState->OrangeScore, PBDGameState->EnemiesKilled, PBDGameState->TargetKills), TopX + 20.f, ProgressY, Accent, 1.0f);
	}

	const float HealthX = 34.f;
	const float HealthY = Canvas->ClipY - 148.f;
	DrawPanel(HealthX, HealthY, 390.f, 104.f, Panel, Stroke);
	float LabelY = HealthY + 12.f;
	DrawTextLine(TEXT("OPERATOR"), HealthX + 20.f, LabelY, FLinearColor(0.8f, 0.92f, 1.f), 1.05f);
	if (Character)
	{
		const float HealthPercent = Character->MaxHealth > 0.f ? Character->Health / Character->MaxHealth : 0.f;
		const FLinearColor HealthColor = HealthPercent < 0.35f ? FLinearColor(1.f, 0.16f, 0.08f) : FLinearColor(0.0f, 0.95f, 0.48f);
		DrawBar(HealthX + 20.f, HealthY + 58.f, 250.f, 20.f, HealthPercent, HealthColor, FLinearColor(0.14f, 0.04f, 0.04f, 0.95f));
		float HealthTextY = HealthY + 50.f;
		DrawTextLine(FString::Printf(TEXT("%.0f HP"), Character->Health), HealthX + 292.f, HealthTextY, FLinearColor::White, 1.15f);
	}

	const float ScoreW = 270.f;
	const float ScoreX = Canvas->ClipX - ScoreW - 34.f;
	DrawPanel(ScoreX, 34.f, ScoreW, 96.f, Panel, Stroke);
	float ScoreY = 46.f;
	DrawTextLine(TEXT("SCOREBOARD"), ScoreX + 20.f, ScoreY, FLinearColor(0.8f, 0.92f, 1.f), 1.0f);
	if (PBDPlayerState)
	{
		DrawTextLine(FString::Printf(TEXT("Kills  %d"), PBDPlayerState->Kills), ScoreX + 20.f, ScoreY, FLinearColor::White, 1.28f);
	}

	const float HintW = 540.f;
	DrawPanel(Canvas->ClipX - HintW - 34.f, Canvas->ClipY - 94.f, HintW, 52.f, FLinearColor(0.01f, 0.015f, 0.025f, 0.52f), FLinearColor(0.f, 0.f, 0.f, 0.f));
	float HintY = Canvas->ClipY - 82.f;
	DrawTextLine(TEXT("WASD MOVE   SPACE JUMP   LEFT MOUSE FIRE"), Canvas->ClipX - HintW - 18.f, HintY, FLinearColor(0.82f, 0.88f, 0.92f), 0.95f);

	if (GetOwningPlayerController())
	{
		TArray<AActor*> PlayerActors;
		UGameplayStatics::GetAllActorsOfClass(this, APBDCharacter::StaticClass(), PlayerActors);
		for (AActor* Actor : PlayerActors)
		{
			const APBDCharacter* OtherCharacter = Cast<APBDCharacter>(Actor);
			if (!OtherCharacter || OtherCharacter == Character || !OtherCharacter->IsAlive())
			{
				continue;
			}

			FVector2D ScreenLocation;
			const FVector MarkerWorld = OtherCharacter->GetActorLocation() + FVector(0.f, 0.f, 125.f);
			if (GetOwningPlayerController()->ProjectWorldLocationToScreen(MarkerWorld, ScreenLocation, true))
			{
				DrawPanel(ScreenLocation.X - 52.f, ScreenLocation.Y - 24.f, 104.f, 34.f, FLinearColor(0.0f, 0.18f, 0.25f, 0.7f), FLinearColor(0.0f, 0.85f, 1.f, 0.8f));
				float AllyY = ScreenLocation.Y - 22.f;
				DrawTextLine(TEXT("ALLY"), ScreenLocation.X - 35.f, AllyY, FLinearColor(0.0f, 0.9f, 1.f), 0.92f);
			}
		}
	}

	if (PBDGameState && PBDGameState->bGameWon)
	{
		const float BannerW = FMath::Min(760.f, Canvas->ClipX - 80.f);
		const float BannerX = (Canvas->ClipX - BannerW) * 0.5f;
		const float BannerY = Canvas->ClipY * 0.38f;
		DrawPanel(BannerX, BannerY, BannerW, 112.f, FLinearColor(0.0f, 0.08f, 0.04f, 0.82f), FLinearColor(0.0f, 1.f, 0.45f, 0.9f));
		float VictoryY = BannerY + 20.f;
		DrawTextLine(TEXT("VICTORY"), BannerX + 30.f, VictoryY, FLinearColor(0.0f, 1.f, 0.45f), 2.0f);
		const FString Winner = PBDGameState->WinnerName.IsEmpty() ? TEXT("Players") : PBDGameState->WinnerName;
		DrawTextLine(FString::Printf(TEXT("%s wins the match"), *Winner), BannerX + 34.f, VictoryY, FLinearColor::White, 1.05f);
	}
}

void APBDHUD::DrawTextLine(const FString& Text, float X, float& Y, const FLinearColor& Color, float Scale)
{
	FCanvasTextItem Item(FVector2D(X, Y), FText::FromString(Text), GEngine->GetMediumFont(), Color);
	Item.Scale = FVector2D(Scale, Scale);
	Item.EnableShadow(FLinearColor::Black);
	Canvas->DrawItem(Item);
	Y += 28.f * Scale;
}

void APBDHUD::DrawPanel(float X, float Y, float W, float H, const FLinearColor& Fill, const FLinearColor& Stroke)
{
	DrawRect(Fill, X, Y, W, H);
	if (Stroke.A > 0.f)
	{
		DrawLine(X, Y, X + W, Y, Stroke, 1.2f);
		DrawLine(X, Y + H, X + W, Y + H, Stroke, 1.2f);
		DrawLine(X, Y, X, Y + H, Stroke, 1.2f);
		DrawLine(X + W, Y, X + W, Y + H, Stroke, 1.2f);
	}
}

void APBDHUD::DrawBar(float X, float Y, float W, float H, float Percent, const FLinearColor& Fill, const FLinearColor& Back)
{
	const float ClampedPercent = FMath::Clamp(Percent, 0.f, 1.f);
	DrawRect(Back, X, Y, W, H);
	DrawRect(Fill, X, Y, W * ClampedPercent, H);
	DrawLine(X, Y, X + W, Y, FLinearColor(1.f, 1.f, 1.f, 0.18f), 1.f);
}
