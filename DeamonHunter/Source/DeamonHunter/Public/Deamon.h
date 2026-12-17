// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "DeamonMovementComoponent.h"
#include "Deamon.generated.h"

UCLASS()
class DEAMONHUNTER_API ADeamon : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ADeamon();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "Setup")
	int32 StartingHealth = 100;

	UPROPERTY(VisibleAnywhere, Category = "Health")
	int32 CurrentHealth;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	FVector GetDeamonTarget() const;

	void MoveDeamon(const FVector& MoveVelocity, float DeltaTime);
	
private:
	UPROPERTY(VisibleAnywhere, Category = "Components")
	UDeamonMovementComoponent* MovementComponent = nullptr;

	UPROPERTY(EditAnywhere, Category = "Setup")
	FVector TargetPosition = FVector(0);
	FVector StartPosition;
	FVector CurrentTarget;
	float DeamonSpeed = 180.f;

};
