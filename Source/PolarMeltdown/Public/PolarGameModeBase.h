
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "PolarMeltdown/Public/MapInfo.h"
#include "PolarGameModeBase.generated.h"

class ATile;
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

	// Events and function for gameplay
	UFUNCTION(BlueprintImplementableEvent)
	void CreatePlayerTwo(); 

	UFUNCTION(BlueprintImplementableEvent)
	void CreatePlayerThree();

	UFUNCTION(BlueprintImplementableEvent)
	void CreatePlayerFour();

	UFUNCTION(BlueprintImplementableEvent)
	void MovePlayer();

	ATile* TileTrace(FVector TraceStart, FVector TraceEnd);

protected:

private:
	// Components, functions, data structures, and variables for gameplay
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

	// Player controller references
	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	APolarPlayerController* PlayerOne;
		
	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	APolarPlayerController* PlayerTwo;

	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	APolarPlayerController* PlayerThree;

	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	APolarPlayerController* PlayerFour;

	APolarPlayerController* CurrentPlayer;

	APolarCharacter* CurrentCharacter; 

	// Helper functions
	void PrintOutGridCoordinates();
};
