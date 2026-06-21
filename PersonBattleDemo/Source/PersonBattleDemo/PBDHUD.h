#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "PBDHUD.generated.h"

UCLASS()
class PERSONBATTLEDEMO_API APBDHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void DrawHUD() override;

private:
	void DrawTextLine(const FString& Text, float X, float& Y, const FLinearColor& Color, float Scale = 1.15f);
	void DrawPanel(float X, float Y, float W, float H, const FLinearColor& Fill, const FLinearColor& Stroke);
	void DrawBar(float X, float Y, float W, float H, float Percent, const FLinearColor& Fill, const FLinearColor& Back);
};
