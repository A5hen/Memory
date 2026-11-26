// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "GameplayTagContainer.h"//
#include "MemoryGameplayAbility.generated.h"

class UMemoryAbilitySystemComponent;
class AMemoryPlayerController;
class AMemoryCharacter;

UENUM(BlueprintType)
enum class EMemoryAbilityActivationPolicy : uint8
{
	OnInputTriggered,

	WhileInputActive,

	OnSpawn
};

/**
 * 
 */
UCLASS()
class MEMORY_API UMemoryGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:

	UMemoryGameplayAbility(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	UFUNCTION(BlueprintCallable, Category = "Memory|Ability")
	UMemoryAbilitySystemComponent* GetMemoryAbilitySystemComponentFromActorInfo() const;

	UFUNCTION(BlueprintCallable, Category = "Memory|Ability")
	AMemoryPlayerController* GetMemoryPlayerControllerFromActorInfo() const;

	UFUNCTION(BlueprintCallable, Category = "Memory|Ability")
	AController* GetControllerFromActorInfo() const;

	UFUNCTION(BlueprintCallable, Category = "Memory|Ability")
	AMemoryCharacter* GetMemoryCharacterFromActorInfo() const;

	EMemoryAbilityActivationPolicy GetActivationPolicy() const { return ActivationPolicy; }
	
	void TryActivateAbilityOnSpawn(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) const;

protected:

	virtual void OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;
	virtual void OnRemoveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;

protected:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AbilityActivationPolicy")
	EMemoryAbilityActivationPolicy ActivationPolicy = EMemoryAbilityActivationPolicy::OnInputTriggered;
};