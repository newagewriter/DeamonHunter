// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Deamon.h"
#include "DeamonAIController.generated.h"

/**
 * 
 */
UCLASS()
class DEAMONHUNTER_API ADeamonAIController : public AAIController
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ADeamonAIController();
	
protected:
	void BeginPlay() override;

	void Tick(float DeltaTime) override;

	ADeamon* GetDeamon();

	UPROPERTY(EditAnywhere, Category = "Setup")
	float AcceptanceRadius = 1;
};
