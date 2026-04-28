#pragma once

#include "CoreMinimal.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "GameFramework/Pawn.h"
#include "EnemyFish.generated.h"

class UFishMovementComponent;

UCLASS()
class FEEDINGFRENZY_API AEnemyFish : public AActor
{
	GENERATED_BODY()

public:
	AEnemyFish();
	virtual void Tick(float DeltaTime) override;

	// Collision
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UCapsuleComponent* CapsuleCollision;

	// Skeletal
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class USkeletalMeshComponent* FishMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UFishMovementComponent* FishMovement;

	// Movement
	FVector MovementDirection;
	int32 DirectionCounter = 0;
	float DirectionX = 1.0f;
	float DirectionZ = 0.0f;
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
