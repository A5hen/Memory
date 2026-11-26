// Fill out your copyright notice in the Description page of Project Settings.


#include "MemoryGameplayAbility.h"
#include "Memory/AbilitySystem/MemoryAbilitySystemComponent.h"//
#include "Memory/Character/MemoryCharacter.h"//
#include "Memory/Player/MemoryPlayerController.h"//

UMemoryGameplayAbility::UMemoryGameplayAbility(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;

	ActivationPolicy = EMemoryAbilityActivationPolicy::OnInputTriggered;
}

UMemoryAbilitySystemComponent* UMemoryGameplayAbility::GetMemoryAbilitySystemComponentFromActorInfo() const
{
	return (CurrentActorInfo ? Cast<UMemoryAbilitySystemComponent>(CurrentActorInfo->AbilitySystemComponent.Get()) : nullptr);
}

AMemoryPlayerController* UMemoryGameplayAbility::GetMemoryPlayerControllerFromActorInfo() const
{
	return (CurrentActorInfo ? Cast<AMemoryPlayerController>(CurrentActorInfo->PlayerController.Get()) : nullptr);
}

AController* UMemoryGameplayAbility::GetControllerFromActorInfo() const
{
	if (CurrentActorInfo)
	{
		if (AController* PC = CurrentActorInfo->PlayerController.Get())
		{
			return PC;
		}

		// Look for a player controller or pawn in the owner chain.
		AActor* TestActor = CurrentActorInfo->OwnerActor.Get();
		while (TestActor)
		{
			if (AController* C = Cast<AController>(TestActor))
			{
				return C;
			}

			if (APawn* Pawn = Cast<APawn>(TestActor))
			{
				return Pawn->GetController();
			}

			TestActor = TestActor->GetOwner();
		}
	}

	return nullptr;
}

AMemoryCharacter* UMemoryGameplayAbility::GetMemoryCharacterFromActorInfo() const
{
	return (CurrentActorInfo ? Cast<AMemoryCharacter>(CurrentActorInfo->AvatarActor.Get()) : nullptr);
}

void UMemoryGameplayAbility::TryActivateAbilityOnSpawn(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) const
{
	if (ActorInfo && !Spec.IsActive() && ActivationPolicy == EMemoryAbilityActivationPolicy::OnSpawn)
	{
		if (UAbilitySystemComponent* ASC = ActorInfo->AbilitySystemComponent.Get())
		{
			ASC->TryActivateAbility(Spec.Handle);
		}
	}
}

void UMemoryGameplayAbility::OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnGiveAbility(ActorInfo, Spec);

	TryActivateAbilityOnSpawn(ActorInfo, Spec);
}

void UMemoryGameplayAbility::OnRemoveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnRemoveAbility(ActorInfo, Spec);
}