// Fill out your copyright notice in the Description page of Project Settings.


#include "DamageSystemComponent.h"


// Sets default values for this component's properties
UDamageSystemComponent::UDamageSystemComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UDamageSystemComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}

bool UDamageSystemComponent::HandleIncomingDamage(const FDamageInfo& DamageInfo)
{
	// Checks to see if dead or cannot be damaged.
	if (IsDead) {return false;}
	if ((IsInvincible && !DamageInfo.ShouldDamageInvicible) || (IsBlocking && !DamageInfo.CanBeBlocked))
	{
		OnDamageAvoided.Broadcast(DamageInfo);
		return false;
	}
	
	// Apply the damage
	CurrentHealth = FMath::Clamp(CurrentHealth - DamageInfo.DamageAmount, 0, MaxHealth);
	OnDamageTaken.Broadcast(DamageInfo);
	
	if (CurrentHealth <= 0.)
	{
		IsDead = true;
		OnDeath.Broadcast();
	}
	
	
	return true;
}

void UDamageSystemComponent::HandleIncomingHeal(float healAmount, AActor* healCauser)
{
	// Checks to see if they are dead.
	if (IsDead)
	{
		return;
	}
	
	// Add the heal amount to the current Health.
	CurrentHealth = FMath::Clamp(CurrentHealth + healAmount, 0.f, MaxHealth);
	OnHealingRecieved.Broadcast(healAmount, healCauser);
	
}

void UDamageSystemComponent::SetStartingHealth(float startingHealth)
{
	MaxHealth = startingHealth;
	CurrentHealth = MaxHealth;
}
