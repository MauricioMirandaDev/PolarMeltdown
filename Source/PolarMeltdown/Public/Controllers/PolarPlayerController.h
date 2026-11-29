
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputActionValue.h"
#include "PolarPlayerController.generated.h"

class UInputAction;
class APolarCharacter; 

UCLASS()
class POLARMELTDOWN_API APolarPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	// Set default values
	APolarPlayerController();

	// Called when the game starts
	virtual void BeginPlay() override; 

	void SetDebugTextColor(FColor Color);

	FColor DebugTextColor; 

	// Getter and setter functions to access OwningCharacter
	APolarCharacter* GetOwningCharacter(); 

	void SetOwningCharacter(APolarCharacter* PolarCharacter);

	// Getter and setter functions to access bCanMove
	bool GetCanMove();

	void SetCanMove(bool bNewCanMove);

	// Getter and setter functions to access bLerpActive
	bool GetLerpActive();

	void SetLerpActive(bool bNewLerpActive);

	// Getter and setter functions to access bSpunWheel
	bool GetSpunWheel();

	void SetSpunWheel(bool bNewSpunWheel);

	// Getter and setter functions to access AmountOfMoves
	int32 GetAmountOfMoves();

	void SetAmountOfMoves(int32 NewAmountOfMoves);

	// Getter and setter functions to access bHasDiagonalAbility
	bool GetHasDiagonalAbility();

	void SetHasDiagonalAbility(bool bNewHasAbility);

	// Functions for switching input mapping contexts
	void SwitchToMoveMapping();

	void SwitchToSpinMapping();

	void ResetMappings();

protected:
	// Called to bind functionality to input
	virtual void SetupInputComponent() override;

private:
	// Components, functions, and variables for enhanced input system 
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enhanced Input System", meta = (AllowPrivateAccess = "true"))
	class UInputMappingContext* InputMappingContext_MoveCharacter;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enhanced Input System", meta = (AllowPrivateAccess = "true"))
	class UInputMappingContext* InputMappingContext_SpinWheel;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enhanced Input System", meta = (AllowPrivateAccess = "true"))
	UInputAction* InputAction_Move;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enhanced Input System", meta = (AllowPrivateAccess = "true"))
	UInputAction* InputAction_SelectDirection;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enhanced Input System", meta = (AllowPrivateAccess = "true"))
	UInputAction* InputAction_StopWheel;

	void CallMove();

	void CallSelectDirection(const FInputActionValue& Value);

	void CallStopWheel();

	void StopShowingDirection();

	APolarCharacter* OwningCharacter; 

	// Components for gameplay
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Gameplay", meta = (AllowPrivateAccess = "true"))
	bool bCanMove;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Gameplay", meta = (AllowPrivateAccess = "true"))
	bool bLerpActive;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Gameplay", meta = (AllowPrivateAccess = "true"))
	bool bSpunWheel;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Gameplay", meta = (AllowPrivateAccess = "true"))
	int32 AmountOfMoves;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gameplay", meta = (AllowPrivateAccess = "true"))
	bool bHasDiagonalAbility;

	bool IsDestinationValid();

	class APolarGameModeBase* GameModeRef;
};
