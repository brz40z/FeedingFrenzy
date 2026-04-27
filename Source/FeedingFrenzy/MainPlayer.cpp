#include "MainPlayer.h"
#include "Kismet/KismetMathLibrary.h"

AMainPlayer::AMainPlayer(const FObjectInitializer& ObjectInitializer)
	:
	Super(ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = true;
	
	// Movement Component
	PlayerMovement = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("FloatingMovement"));

	// Capsule collision
	CapsuleCollision = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CaplsuleCollision"));
	CapsuleCollision->SetupAttachment(RootComponent);
	CapsuleCollision->SetCollisionProfileName(UCollisionProfile::Pawn_ProfileName);

	// Camera 
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm0"));
	SpringArm->SetupAttachment(CapsuleCollision);
	SpringArm->SetRelativeRotation(FRotator(0.f,-90.0f,0.f));
	SpringArm->TargetArmLength = 1000.0f;
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera0"));
	Camera->SetupAttachment(SpringArm);

	// Mesh
	FishMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("FishMesh"));
	FishMesh->SetupAttachment(CapsuleCollision);

	// Niagara Bubbles
	NiagaraBubbles = CreateDefaultSubobject<UNiagaraComponent>(TEXT("BubbleEffect"));
	NiagaraBubbles->SetupAttachment(FishMesh, "Bubble");

	// UI
	StatWGT = nullptr;
}

void AMainPlayer::BeginPlay()
{
	Super::BeginPlay();

	// Overlap
	CapsuleCollision->OnComponentBeginOverlap.AddDynamic(this, &AMainPlayer::OnOverlapBegin);

	// UI
	if(IsValid(StatWidgetClass))
	{
		StatWGT = CreateWidget<UStatWidget>(GetWorld(), StatWidgetClass);
		StatWGT->AddToViewport();
		UE_LOG(LogTemp, Error, TEXT("YesWidgetClass"));
	}
	else
	{
		
	}
	//if (StatWGT != nullptr)
}
void AMainPlayer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Smooth orient to movement
	if (GetVelocity().Size()>20)
	{
		FRotator TargetRotation = UKismetMathLibrary::Conv_VectorToRotator(GetVelocity());
		FRotator FishRotation = FMath::RInterpTo(FishMesh->GetRelativeRotation(), TargetRotation, DeltaTime, 4.f);
		FishMesh->SetRelativeRotation(FishRotation);
	}
}

void AMainPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if(PlayerInputComponent)
	{
		PlayerInputComponent->BindAxis("MoveRight", this, &AMainPlayer::MoveRight);
		PlayerInputComponent->BindAxis("MoveUp", this, &AMainPlayer::MoveUp);
	}

}

void AMainPlayer::SetLevel(int lvl)
{
	Level = lvl;
}

void AMainPlayer::MoveRight(float Val)
{
	this->AddMovementInput(FVector(Val,0,0));
	const FVector loc = SpringArm->GetComponentLocation();
	if (GetActorLocation().Z>TopBotCameraOffset)
	{
		SpringArm->SetWorldLocation(FVector(loc.X,0,TopBotCameraOffset));
	}
	if (GetActorLocation().Z<-TopBotCameraOffset)
	{
		SpringArm->SetWorldLocation(FVector(loc.X,0,-TopBotCameraOffset));
	}
}

void AMainPlayer::MoveUp(float Val)
{
	this->AddMovementInput(FVector(0,0,Val));
	const FVector loc = SpringArm->GetComponentLocation();
	if (GetActorLocation().X>LeftRightCameraOffset)
	{
		SpringArm->SetWorldLocation(FVector(LeftRightCameraOffset,0,loc.Z));
	}
	if (GetActorLocation().X<-LeftRightCameraOffset)
	{
		SpringArm->SetWorldLocation(FVector(-LeftRightCameraOffset,0,loc.Z));
	}
}
// Overlap enemy
void AMainPlayer::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if((OtherActor!=this))
	{
		AEnemyFish* SmallFish = Cast<AEnemyFish>(OtherActor);
		Points = Points + SmallFish->GetPoints();
		StatWGT->SetPoints(Points);
		SmallFish->Kill();
		//GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Magenta, TEXT("Overlap"));
		UE_LOG(LogTemp, Warning, TEXT("Points: %d"), Points);		
	} 
}

