#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PBDFriendlyNPC.generated.h"

class UStaticMeshComponent;

UCLASS()
class PERSONBATTLEDEMO_API APBDFriendlyNPC : public ACharacter
{
	GENERATED_BODY()

public:
	APBDFriendlyNPC();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

protected:
	UPROPERTY(VisibleAnywhere, Category = "Visual")
	UStaticMeshComponent* BodyMesh;

	UPROPERTY(VisibleAnywhere, Category = "Visual")
	UStaticMeshComponent* HeadMesh;

	UPROPERTY(VisibleAnywhere, Category = "Visual")
	UStaticMeshComponent* MarkerMesh;

	FVector HomeLocation;
	float PatrolPhase;

	void ApplyVisualMaterials();
};
