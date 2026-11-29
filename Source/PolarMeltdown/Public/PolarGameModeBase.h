
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "PolarMeltdown/Public/MapInfo.h"
#include "PolarGameModeBase.generated.h"

class ATile;
class AWheel; 
class APolarCharacter; 
class APolarPlayerController; 

USTRUCT(BlueprintType)
struct FTileRow
{
	GENERATED_BODY()

	TArray<ATile*> GridRows;

	FTileRow()
	{
		GridRows.Empty();
	}
};

UCLASS()
class POLARMELTDOWN_API APolarGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	// Sets default values
	APolarGameModeBase();

	// Calls BeginPlay() on actors
	virtual void StartPlay() override;

	// Getter function to access ActiveWheel
	AWheel* GetActiveWheel();

	// Events and functions for gameplay
	UFUNCTION(BlueprintImplementableEvent)
	void CreatePlayerTwo(); 

	UFUNCTION(BlueprintImplementableEvent)
	void CreatePlayerThree();

	UFUNCTION(BlueprintImplementableEvent)
	void CreatePlayerFour();

	UFUNCTION(BlueprintImplementableEvent)
	void MovePlayer();

	UFUNCTION(BlueprintImplementableEvent)
	void StartSpinningWheel();

	UFUNCTION(BlueprintImplementableEvent)
	void StopSpinningWheel();

	ATile* TileTrace(FVector TraceStart, FVector TraceEnd);

protected:

private:
	// Components, functions, data structures, and variables for grid and movement
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<ATile> TileClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<APolarCharacter> PlayerClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	class UDataTable* PolarGameDataTable; 

	void InitializeGrid();

	UFUNCTION(BlueprintCallable)
	void InitializePlayer(APolarPlayerController* PlayerController, FVector SpawnLocation, FRotator SpawnRotation);

	void IterateThroughTileNeighbors(int32 XCoord, int32 YCoord);

	void StartPlayerTurn();

	void EndPlayerTurn();

	UFUNCTION(BlueprintCallable)
	void PreparePlayerMove();

	UFUNCTION(BlueprintCallable)
	void LerpCharacterLocation(float Alpha);

	UFUNCTION(BlueprintCallable)
	void FinishPlayerMove();

	TArray<FTileRow> GridColumns;

	FMapInfo* SelectedMap;

	ATile* TileToRemove;

	// Components and variables for spinning move and ability wheels
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AWheel> MoveWheelClass;

	UPROPERTY(BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	AWheel* ActiveWheel;

	void InitializeMoveWheel();

	UFUNCTION(BlueprintCallable)
	void FinishWheelSpin();

	void AssignMoves(float SpinAmount);

	AWheel* MoveWheel;

	// Components, functions, data structures, and variables for players
	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	APolarPlayerController* PlayerOne;
		
	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	APolarPlayerController* PlayerTwo;

	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	APolarPlayerController* PlayerThree;

	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	APolarPlayerController* PlayerFour;

	void SwapToNextPlayer();

	TArray<APolarPlayerController*> TurnOrder;

	APolarPlayerController* CurrentPlayer;

	APolarCharacter* CurrentCharacter; 

	int32 CurrentPlayerIndex;

	// Helper functions
	void PrintOutGridCoordinates();
};
