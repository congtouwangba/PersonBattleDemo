#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PBDEnemyCharacter.generated.h"

class UStaticMeshComponent;

UCLASS()
class PERSONBATTLEDEMO_API APBDEnemyCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	APBDEnemyCharacter();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float MaxHealth;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Combat")
	float Health;

protected:
	AActor* FindTarget() const;
	void Attack(AActor* Target);
	void Die(AController* KillerController);

	UPROPERTY(VisibleAnywhere, Category = "Visual")
	UStaticMeshComponent* EnemyMesh;

	UPROPERTY(VisibleAnywhere, Category = "Visual")
	UStaticMeshComponent* CoreMesh;

	UPROPERTY(EditAnywhere, Category = "Combat")
	float AttackDamage;

	UPROPERTY(EditAnywhere, Category = "Combat")
	float AttackRange;

	UPROPERTY(EditAnywhere, Category = "Combat")
	float AttackCooldown;

	UPROPERTY(EditAnywhere, Category = "AI")
	float ChaseSpeed;

	double LastAttackTime;

	void ApplyVisualMaterials();
};
