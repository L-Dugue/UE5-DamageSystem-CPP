// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DamageSystemTypes.h"
#include "Components/ActorComponent.h"
#include "DamageSystemComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDamageTaken, const FDamageInfo&, DamageInfo); // On Damage Taken Delegate
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDamageAvoided, const FDamageInfo&, DamageInfo); // On Damage Avoided Delegate
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeath); // On Death Delegate
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealingRecieved, float, healAmount, AActor*, healCauser); // OnHealing

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class DAMAGESYSTEMTEMPLATE_API UDamageSystemComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UDamageSystemComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	
	UFUNCTION(BlueprintCallable, Category = "Damage")
	bool HandleIncomingDamage(const FDamageInfo& DamageInfo);
	
	UFUNCTION(BlueprintCallable, Category = "Damage")
	void HandleIncomingHeal(float healAmount, AActor* healCauser);
	
	// GETTERS
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Damage")
	float GetCurrentHealth() { return CurrentHealth; }
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Damage")
	float GetMaxHealth() {return MaxHealth;}
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Damage")
	bool GetIsDead() {return IsDead;}
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Damage")
	bool GetIsBlocking() {return IsBlocking;}
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Damage")
	bool GetIsInvincible() {return IsInvincible;}
	
	// SETTERS
	UFUNCTION(BlueprintCallable, Category = "Damage")
	void SetIsInvincible(bool isInvincible) { IsInvincible = isInvincible; }
	
	UFUNCTION(BlueprintCallable, Category = "Damage")
	void SetIsBlocking(bool isBlocking) { IsInvincible = isBlocking; }
	
	UFUNCTION(BlueprintCallable, Category = "Health")
	void SetStartingHealth(float startingHealth);
	
	// Events
	UPROPERTY(BlueprintAssignable, Category = "Damage")
	FOnDamageTaken OnDamageTaken;
	
	UPROPERTY(BlueprintAssignable, Category = "Damage")
	FOnDamageAvoided OnDamageAvoided;
	
	UPROPERTY(BlueprintAssignable, Category = "Damage")
	FOnDeath OnDeath;
	
	UPROPERTY(BlueprintAssignable, Category = "Heal")
	FOnHealingRecieved OnHealingRecieved;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float MaxHealth = 100.0;
	
private:
	
	UPROPERTY()
	float CurrentHealth = MaxHealth;
	
	UPROPERTY()
	bool IsDead = false;
	
	UPROPERTY()
	bool IsBlocking = false;
	
	UPROPERTY()
	bool IsInvincible = false;
	
};
