
#include "Actors/Tile.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
ATile::ATile()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Create scene component and set as root
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	// Create static mesh component
	TileMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Tile Mesh"));
	TileMesh->SetupAttachment(Root);
	TileMesh->SetCollisionProfileName(TEXT("Tile"));

	TileCoordinates = FTileCoordinates(0, 0);
	bIsEmpty = false;
	bIsOccupied = false;
}

// Getter function to access TileCoordinates
FTileCoordinates ATile::GetTileCoordinates()
{
	return TileCoordinates;
}

// Setter function to assign values to TileCoordinates
void ATile::SetTileCoordinates(int32 XCoord, int32 YCoord)
{
	TileCoordinates.XCoordinate = XCoord;
	TileCoordinates.YCoordinate = YCoord; 
}

// Getter function to access bIsEmtpy
bool ATile::GetIsEmtpy()
{
	return bIsEmpty;
}

// Setter function to assign value to bIsEmtpy
void ATile::SetIsEmtpy(bool bEmpty)
{
	bEmpty = bIsEmpty; 
}

// Getter function to access bIsOccupied
bool ATile::GetIsOccupied()
{
	return bIsOccupied;
}

// Setter function to assign value to bIsOccupied
void ATile::SetIsOccupied(bool bOccupied)
{
	bIsOccupied = bOccupied;
}

// Called when the game starts or when spawned
void ATile::BeginPlay()
{
	Super::BeginPlay();

	SetActorTickEnabled(false);
}

// Called every frame
void ATile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Sets a tile so that it is no longer walkable
void ATile::DestroyTile()
{
	bIsEmpty = true;
	TileMesh->SetHiddenInGame(true, true);
}



