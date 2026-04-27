#include "EnemyFish.h"

#include <string>

#include "Kismet/KismetMathLibrary.h"

AEnemyFish::AEnemyFish()
{
	PrimaryActorTick.bCanEverTick = true;

	// Collision
	CapsuleCollision = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
	CapsuleCollision->SetCollisionProfileName(UCollisionProfile::Pawn_ProfileName);
	CapsuleCollision->ComponentTags.Add(TEXT("Enemy"));
	CapsuleCollision->SetupAttachment(RootComponent);

	// Skeletal
	FishMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));
	FishMesh->SetupAttachment(CapsuleCollision);

	// Movement
	FishMovement = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("FloatingMovement"));
	FishMovement->Acceleration = 200.f;
	FishMovement->MaxSpeed = 200.f;
	FMath::RandBool() ? DirectionX = 1.f : DirectionX = -1.f;
}

void AEnemyFish::ChangeDirection()
{
	float maxRandSpeed = FMath::RandRange(200.f, 950.f);
	FishMovement->MaxSpeed = FishMovement->GetMaxSpeed() + FMath::RandRange(-100,100);
	if (FishMovement->GetMaxSpeed() < 50)
	{
		FishMovement->MaxSpeed = 100.f;
	}
	if(DirectionCounter<5)
	{
		DirectionCounter++;
		DirectionZ = FMath::RandRange(-0.2f, 0.2f);
	}
	else
	{
		DirectionCounter = 0;
		DirectionX = DirectionX * -1.f;
	}

	FVector loc = GetActorLocation();
	if (loc.X > 2500.f)
	{
		DirectionX = -1;
	}
	else if (loc.X < -2500.f)
	{
		DirectionX = 1;
	}
	if (loc.Z > 800)
	{
		DirectionZ = -0.2f;
	}
	else if (loc.Z < -800)
	{
		DirectionZ = 0.2f;
	}
	MovementDirection = FVector(DirectionX,0,DirectionZ);
	//UE_LOG(LogTemp, Warning, TEXT("Velocity: "));
}

int32 AEnemyFish::GetPoints()
{
	return Points;
}

void AEnemyFish::Kill()
{
	this->Destroy();
}

void AEnemyFish::BeginPlay()
{
	Super::BeginPlay();

	float TimerRate = FMath::RandRange(1.f, 2.5f);
	GetWorldTimerManager().SetTimer(DirectionTimer,this, &AEnemyFish::ChangeDirection, TimerRate, true);
	
}

void AEnemyFish::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);


	// Movement
	FishMovement->AddInputVector(MovementDirection);
	
	// Smooth orient to movement
	if (GetVelocity().Size()>20)
	{
		FRotator TargetRotation = UKismetMathLibrary::Conv_VectorToRotator(GetVelocity());
		FRotator FishRotation = FMath::RInterpTo(FishMesh->GetRelativeRotation(), TargetRotation, DeltaTime, 4.f);
		FishMesh->SetRelativeRotation(FishRotation);
	}

}

void AEnemyFish::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

