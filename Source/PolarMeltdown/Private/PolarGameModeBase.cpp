
#include "PolarGameModeBase.h"
#include "Engine/DataTable.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "PolarMeltdown/Public/Actors/DirectionalArrows.h"
#include "PolarMeltdown/Public/Actors/Tile.h"
#include "PolarMeltdown/Public/Actors/Wheel.h"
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
	CurrentPlayerIndex = 0;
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
		InitializeMoveWheel();

		TurnOrder.Add(PlayerOne);
		TurnOrder.Add(PlayerTwo);
		//TurnOrder.Add(PlayerThree);
		//TurnOrder.Add(PlayerFour);

		CurrentPlayerIndex = TurnOrder.Num();
		SwapToNextPlayer();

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
							NewTile->SetIsOccupied(true);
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
							InitializePlayer(PlayerTwo, NewTile->GetActorLocation() + FVector(0.0f, 0.0f, 100.0f), FRotator(0.0f, 90.0f, 0.0f));
							NewTile->SetIsOccupied(true);
						}

						NewRow.GridRows.Add(NewTile);
						break;
					case '3':
						NewTile = GetWorld()->SpawnActor<ATile>(TileClass, SpawnLocation, SpawnRotation, SpawnParameters);
						NewTile->SetTileCoordinates(x, y);

						/*CreatePlayerThree();

						if (PlayerThree)
						{
							PlayerThree->SetDebugTextColor(FColor::Green);
							InitializePlayer(PlayerThree, NewTile->GetActorLocation() + FVector(0.0f, 0.0f, 100.0f), FRotator(0.0f, 90.0f, 0.0f));
							NewTile->SetIsOccupied(true);
						}*/

						NewRow.GridRows.Add(NewTile);
						break;
					case '4':
						NewTile = GetWorld()->SpawnActor<ATile>(TileClass, SpawnLocation, SpawnRotation, SpawnParameters);
						NewTile->SetTileCoordinates(x, y);

						/*CreatePlayerFour();
						
						if (PlayerFour)
						{
							PlayerFour->SetDebugTextColor(FColor::Yellow);
							InitializePlayer(PlayerFour, NewTile->GetActorLocation() + FVector(0.0f, 0.0f, 100.0f), FRotator(0.0f, 90.0f, 0.0f));
							NewTile->SetIsOccupied(true);
						}*/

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
				SpawnLocation.Y += 100.0f;
			}

			// Start a new column 1 meter to the right
			GridColumns.Add(NewRow);

			SpawnLocation.X += 100.0f;
			SpawnLocation.Y = 0.0f;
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
			if (!(x == XCoord && y == YCoord) && !GridColumns[x].GridRows[y]->GetIsEmtpy() && !GridColumns[x].GridRows[y]->GetIsOccupied())
			{				
				switch (x - XCoord)
				{
				case -1:
					switch (y - YCoord)
					{
					case -1:
						if (CurrentPlayer->GetHasDiagonalAbility())
						{
							CurrentCharacter->GetDirectionalArrows()->SetSingleArrowVisible(true, EArrowDirection::ARROW_BackwardLeft);
							NumOfOpenTiles++;
						}
						break;
					case 1:
						if (CurrentPlayer->GetHasDiagonalAbility())
						{
							CurrentCharacter->GetDirectionalArrows()->SetSingleArrowVisible(true, EArrowDirection::ARROW_BackwardRight);
							NumOfOpenTiles++;
						}
						break;
					default:
						CurrentCharacter->GetDirectionalArrows()->SetSingleArrowVisible(true, EArrowDirection::ARROW_Backward);
						NumOfOpenTiles++;
						break;
					}
					break;
				case 1:
					switch (y - YCoord)
					{
					case -1:
						if (CurrentPlayer->GetHasDiagonalAbility())
						{
							CurrentCharacter->GetDirectionalArrows()->SetSingleArrowVisible(true, EArrowDirection::ARROW_ForwardLeft);
							NumOfOpenTiles++;
						}
						break;
					case 1:
						if (CurrentPlayer->GetHasDiagonalAbility())
						{
							CurrentCharacter->GetDirectionalArrows()->SetSingleArrowVisible(true, EArrowDirection::ARROW_ForwardRight);
							NumOfOpenTiles++;
						}
						break;
					default:
						CurrentCharacter->GetDirectionalArrows()->SetSingleArrowVisible(true, EArrowDirection::ARROW_Forward);
						NumOfOpenTiles++;
						break;
					}
					break;
				default:
					switch (y - YCoord)
					{
					case -1:
						CurrentCharacter->GetDirectionalArrows()->SetSingleArrowVisible(true, EArrowDirection::ARROW_Left);
						NumOfOpenTiles++;
						break;
					case 1:
						CurrentCharacter->GetDirectionalArrows()->SetSingleArrowVisible(true, EArrowDirection::ARROW_Right);
						NumOfOpenTiles++;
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
	if (TurnOrder.Num() == 1)
	{
		CurrentPlayer->ResetMappings();
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, CurrentPlayer->DebugTextColor, TEXT("CONGRATULATIONS! YOU WIN!"));
	}
	else
	{
		TileToRemove = TileTrace(CurrentCharacter->GetActorLocation(), CurrentCharacter->GetActorLocation() - FVector(0.0f, 0.0f, 500.0f));

		if (TileToRemove)
		{
			IterateThroughTileNeighbors(TileToRemove->GetTileCoordinates().XCoordinate, TileToRemove->GetTileCoordinates().YCoordinate);

			if (!CurrentPlayer->GetCanMove())
			{
				EndPlayerTurn();
			}
			else if (!CurrentPlayer->GetSpunWheel())
			{
				CurrentPlayer->SwitchToSpinMapping();

				CurrentCharacter->GetDirectionalArrows()->SetAllArrowsVisible(false);

				ActiveWheel->SetActorLocation(CurrentCharacter->GetActorLocation() + FVector(0.0f, 0.0f, 175.0f));
				ActiveWheel->SetActorHiddenInGame(false);
				StartSpinningWheel();
			}
		}

	}
}

// End a player's turn based on what conditions
void APolarGameModeBase::EndPlayerTurn()
{
	if (!CurrentPlayer->GetCanMove())
	{
		if (GEngine)
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, CurrentPlayer->DebugTextColor, TEXT("CANNOT MOVE"));

		CurrentPlayer->ResetMappings();
		TurnOrder.Remove(CurrentPlayer);
		CurrentPlayerIndex--;
		SwapToNextPlayer();
	}
	else
	{
		if (GEngine)
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, CurrentPlayer->DebugTextColor, TEXT("OUT OF MOVES"));

		CurrentPlayer->ResetMappings();
		CurrentPlayer->SetSpunWheel(false);
		SwapToNextPlayer();
	}
}

