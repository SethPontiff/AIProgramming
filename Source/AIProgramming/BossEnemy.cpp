#include "BossEnemy.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"

ABossEnemy::ABossEnemy()
{
    PrimaryActorTick.bCanEverTick = false;

    Capsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
    SetRootComponent(Capsule);

    SkeletalMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMesh"));
    SkeletalMesh->SetupAttachment(Capsule);

    Perception = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("Perception"));

    HealthComponent = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComponent"));
}

void ABossEnemy::BeginPlay()
{
    Super::BeginPlay();
    OnPhaseChanged(1);

    //ApplyDamage(20.f);
    //ApplyDamage(20.f);

    if (HealthComponent)
    {
        HealthComponent->TakeDamage(40.f);
        HealthComponent->TakeDamage(35.f);
    }
}

void ABossEnemy::ApplyDamage(float Amount)
{
    Health -= Amount;
    Health = FMath::Clamp(Health, 0.f, 100.f);

    UE_LOG(LogTemp, Log, TEXT("Health: %f"), Health);

    if (Health <= 60.f && !Phase2Triggered)
    {
        Phase2Triggered = true;
        OnPhaseChanged(2);
    }

    if (Health <= 30.f && Phase3Triggered)
    {
        Phase3Triggered = true;
        OnPhaseChanged(3);
    }
}