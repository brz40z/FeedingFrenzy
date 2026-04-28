// Fill out your copyright notice in the Description page of Project Settings.


#include "FishMovementComponent.h"

// Sets default values for this component's properties
UFishMovementComponent::UFishMovementComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
}


// Called when the game starts
void UFishMovementComponent::BeginPlay()
{
	Super::BeginPlay();

	Owner = GetOwner();
    	if (!Owner) return;

	CurrentDirection = Owner->GetActorForwardVector();
	TargetLocation = Owner->GetActorLocation();

	// start from zero speed so we accelerate into movement
	CurrentSpeed = 0.0f;
	
}

void UFishMovementComponent::InvertDirection()
{
	CurrentDirection = -CurrentDirection;
}

void UFishMovementComponent::MoveTargetSide(float DeltaTime)
{
	TargetLocation += FVector::ForwardVector * MoveSpeed * DeltaTime;
	TargetLocation.Z += FMath::Sin(GetWorld()->GetTimeSeconds() * 4.0f) * 1.0f;
}

void UFishMovementComponent::SmoothMoveToTarget(float DeltaTime)
{
	float DistanceToTarget = FVector::Dist(Owner->GetActorLocation(), TargetLocation);

	DesiredDirection = (TargetLocation - Owner->GetActorLocation()).GetSafeNormal();
	CurrentDirection = FMath::VInterpTo(CurrentDirection, DesiredDirection, DeltaTime, RotationSmoothness);

	float SpeedInterp = FMath::Clamp((DistanceToTarget - 10.0f) / 100.0f, 0.0f, 1.0f); 
	float DesiredSpeed = FMath::Lerp(0.0f, MoveSpeed, SpeedInterp);
	CurrentSpeed = FMath::FInterpTo(CurrentSpeed, DesiredSpeed, DeltaTime, Acceleration);
		
	FVector NewLocation = Owner->GetActorLocation() + CurrentDirection * CurrentSpeed * DeltaTime;
	Owner->SetActorLocation(NewLocation, true);

	FRotator IdleRotation = FVector::DotProduct(CurrentDirection, FVector::ForwardVector) > 0.0f ? FRotator(0, 0, 0) : FRotator(0, 180, 0);
	FRotator DesiredRotation = FMath::Lerp(CurrentDirection.Rotation(), IdleRotation, SpeedInterp);
	
	Owner->SetActorRotation(DesiredRotation);
}

// Called every frame
void UFishMovementComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (!Owner) return;

	//MoveTargetSide(DeltaTime);
	SmoothMoveToTarget(DeltaTime);
}

