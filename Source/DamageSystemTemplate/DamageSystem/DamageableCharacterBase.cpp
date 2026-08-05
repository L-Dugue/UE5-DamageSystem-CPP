// Fill out your copyright notice in the Description page of Project Settings.


#include "DamageableCharacterBase.h"
#include "DamageSystemComponent.h"
#include "Components/CapsuleComponent.h"

// Sets default values
ADamageableCharacterBase::ADamageableCharacterBase()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	DamageSystem = CreateDefaultSubobject<UDamageSystemComponent>(TEXT("DamageSystemComponent"));
}

// Called when the game starts or when spawned
void ADamageableCharacterBase::BeginPlay()
{
	Super::BeginPlay();
	
	// Bind to event on DamageSystem
	if (DamageSystem)
	{
		DamageSystem->OnDamageTaken.AddDynamic(this, &ADamageableCharacterBase::RespondToDamageTaken);
		DamageSystem->OnDamageAvoided.AddDynamic(this, &ADamageableCharacterBase::RespondToDamageAvoided);
		DamageSystem->OnHealingRecieved.AddDynamic(this, &ADamageableCharacterBase::RespondToHealRecieved);
		DamageSystem->OnDeath.AddDynamic(this, &ADamageableCharacterBase::RespondToDeath);
	}
	
}

void ADamageableCharacterBase::RespondToDamageTaken_Implementation(const FDamageInfo& damageInfo)
{
}

void ADamageableCharacterBase::RespondToDamageAvoided_Implementation(const FDamageInfo& damageInfo)
{
}

void ADamageableCharacterBase::RespondToHealRecieved_Implementation(float HealAmount, AActor* healer)
{
}

void ADamageableCharacterBase::RespondToDeath_Implementation()
{
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	GetMesh()->SetSimulatePhysics(true);
	
}

// Called every frame
void ADamageableCharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void ADamageableCharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

float ADamageableCharacterBase::GetMaxHealth_Implementation()
{
	if (DamageSystem)
	{
		return DamageSystem->GetMaxHealth();
	}
	
	return 0.0f;
}

float ADamageableCharacterBase::GetCurrentHealth_Implementation()
{
	if (DamageSystem)
	{
		return DamageSystem->GetCurrentHealth();
	}
	
	return 0.0f;
}

bool ADamageableCharacterBase::GetIsDead_Implementation()
{
	if (DamageSystem)
	{
		return DamageSystem->GetIsDead();
	}
	
	return false;
}

void ADamageableCharacterBase::Heal_Implementation(float HealAmount, AActor* healer)
{
	if (DamageSystem)
	{
		DamageSystem->HandleIncomingHeal(HealAmount, healer);
	}
}

bool ADamageableCharacterBase::TakeDamage_Implementation(const FDamageInfo& damageInfo)
{
	if (DamageSystem)
	{
		return DamageSystem->HandleIncomingDamage(damageInfo);
	}
	
	return false;
}

