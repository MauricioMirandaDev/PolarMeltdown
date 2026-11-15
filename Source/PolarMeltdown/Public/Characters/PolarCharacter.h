
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PolarCharacter.generated.h"

class ADirectionalArrows; 
class APolarPlayerController;
class ATile;

UCLASS()
class POLARMELTDOWN_API APolarCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	APolarCharacter();

	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Getter function for DirectionalArrows
	ADirectionalArrows* GetDirectionalArrows(); 

	// Setter function for ControllerRef
	void SetPlayerController(APolarPlayerController* NewController);

	// Getter and setter functions for StartLocation
	FVector GetStartLocation();

	void SetStartLocation(FVector NewStartLocation);

	// Getter and setter funtions for EndLocation
	FVector GetEndLocation();

	void SetEndLocation(FVector NewEndLocation);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	// Components for camera
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	class USpringArmComponent* SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	class UCameraComponent* Camera;

	// Components and variables for gameplay
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<ADirectionalArrows> ArrowClass;

	ADirectionalArrows* DirectionalArrows; 

	APolarPlayerController* ControllerRef;

	FVector StartLocation;

	FVector EndLocation;
};
