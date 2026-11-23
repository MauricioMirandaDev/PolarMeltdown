
#include "Characters/PolarCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "PolarMeltdown/Public/Actors/DirectionalArrows.h"
#include "PolarMeltdown/Public/Controllers/PolarPlayerController.h"

// Sets default values
APolarCharacter::APolarCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Create spring arm component and set default values
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm"));
	SpringArm->SetupAttachment(RootComponent);

	// Create camera component and set default values
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);

	DirectionalArrows = nullptr; 
	ControllerRef = nullptr;
	StartLocation = FVector(0.0f);
	EndLocation = FVector(0.0f);
}

// Getter function to access Arrows
ADirectionalArrows* APolarCharacter::GetDirectionalArrows()
{
	return DirectionalArrows;
}

// Setter function to set ControllerRef
void APolarCharacter::SetPlayerController(APolarPlayerController* NewController)
{
	ControllerRef = NewController;
}

// Getter function for StartLocation
FVector APolarCharacter::GetStartLocation()
{
	return StartLocation;
}

// Setter function for StartLocation
void APolarCharacter::SetStartLocation(FVector NewStartLocation)
{
	StartLocation = NewStartLocation;
}

// Getter function for EndLocation
FVector APolarCharacter::GetEndLocation()
{
	return EndLocation;
}

// Setter function for EndLocation
void APolarCharacter::SetEndLocation(FVector NewEndLocation)
{
	EndLocation = NewEndLocation;
}

// Called when the game starts or when spawned
void APolarCharacter::BeginPlay()
{
	Super::BeginPlay();

	SetActorTickEnabled(false);

	// Spawn directional arrows and set this character as the parent
	if (ArrowClass)
	{
		FActorSpawnParameters SpawnParameters;
		SpawnParameters.Owner = this;
		SpawnParameters.Instigator = GetInstigator();
		SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		DirectionalArrows = GetWorld()->SpawnActor<ADirectionalArrows>(ArrowClass, GetActorLocation(), GetActorRotation(), SpawnParameters);
		DirectionalArrows->AttachToActor(this, FAttachmentTransformRules::KeepWorldTransform);
		DirectionalArrows->SetOwner(this);
		DirectionalArrows->SetAllArrowsVisible(false);
		DirectionalArrows->SetActorRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));
	}
}

// Called every frame
void APolarCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}


