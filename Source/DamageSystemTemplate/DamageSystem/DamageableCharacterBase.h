// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Damageable.h"

#include "GameFramework/Character.h"
#include "DamageableCharacterBase.generated.h"

// Forwards Declaration
class UDamageSystemComponent;

UCLASS()
class DAMAGESYSTEMTEMPLATE_API ADamageableCharacterBase : public ACharacter, public IDamageable
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ADamageableCharacterBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	
	UFUNCTION(BlueprintNativeEvent) void RespondToDamageTaken(const FDamageInfo& damageInfo);
	UFUNCTION(BlueprintNativeEvent) void RespondToDamageAvoided(const FDamageInfo& damageInfo);
	UFUNCTION(BlueprintNativeEvent) void RespondToHealRecieved(float HealAmount, AActor* healer);
	UFUNCTION(BlueprintNativeEvent) void RespondToDeath();


public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	// Native C++ implementations of BlueprintNative methods
	virtual float GetMaxHealth_Implementation() override;
	virtual float GetCurrentHealth_Implementation() override;
	virtual bool GetIsDead_Implementation() override;
	virtual void Heal_Implementation(float HealAmount, AActor* healer) override;
	virtual bool TakeDamage_Implementation(const FDamageInfo& damageInfo) override;
	
	// Damage System component reference
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly) TObjectPtr<UDamageSystemComponent> DamageSystem;
};
