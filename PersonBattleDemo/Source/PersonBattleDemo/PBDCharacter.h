#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PBDCharacter.generated.h"

class UCameraComponent;
class UStaticMeshComponent;

UCLASS()
class PERSONBATTLEDEMO_API APBDCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	APBDCharacter();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

	bool IsAlive() const;
	void RespawnAtStart();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
	float MaxHealth;

	UPROPERTY(ReplicatedUsing = OnRep_Health, BlueprintReadOnly, Category = "Combat")
	float Health;

protected:
	void PollKeyboardMovement();
	void MoveForward(float Value);
	void MoveRight(float Value);
	void Turn(float Value);
	void LookUp(float Value);
	void Fire();
	void HandleDeath(AController* KillerController);

	UFUNCTION(Server, Reliable)
	void ServerFire(FVector_NetQuantize TraceStart, FVector_NetQuantizeNormal ShotDirection);

	UFUNCTION(NetMulticast, Unreliable)
	void MulticastFireFX(FVector_NetQuantize TraceStart, FVector_NetQuantize TraceEnd);

	UFUNCTION()
	void OnRep_Health();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	UCameraComponent* FirstPersonCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visual")
	UStaticMeshComponent* BodyMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visual")
	UStaticMeshComponent* HeadMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visual")
	UStaticMeshComponent* RemoteRifleMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visual")
	UStaticMeshComponent* GunMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visual")
	UStaticMeshComponent* BarrelMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visual")
	UStaticMeshComponent* GripMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visual")
	UStaticMeshComponent* SightMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visual")
	UStaticMeshComponent* MuzzleMesh;

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	float WeaponDamage;

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	float WeaponRange;

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	float FireCooldown;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	float TurnSensitivity;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	float LookSensitivity;

	double LastFireTime;

	void ApplyVisualMaterials();
};
