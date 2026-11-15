
#include "PolarGameModeBase.h"
#include "Engine/DataTable.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "PolarMeltdown/Public/Actors/DirectionalArrows.h"
#include "PolarMeltdown/Public/Actors/Tile.h"
#include "PolarMeltdown/Public/Characters/PolarCharacter.h"
#include "PolarMeltdown/Public/Controllers/PolarPlayerController.h"

// Set default values
APolarGameModeBase::APolarGameModeBase()
{
	PolarGameDataTable = nullptr;
	SelectedMap = nullptr; 
	TileToRemove = nullptr;

	PlayerOne = nullptr;
	PlayerTwo = nullptr;
	PlayerThree = nullptr;
	PlayerFour = nullptr;
	CurrentPlayer = nullptr;
	CurrentCharacter = nullptr;
}

// Call BeginPlay() on actors
void APolarGameModeBase::StartPlay()
{
	Super::StartPlay();

	FString ContextString = TEXT("Context String");
	SelectedMap = PolarGameDataTable->FindRow<FMapInfo>(TEXT("Rectangle"), ContextString);

	if (SelectedMap)
	{
		InitializeGrid();

		CurrentPlayer = PlayerOne;
		CurrentCharacter = CurrentPlayer->GetOwningCharacter();

		StartPlayerTurn();
	}
}

// Perform a line trace to get the last tile the current player was previously standing on
ATile* APolarGameModeBase::TileTrace(FVector TraceStart, FVector TraceEnd)
{
	// Variables for line trace
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_GameTraceChannel1));

	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(CurrentPlayer->GetOwningCharacter());

	FHitResult HitResult;

	UKismetSystemLibrary::LineTraceSingleForObjects(GetWorld(), TraceStart, TraceEnd, ObjectTypes, true, ActorsToIgnore, EDrawDebugTrace::None, OUT HitResult, true);
	ATile* Tile = Cast<ATile>(HitResult.GetActor());

	return Tile;
}

// Create a 2D array of tiles
void APolarGameModeBase::InitializeGrid()
{
	if (TileClass)
	{
		FVector SpawnLocation = FVector::ZeroVector;
		FRotator SpawnRotation = FRotator::ZeroRotator;
		FActorSpawnParameters SpawnParameters;
		SpawnParameters.Owner = this;
		SpawnParameters.Instigator = GetInstigator();
		SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		for (int x = 0; x < SelectedMap->MapWidth; x++)
		{
			FTileRow NewRow = FTileRow(); 

			// Spawn a tile wherever there is a '9' in the map layout, spawn an emtpy tile wherever there is a '0', spawn a player at spaces designed '1' through '4'
			for (int y = 0; y < SelectedMap->MapLength; y++)
			{
				TCHAR CurrentChar = SelectedMap->MapLayout[(y * SelectedMap->MapWidth) + x];
				ATile* NewTile;

				switch (CurrentChar)
				{
					case '1':
						NewTile = GetWorld()->SpawnActor<ATile>(TileClass, SpawnLocation, SpawnRotation, SpawnParameters);
						NewTile->SetTileCoordinates(x, y);

						PlayerOne = Cast<APolarPlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0));
						if (PlayerOne)
						{
							PlayerOne->SetDebugTextColor(FColor::Red);
							InitializePlayer(PlayerOne, NewTile->GetActorLocation() + FVector(0.0f, 0.0f, 100.0f), FRotator(0.0f, 90.0f, 0.0f));
						}

						NewRow.GridRows.Add(NewTile);
						break;
					case '2':
						NewTile = GetWorld()->SpawnActor<ATile>(TileClass, SpawnLocation, SpawnRotation, SpawnParameters);
						NewTile->SetTileCoordinates(x, y);

						CreatePlayerTwo();

						if (PlayerTwo)
						{
							PlayerTwo->SetDebugTextColor(FColor::Blue);
							InitializePlayer(PlayerTwo, NewTile->GetActorLocation() + FVector(0.0f, 0.0f, 100.0f), FRotator(0.0f, -90.0f, 0.0f));
						}

						NewRow.GridRows.Add(NewTile);
						break;
					case '3':
						NewTile = GetWorld()->SpawnActor<ATile>(TileClass, SpawnLocation, SpawnRotation, SpawnParameters);
						NewTile->SetTileCoordinates(x, y);

						CreatePlayerThree();

						if (PlayerThree)
						{
							PlayerThree->SetDebugTextColor(FColor::Green);
							InitializePlayer(PlayerThree, NewTile->GetActorLocation() + FVector(0.0f, 0.0f, 100.0f), FRotator(0.0f, 90.0f, 0.0f));
						}

						NewRow.GridRows.Add(NewTile);
						break;
					case '4':
						NewTile = GetWorld()->SpawnActor<ATile>(TileClass, SpawnLocation, SpawnRotation, SpawnParameters);
						NewTile->SetTileCoordinates(x, y);

						CreatePlayerFour();
						
						if (PlayerFour)
						{
							PlayerFour->SetDebugTextColor(FColor::Yellow);
							InitializePlayer(PlayerFour, NewTile->GetActorLocation() + FVector(0.0f, 0.0f, 100.0f), FRotator(0.0f, -90.0f, 0.0f));
						}

						NewRow.GridRows.Add(NewTile);
						break;
					case '0':
						NewTile = GetWorld()->SpawnActor<ATile>(TileClass, SpawnLocation, SpawnRotation, SpawnParameters);
						NewTile->SetTileCoordinates(x, y);
						NewTile->DestroyTile();
						NewRow.GridRows.Add(NewTile);
						break;
					default:
						NewTile = GetWorld()->SpawnActor<ATile>(TileClass, SpawnLocation, SpawnRotation, SpawnParameters);
						NewTile->SetTileCoordinates(x, y);
						NewRow.GridRows.Add(NewTile);
						break;
				}

				// Spawn the next tile 1 meter in front, starting a new row
				SpawnLocation.X -= 100.0f;
			}

			// Start a new column 1 meter to the right
			GridColumns.Add(NewRow);

			SpawnLocation.Y += 100.0f;
			SpawnLocation.X = 0.0f;
		}
	}
}

