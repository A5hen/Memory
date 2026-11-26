// Fill out your copyright notice in the Description page of Project Settings.


#include "InteractableCharacter.h"
#include "Camera/CameraComponent.h"//
#include "Components/SphereComponent.h"//
#include "BehaviorTree/BehaviorTree.h"//
#include "BehaviorTree/BlackboardComponent.h"//
#include "Memory/AI/MemoryAIController.h"//

AInteractableCharacter::AInteractableCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	InteractionSphere = CreateDefaultSubobject<USphereComponent>("InteractionSphere");
	InteractionSphere->SetupAttachment(GetRootComponent());

	InteractionCamera = CreateDefaultSubobject<UCameraComponent>("InteractionCamera");
	InteractionCamera->SetupAttachment(GetRootComponent());
}

void AInteractableCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AInteractableCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (!BehaviorTree)return;

	AIController = Cast<AMemoryAIController>(NewController);
	if (AIController)
	{
		AIController->GetBlackboardComponent()->InitializeBlackboard(*BehaviorTree->BlackboardAsset);
		AIController->RunBehaviorTree(BehaviorTree);
	}
}

void AInteractableCharacter::BeginPlay()
{
	Super::BeginPlay();

	InteractionSphere->OnComponentBeginOverlap.AddDynamic(this, &AInteractableCharacter::OnInteractionSphereBeginOverlap);
	InteractionSphere->OnComponentEndOverlap.AddDynamic(this, &AInteractableCharacter::OnInteractionSphereEndOverlap);
}

void AInteractableCharacter::Destroyed()
{
	Super::Destroyed();
}

void AInteractableCharacter::OnInteractionSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if(ACharacter* Character = Cast<ACharacter>(OtherActor))
	{
		bInteractable = true;
	}
}

void AInteractableCharacter::OnInteractionSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (ACharacter* Character = Cast<ACharacter>(OtherActor))
	{
		bInteractable = false;
	}
}

void AInteractableCharacter::GatherInteractionOptions(const FInteractionQuery& InteractQuery, FInteractionOptionBuilder& OptionBuilder)
{
	if (bInteractable)
	{
		for (FInteractionOption& Option : InteractionOptions)
		{
			OptionBuilder.AddInteractionOption(Option);
		}
	}
}

FGameplayTag AInteractableCharacter::GetActorTag() const
{
	return CharacterTag;
}

FDialogueContent* AInteractableCharacter::GetDialogueContent()
{
	return &DialogueContent;
}

void AInteractableCharacter::SetDialogueContent(const FDialogueContent& NewDialogueContent)
{
	DialogueContent = NewDialogueContent;
}

int32 AInteractableCharacter::GetDialogueBranchIndex() const
{
	return DialogueBranchIndex;
}

void AInteractableCharacter::SetDialogueBranchIndex(int32 NewBranchIndex)
{
	DialogueBranchIndex = NewBranchIndex;
}

int32 AInteractableCharacter::GetDialogueSentenceIndex() const
{
	return DialogueSentenceIndex;
}

void AInteractableCharacter::SetDialogueSentenceIndex(int32 NewSentenceIndex)
{
	DialogueSentenceIndex = NewSentenceIndex;
}