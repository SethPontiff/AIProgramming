#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "HealthComponent.h"
#include "BossEnemy.generated.h"

UCLASS()
class AIPROGRAMMING_API ABossEnemy : public AActor
{
    GENERATED_BODY()

public:
    ABossEnemy();

    UPROPERTY(VisibleAnywhere)
    UCapsuleComponent* Capsule;

    UPROPERTY(VisibleAnywhere)
    USkeletalMeshComponent* SkeletalMesh;

    UPROPERTY(VisibleAnywhere)
    UAIPerceptionComponent* Perception;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss|Combat")
    float Health = 100.f;

    UFUNCTION(BlueprintCallable, Category = "Boss|Combat")
    void ApplyDamage(float Amount);

    UFUNCTION(BlueprintImplementableEvent, Category = "Boss")
    void OnPhaseChanged(int32 NewPhase);

    UPROPERTY(VisibleAnywhere, Category = "Boss|Combat")
    UHealthComponent* HealthComponent;

protected:
    virtual void BeginPlay() override;

private:
    bool Phase2Triggered = false;
    bool Phase3Triggered = false;
};