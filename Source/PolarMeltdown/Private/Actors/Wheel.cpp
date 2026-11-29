
#include "Actors/Wheel.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
AWheel::AWheel()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Create scene component and set as root
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	// Create static mesh component
	WheelMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Mesh"));
	WheelMesh->SetupAttachment(Root);
	WheelMesh->SetCollisionProfileName(TEXT("NoCollision"));

	SpinAmount = 0;
}

// Getter function to access SpinAmount
int32 AWheel::GetSpinAmount()
{
	return SpinAmount;
}

// Setter function to assign value to SpinAmount
void AWheel::SetSpinAmount(int32 NewSpinAmount)
{
	SpinAmount = NewSpinAmount;
}

// Called when the game starts or when spawned
void AWheel::BeginPlay()
{
	Super::BeginPlay();

	SetActorTickEnabled(false);
}

// Called every frame
void AWheel::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
