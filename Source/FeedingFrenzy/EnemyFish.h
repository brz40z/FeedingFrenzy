#pragma once

#include "CoreMinimal.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "GameFramework/Pawn.h"
#include "EnemyFish.generated.h"

UCLASS()
class FEEDINGFRENZY_API AEnemyFish : public APawn
{
	GENERATED_BODY()

public:
	AEnemyFish();
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// Collision
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UCapsuleComponent* CapsuleCollision;

	// Skeletal
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class USkeletalMeshComponent* FishMesh;

	// Movement
	FVector MovementDirection;
	int32 DirectionCounter = 0;
	float DirectionX = 1.0f;
	float DirectionZ = 0.0f;
	UFloatingPawnMovement* FishMovement;
	FTimerHandle DirectionTimer;
	void ChangeDirection();

	// Logic
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Points = 0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Level = 0;

	int32 GetPoints();
	void Kill();
protected:
	virtual void BeginPlay() override;
};
