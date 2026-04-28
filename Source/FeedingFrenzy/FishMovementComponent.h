// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FishMovementComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class FEEDINGFRENZY_API UFishMovementComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UFishMovementComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	AActor* Owner;

	UPROPERTY(BlueprintReadOnly)
	FVector CurrentDirection;

	UPROPERTY(BlueprintReadOnly)
	FVector DesiredDirection;

	// Smoothed speed used for acceleration/deceleration
	float CurrentSpeed = 0.0f;

	// Acceleration (how fast speed approaches target MoveSpeed)
	UPROPERTY(EditAnywhere, Category = "Movement")
	float Acceleration = 3.0f;

	// Deceleration (how fast speed reduces when stopping)
	UPROPERTY(EditAnywhere, Category = "Movement")
	float Deceleration = 5.0f;

	UFUNCTION(BlueprintCallable, Category = "Movement")
	void InvertDirection();

	void MoveTargetSide(float DeltaTime);
	void SmoothMoveToTarget(float DeltaTime);
public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(BlueprintReadWrite, Category = "Movement")
    	FVector TargetLocation;

    	UPROPERTY(EditAnywhere, Category = "Movement")
    	float MoveSpeed = 300.0f;

    	UPROPERTY(EditAnywhere, Category = "Movement")
    	float RotationSmoothness = 5.0f;

};