// Spawn in a new player character
void APolarGameModeBase::InitializePlayer(APolarPlayerController* PlayerController, FVector SpawnLocation, FRotator SpawnRotation)
{
	APolarCharacter* NewPlayer = GetWorld()->SpawnActor<APolarCharacter>(PlayerClass, SpawnLocation, SpawnRotation);

	if (NewPlayer)
	{
		PlayerController->Possess(NewPlayer);
		PlayerController->SetOwningCharacter(NewPlayer);
		NewPlayer->SetPlayerController(PlayerController);
	}
}

// Examine neighboring tiles to see if there is a space the player can move to, and show the directions the player can move in
void APolarGameModeBase::IterateThroughTileNeighbors(int32 XCoord, int32 YCoord)
{
	int32 MinColumn = FMath::Clamp(XCoord - 1, 0, SelectedMap->MapWidth - 1);
	int32 MaxColumn = FMath::Clamp(XCoord + 1, 0, SelectedMap->MapWidth - 1);

	int32 MinRow = FMath::Clamp(YCoord - 1, 0, SelectedMap->MapLength - 1);
	int32 MaxRow = FMath::Clamp(YCoord + 1, 0, SelectedMap->MapLength - 1);

	int32 NumOfOpenTiles = 0;

	// Iterate through all neighboring tiles based on the coordinaates
	for (int y = MinRow; y <= MaxRow; y++)
	{
		for (int x = MinColumn; x <= MaxColumn; x++)
		{

			// Don't examine the tile the player is currently standing on
			if (!(x == XCoord && y == YCoord))
			{
				switch (x - XCoord)
				{
				case -1:
					switch (y - YCoord)
					{
					case -1:
						if (!GridColumns[x].GridRows[y]->GetIsEmtpy() && CurrentPlayer->GetHasDiagonalAbility())
						{
							CurrentCharacter->GetDirectionalArrows()->SetSingleArrowVisible(true, EArrowDirection::ARROW_BackwardLeft);
							NumOfOpenTiles++;
						}
						break;
					case 1:
						if (!GridColumns[x].GridRows[y]->GetIsEmtpy() && CurrentPlayer->GetHasDiagonalAbility())
						{
							CurrentCharacter->GetDirectionalArrows()->SetSingleArrowVisible(true, EArrowDirection::ARROW_ForwardLeft);
							NumOfOpenTiles++;
						}
						break;
					default:
						if (!GridColumns[x].GridRows[y]->GetIsEmtpy())
						{
							CurrentCharacter->GetDirectionalArrows()->SetSingleArrowVisible(true, EArrowDirection::ARROW_Left);
							NumOfOpenTiles++;
						}
						break;
					}
					break;
				case 1:
					switch (y - YCoord)
					{
					case -1:
						if (!GridColumns[x].GridRows[y]->GetIsEmtpy() && CurrentPlayer->GetHasDiagonalAbility())
						{
							CurrentCharacter->GetDirectionalArrows()->SetSingleArrowVisible(true, EArrowDirection::ARROW_BackwardRight);
							NumOfOpenTiles++;
						}
						break;
					case 1:
						if (!GridColumns[x].GridRows[y]->GetIsEmtpy() && CurrentPlayer->GetHasDiagonalAbility())
						{
							CurrentCharacter->GetDirectionalArrows()->SetSingleArrowVisible(true, EArrowDirection::ARROW_ForwardRight);
							NumOfOpenTiles++;
						}
						break;
					default:
						if (!GridColumns[x].GridRows[y]->GetIsEmtpy())
						{
							CurrentCharacter->GetDirectionalArrows()->SetSingleArrowVisible(true, EArrowDirection::ARROW_Right);
							NumOfOpenTiles++;
						}
						break;
					}
					break;
				default:
					switch (y - YCoord)
					{
					case -1:
						if (!GridColumns[x].GridRows[y]->GetIsEmtpy())
						{
							CurrentCharacter->GetDirectionalArrows()->SetSingleArrowVisible(true, EArrowDirection::ARROW_Backward);
							NumOfOpenTiles++;
						}
						break;
					case 1:
						if (!GridColumns[x].GridRows[y]->GetIsEmtpy())
						{
							CurrentCharacter->GetDirectionalArrows()->SetSingleArrowVisible(true, EArrowDirection::ARROW_Forward);
							NumOfOpenTiles++;
						}
						break;
					default:
						break;
					}
					break;
				}
			}
		}
	}

	if (NumOfOpenTiles > 0)
		CurrentPlayer->SetCanMove(true);
	else
		CurrentPlayer->SetCanMove(false);
}

