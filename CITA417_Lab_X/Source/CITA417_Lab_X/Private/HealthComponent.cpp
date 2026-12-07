// Fill out your copyright notice in the Description page of Project Settings.


#include "HealthComponent.h"
#include "GameFramework/Actor.h"
#include "Engine/World.h"


UHealthComponent::UHealthComponent()
{
	// Enable ticking so passive health regeneration can run smoothly over time
	PrimaryComponentTick.bCanEverTick = true;
}

void UHealthComponent::BeginPlay()
{
	// Call parent component BeginPlay
	Super::BeginPlay();

	// Initialize current health to full capacity at the start of play
	CurrentHealth = MaxHealth;

	// Safely retrieve the owning actor and bind to its damage event
	AActor* Owner = GetOwner();
	if (Owner)
	{
		// Ensure the owning actor is allowed to receive Unreal damage events
		Owner->SetCanBeDamaged(true);

		// Register HandleTakeAnyDamage to run whenever Unreal's ApplyDamage hits this actor
		Owner->OnTakeAnyDamage.AddUniqueDynamic(this, &UHealthComponent::HandleTakeAnyDamage);
	}
	else
	{
		// Log a warning if the component somehow has no valid owner
		UE_LOG(LogTemp, Warning, TEXT("HealthComponent has no valid Owner in BeginPlay."));
	}
}

void UHealthComponent::Heal(float HealAmount)
{
	// Ignore invalid heals or healing an already dead target
	if (HealAmount <= 0.0f || bIsDead || CurrentHealth >= MaxHealth)
	{
		return;
	}

	// Add healing amount and clamp between 0 and MaxHealth
	float PreviousHealth = CurrentHealth;
	CurrentHealth = FMath::Clamp(CurrentHealth + HealAmount, 0.0f, MaxHealth);
	float ActualHealed = CurrentHealth - PreviousHealth;

	// Notify any bound UI or floating health bars of the new health value
	if (ActualHealed > 0.0f)
	{
		OnHealthChanged.Broadcast(CurrentHealth, MaxHealth, ActualHealed);
	}
}

void UHealthComponent::HandleTakeAnyDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser)
{
	// Ignore invalid/zero damage or repeated damage after target is already dead
	if (Damage <= 0.0f || bIsDead)
	{
		return;
	}

	// Record the timestamp of this hit to pause passive regeneration temporarily
	if (GetWorld())
	{
		LastDamageTime = GetWorld()->GetTimeSeconds();
	}

	// Subtract incoming damage and clamp health between 0 and MaxHealth
	CurrentHealth = FMath::Clamp(CurrentHealth - Damage, 0.0f, MaxHealth);

	// Notify any bound UI or feedback listeners that health changed
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth, -Damage);

	// Check if health has reached zero to trigger the death/disabled state once
	if (CurrentHealth <= 0.0f)
	{
		// Lock bIsDead to true so death logic never fires twice
		bIsDead = true;

		// Notify the owning target to enter its death/disabled state
		OnDeath.Broadcast();
	}
}

void UHealthComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	// Call parent component TickComponent
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// Check if regeneration is enabled, target is alive, and health is below maximum
	if (bCanRegenerate && !bIsDead && CurrentHealth < MaxHealth && GetWorld())
	{
		// Wait until RegenDelay seconds have passed since the last time damage was taken
		float TimeSinceDamage = GetWorld()->GetTimeSeconds() - LastDamageTime;
		if (TimeSinceDamage >= RegenDelay)
		{
			// Restore a small fraction of health scaled by frame DeltaTime
			Heal(RegenRate * DeltaTime);
		}
	}
}
