#include "HealthComponent.h"

UHealthComponent::UHealthComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UHealthComponent::TakeDamage(float Amount)
{
    CurrentHealth = FMath::Clamp(CurrentHealth - Amount, 0.f, MaxHealth);

    float Percent = (MaxHealth > 0.f) ? (CurrentHealth / MaxHealth) * 100.f : 0.f;

    UE_LOG(LogTemp, Log, TEXT("[HealthComponent] '%s' took %.1f damage. Health: %.1f / %.1f (%.1f%%)"),
        *GetOwner()->GetName(),
        Amount,
        CurrentHealth,
        MaxHealth,
        Percent);

    if (CurrentHealth <= 0.f)
    {
        UE_LOG(LogTemp, Warning, TEXT("[HealthComponent] '%s' has died."),
            *GetOwner()->GetName());
    }
}

float UHealthComponent::GetHealthPercent() const
{
    if (MaxHealth <= 0.f) return 0.f;
    return CurrentHealth / MaxHealth;
}