// Allows a player to begin their turn
void APolarGameModeBase::StartPlayerTurn()
{
	TileToRemove = TileTrace(CurrentCharacter->GetActorLocation(), CurrentCharacter->GetActorLocation() - FVector(0.0f, 0.0f, 500.0f));

	if (TileToRemove)
	{
		IterateThroughTileNeighbors(TileToRemove->GetTileCoordinates().XCoordinate, TileToRemove->GetTileCoordinates().YCoordinate);

		if (!CurrentPlayer->GetCanMove())
			EndPlayerTurn();
	}
}

// End a player's turn based on what conditions
void APolarGameModeBase::EndPlayerTurn()
{
	if (GEngine)
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, CurrentPlayer->DebugTextColor, TEXT("CANNOT MOVE"));
}

// Prepare variables before linear interpolation
void APolarGameModeBase::PreparePlayerMove()
{
	CurrentPlayer->SetLerpActive(true);
	CurrentCharacter->GetDirectionalArrows()->SetAllArrowsVisible(false);

	TileToRemove = TileTrace(CurrentCharacter->GetActorLocation(), CurrentCharacter->GetActorLocation() - FVector(0.0f, 0.0f, 500.0f));

	FVector MovementDirection = CurrentCharacter->GetEndLocation() - CurrentCharacter->GetStartLocation();
	MovementDirection.Normalize();

	CurrentCharacter->SetActorRotation(MovementDirection.Rotation());
}

// Use linear interpolation to move the player across tiles
void APolarGameModeBase::LerpCharacterLocation(float Alpha)
{
	FVector LerpedLocation = FMath::Lerp(CurrentCharacter->GetStartLocation(), CurrentCharacter->GetEndLocation(), Alpha);

	CurrentCharacter->SetActorLocation(LerpedLocation);
}

// Reset variables once linear interpolation is complete
void APolarGameModeBase::FinishPlayerMove()
{
	CurrentPlayer->SetLerpActive(false);

	CurrentCharacter->SetStartLocation(CurrentCharacter->GetActorLocation());
	CurrentCharacter->SetEndLocation(CurrentCharacter->GetActorLocation());
	CurrentCharacter->GetDirectionalArrows()->SetActorRotation(FRotator::ZeroRotator);

	if (TileToRemove)
		GridColumns[TileToRemove->GetTileCoordinates().XCoordinate].GridRows[TileToRemove->GetTileCoordinates().YCoordinate]->DestroyTile();

	StartPlayerTurn();
}

// Print out the coordinates for each tile in the grid
void APolarGameModeBase::PrintOutGridCoordinates()
{
	for (int x = 0; x < GridColumns.Num(); x++)
	{
		for (int y = 0; y < GridColumns[x].GridRows.Num(); y++)
		{
			UE_LOG(LogTemp, Warning, TEXT("Tile: (%d, %d)"), GridColumns[x].GridRows[y]->GetTileCoordinates().XCoordinate, GridColumns[x].GridRows[y]->GetTileCoordinates().YCoordinate)
		}
	}
}

/*
* How to access tile : GridColumns[x].GridRows[y]
*
* EX: GridColumns[4].GridRows[2]
* Columns = Width / X coordinate
* Rows = Length / Y coordinate
*/