// Fill out your copyright notice in the Description page of Project Settings.


#include "MemoryGameplayAbility_Interact.h"
#include "AbilitySystemComponent.h"//
#include "AbilitySystemBlueprintLibrary.h"//
#include "Memory/Interaction/Tasks/AT_GrantNearbyInteractions.h"//
#include "Memory/Interaction/InteractableTarget.h"//
#include "Memory/Interaction/InteractionStatic.h"
#include "Memory/MemoryGameplayTag.h"//

void UMemoryGameplayAbility_Interact::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	UAT_GrantNearbyInteractions* Task = UAT_GrantNearbyInteractions::GrantAbilitiesFromNearbyInteractors(
		this, InteractionScanRange, InteractionScanRate);
	Task->ReadyForActivation();
}

void UMemoryGameplayAbility_Interact::UpdateInteractions(const TArray<FInteractionOption>& InteractiveOptions)
{
	Options = InteractiveOptions;
}

void UMemoryGameplayAbility_Interact::TriggerInteraction()
{
	if (Options.Num() == 0 || SelectedIndex == -1)
	{
		return;
	}

	UAbilitySystemComponent* AbilitySystem = GetAbilitySystemComponentFromActorInfo();
	if (AbilitySystem)
	{
		const FInteractionOption& InteractionOption = Options[SelectedIndex];

		AActor* Instigator = GetAvatarActorFromActorInfo();
		AActor* InteractableTargetActor = UInteractionStatic::GetActorFromInteractableTarget(InteractionOption.InteractableTarget);

		FGameplayEventData Payload;
		Payload.Instigator = Instigator;
		Payload.Target = InteractableTargetActor;

		// Grab the target actor off the payload we're going to use it as the 'avatar' for the interaction, and the
		// source InteractableTarget actor as the owner actor.
		AActor* TargetActor = const_cast<AActor*>(ToRawPtr(Payload.Target));

		// The actor info needed for the interaction.
		FGameplayAbilityActorInfo ActorInfo;
		ActorInfo.InitFromActor(InteractableTargetActor, TargetActor, InteractionOption.TargetAbilitySystem);

		// Trigger the ability using event tag.
		InteractionOption.TargetAbilitySystem->TriggerAbilityFromGameplayEvent(
			InteractionOption.TargetInteractionAbilityHandle,
			&ActorInfo,
			FGameplayTag(),
			&Payload,
			*InteractionOption.TargetAbilitySystem);
	}
}