// Prepare variables before linear interpolation
void APolarGameModeBase::PreparePlayerMove()
{
	CurrentPlayer->SetLerpActive(true);
	CurrentCharacter->GetDirectionalArrows()->SetAllArrowsVisible(false);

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
	CurrentPlayer->SetAmountOfMoves(CurrentPlayer->GetAmountOfMoves() - 1);

	CurrentCharacter->SetStartLocation(CurrentCharacter->GetActorLocation());
	CurrentCharacter->SetEndLocation(CurrentCharacter->GetActorLocation());
	CurrentCharacter->GetDirectionalArrows()->SetActorRotation(FRotator::ZeroRotator);

	if (TileToRemove)
	{
		GridColumns[TileToRemove->GetTileCoordinates().XCoordinate].GridRows[TileToRemove->GetTileCoordinates().YCoordinate]->SetIsOccupied(false);
		GridColumns[TileToRemove->GetTileCoordinates().XCoordinate].GridRows[TileToRemove->GetTileCoordinates().YCoordinate]->DestroyTile();

		ATile* NextTile = TileTrace(CurrentCharacter->GetActorLocation(), CurrentCharacter->GetActorLocation() - FVector(0.0f, 0.0f, 500.0f));
		if (NextTile)
			NextTile->SetIsOccupied(true);
	}

	if (CurrentPlayer->GetAmountOfMoves() == 0)
		EndPlayerTurn();
	else
		StartPlayerTurn();
}

// Create the wheel players will spin to earn moves
void APolarGameModeBase::InitializeMoveWheel()
{
	if (MoveWheelClass)
	{
		MoveWheel = GetWorld()->SpawnActor<AWheel>(MoveWheelClass, FVector::ZeroVector, FRotator::ZeroRotator);

		ActiveWheel = MoveWheel;
		ActiveWheel->SetActorHiddenInGame(true);
	}
}

// Proceed to the next gameplay steps once the player has finished spinning the wheel
void APolarGameModeBase::FinishWheelSpin()
{
	ActiveWheel->SetActorHiddenInGame(true);
	CurrentPlayer->SwitchToMoveMapping();

	AssignMoves(ActiveWheel->GetSpinAmount());
	
	IterateThroughTileNeighbors(TileToRemove->GetTileCoordinates().XCoordinate, TileToRemove->GetTileCoordinates().YCoordinate);

	if (!CurrentPlayer->GetCanMove())
		EndPlayerTurn();
}

// Assign a number of moves to the player who finished spinning the move wheel
void APolarGameModeBase::AssignMoves(float SpinAmount)
{
	if (SpinAmount > 0 && SpinAmount <= 60)
		CurrentPlayer->SetAmountOfMoves(1);
	else if (SpinAmount > 60 && SpinAmount <= 120)
		CurrentPlayer->SetAmountOfMoves(2);
	else if (SpinAmount > 120 && SpinAmount <= 180)
		CurrentPlayer->SetAmountOfMoves(3);
	else if (SpinAmount > 180 && SpinAmount <= 240)
		CurrentPlayer->SetAmountOfMoves(4);
	else if (SpinAmount > 240 && SpinAmount <= 300)
		CurrentPlayer->SetAmountOfMoves(5);
	else if (SpinAmount > 300 && SpinAmount <= 359)
		CurrentPlayer->SetAmountOfMoves(6);
	else if (SpinAmount == 360 || SpinAmount == 0)
		CurrentPlayer->SetAmountOfMoves(1);
}

// Switch to the next player to begin their turn
void APolarGameModeBase::SwapToNextPlayer()
{
	CurrentPlayerIndex++;
	if (CurrentPlayerIndex > TurnOrder.Num() - 1)
		CurrentPlayerIndex = 0;

	CurrentPlayer = TurnOrder[CurrentPlayerIndex];
	CurrentCharacter = CurrentPlayer->GetOwningCharacter();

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