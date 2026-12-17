// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
//#include "GameFramework/PawnMovementComponent.h"
#include "GameFramework/NavMovementComponent.h"   
//#include "GameFramework/FloatingPawnMovement.h"   
#include "DeamonMovementComoponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DEAMONHUNTER_API UDeamonMovementComoponent : public UNavMovementComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UDeamonMovementComoponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	float DeamonSpeed = 180.f;

	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void MoveDeamon(const FVector& MoveVelocity, float DeltaTime);
	void RequestDirectMove(const FVector& MoveVelocity, bool bForceMaxSpeed) override;
	// Prêdkoœæ:
	virtual float GetMaxSpeed() const override;

private:
	FVector StartPosition;


	TArray<FVector> PathPoints;
	int32 CurrentPathIndex = 0;
};
