// Fill out your copyright notice in the Description page of Project Settings.


#include "Deamon.h"
#include "GameFramework/FloatingPawnMovement.h"   

// Sets default values
ADeamon::ADeamon()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	MovementComponent = CreateDefaultSubobject<UDeamonMovementComoponent>(FName("MovementComponent"));
	//MovementComponent->SetupAttachment(RootComponent);


}

// Called when the game starts or when spawned
void ADeamon::BeginPlay()
{
	Super::BeginPlay();
	StartPosition = GetOwner()->GetActorLocation();
	CurrentTarget = TargetPosition;
}

// Called every frame
void ADeamon::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	auto OwnerLocation = GetOwner()->GetActorLocation();
	if (FVector::Distance(OwnerLocation, TargetPosition) < 1) {
		CurrentTarget = StartPosition;
	} else if (FVector::Distance(OwnerLocation, StartPosition) < 1) {
		CurrentTarget = TargetPosition;
	}
}

// Called to bind functionality to input
void ADeamon::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

FVector ADeamon::GetDeamonTarget() const
{	
	return CurrentTarget;
}

void ADeamon::MoveDeamon(const FVector& MoveVelocity, float DeltaTime)
{
	float Speed = MoveVelocity.Size();
	FVector Delta;
	if (Speed > DeamonSpeed)
	{
		Delta = MoveVelocity.GetSafeNormal() * DeamonSpeed;
	}
	//Delta.Z = 0.f;
	Delta = Delta * DeltaTime;

	UE_LOG(LogTemp, Warning, TEXT("RequestDirectMove: move delta = %s"), *Delta.ToString());
	auto* DeamonRoot = GetOwner()->GetRootComponent();
	if (!DeamonRoot) return;
	DeamonRoot->MoveComponent(Delta, GetActorRotation(), true, 0, MOVECOMP_NoFlags, ETeleportType::TeleportPhysics);
}

