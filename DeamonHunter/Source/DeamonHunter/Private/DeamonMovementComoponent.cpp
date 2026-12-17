// Fill out your copyright notice in the Description page of Project Settings.


#include "DeamonMovementComoponent.h"
#include "NavigationSystem.h"   // UNavigationSystemV1
#include "NavigationPath.h"     // UNavigationPath   
#include "Deamon.h"

// Sets default values for this component's properties
UDeamonMovementComoponent::UDeamonMovementComoponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	//NavAgentProps.bCanFly = true;
	UE_LOG(LogTemp, Warning, TEXT("Create DeamonMovementComoponent"));
}


// Called when the game starts
void UDeamonMovementComoponent::BeginPlay()
{
	Super::BeginPlay();	
	StartPosition = GetOwner()->GetActorLocation();
}


// Called every frame
void UDeamonMovementComoponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UDeamonMovementComoponent::MoveDeamon(const FVector& MoveVelocity, float DeltaTime)
{
	//float TrackMaxDrivingForce = 100.f;
	//auto OwnerLocation = GetOwner()->GetActorLocation();
    auto* DeamonRoot = Cast<UPrimitiveComponent>(GetOwner()->GetRootComponent());
    if (!DeamonRoot) return;
	auto Deamon = Cast<ADeamon>(GetOwner());

	if (!ensure(Deamon)) return;
	//auto CurrentTarget = Deamon->GetDeamonTarget();
	////auto NewLocation = FMath::VInterpConstantTo(OwnerLocation, PathPoints[CurrentPathIndex], DeltaTime, DeamonSpeed);
	////GetOwner()->SetActorLocation(NewLocation, true, nullptr, ETeleportType::TeleportPhysics);
	//auto DeamonForward = GetOwner()->GetActorForwardVector();
	//auto AIForwardIntention = MoveVelocity.GetSafeNormal();
	//auto ForwardThrow = FVector::DotProduct(DeamonForward, AIForwardIntention);
	//MoveVelocity.Z = 0;
 //   FVector Delta = MoveVelocity * DeltaTime * 0.1;
    FHitResult Hit;
	//auto ForceLocation = DeamonRoot->GetComponentLocation();
	//auto ForceApplied = FVector(AIForwardIntention.X, AIForwardIntention.Y, 0);
	// Wymuœ p³aski ruch – tylko X i Y
	//SafeMoveUpdatedComponent(Delta, GetOwner()->GetActorRotation(), true, Hit);
	//Deamon->MoveDeamon(MoveVelocity, DeltaTime);

	float Speed = MoveVelocity.Size();
	FVector Delta;
	if (Speed > DeamonSpeed)
	{
		Delta = MoveVelocity.GetSafeNormal() * DeamonSpeed;
	}
	//Delta.Z = 0.f;
	Delta = Delta * DeltaTime;
    SafeMoveUpdatedComponent(Delta, DeamonRoot->GetComponentRotation(), true, Hit, ETeleportType::TeleportPhysics);

	UE_LOG(LogTemp, Warning, TEXT("RequestDirectMove: move delta = %s"), *Delta.ToString());
}

void UDeamonMovementComoponent::RequestDirectMove(const FVector& MoveVelocity, bool bForceMaxSpeed)
{
	UE_LOG(LogTemp, Warning, TEXT("RequestDirectMove: move delta = %s"), *MoveVelocity.ToString());
    if (MoveVelocity.IsNearlyZero()) return;

    MoveDeamon(MoveVelocity, GetWorld()->GetDeltaSeconds());
}

float UDeamonMovementComoponent::GetMaxSpeed() const
{
	//float MaxSpeed = 100.f;
	return DeamonSpeed;
}

