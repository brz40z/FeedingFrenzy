#pragma once

#include "CoreMinimal.h"
#include "Camera/CameraComponent.h"
#include "Niagara/Public/NiagaraComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/Pawn.h"
#include "EnemyFish.h"
#include "StatWidget.h"
#include "GameFramework/SpringArmComponent.h"
#include "MainPlayer.generated.h"

class USkeletalMeshComponent;

UCLASS()
class FEEDINGFRENZY_API AMainPlayer : public APawn
{
	GENERATED_BODY()

public:
	AMainPlayer(const FObjectInitializer& ObjectInitializer);
	virtual void Tick(float DeltaTime) override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// UI
	UStatWidget* StatWGT;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UStatWidget> StatWidgetClass;
	
	//Logic
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Points = 0;
	int32 Level = 0;
	void SetLevel (int lvl);
	
	// Movement
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UFloatingPawnMovement* PlayerMovement;
	void MoveRight(float Val);
	void MoveUp(float Val);

	// Overlap Event
	UFUNCTION()
	void OnOverlapBegin(class UPrimitiveComponent* OverlappedComp, class AActor* OtherActor, class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
		
	// Collision
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCapsuleComponent* CapsuleCollision;
	
	// Camera
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* SpringArm;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* Camera;

	float TopBotCameraOffset = 400.f;
	float LeftRightCameraOffset = 1800.f;

	// Mesh
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	USkeletalMeshComponent* FishMesh;

	//Niagara system Bubbles
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	class UNiagaraComponent* NiagaraBubbles;

protected:
	virtual void BeginPlay() override;

};

