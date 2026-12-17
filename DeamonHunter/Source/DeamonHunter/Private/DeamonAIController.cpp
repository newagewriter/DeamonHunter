// Fill out your copyright notice in the Description page of Project Settings.


#include "DeamonAIController.h"
//#include "Navigation/PathFollowingComponent.h"

ADeamonAIController::ADeamonAIController()
{
    PrimaryActorTick.bCanEverTick = true;
}

void ADeamonAIController::BeginPlay()
{
    Super::BeginPlay();
    UE_LOG(LogTemp, Warning, TEXT("Create DeamonAIController"));
}

void ADeamonAIController::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    auto DeamonActor = GetDeamon();

    if (!ensure(DeamonActor)) {
        UE_LOG(LogTemp, Warning, TEXT("Cannot found Deamon"));
        return;
    }
    auto CurrentTarget = DeamonActor->GetDeamonTarget();
    //CurrentTarget.Z = DeamonActor->GetActorLocation().Z;
    EPathFollowingRequestResult::Type Result = MoveToLocation(CurrentTarget);
    UE_LOG(LogTemp, Warning, TEXT("AIController - move to location: %s -> result: %d"), *CurrentTarget.ToString(), Result);
}

ADeamon* ADeamonAIController::GetDeamon()
{
    if (GetPawn())
    {
        return Cast<ADeamon>(GetPawn());
    }
    return nullptr;
}
