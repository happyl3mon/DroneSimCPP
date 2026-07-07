// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "InputActionValue.h"
#include "InputAction.h"
#include "EnhancedInputSubsystems.h"

#include "DronePawn.generated.h"

UCLASS()
class DRONESIMCPP_API ADronePawn : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ADronePawn();

	// Input Functions --------------------------------------

	// Throttle
	void HandleThrottle(const FInputActionValue& Value);

	// Pitch
	void HandlePitch(const FInputActionValue& Value);

	// Yaw
	void HandleYaw(const FInputActionValue& Value);

	// Roll
	void HandleRoll(const FInputActionValue& Value);


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;



	// Movement Variables --------------------------------------
	
	// Drone Physics -- Exposed to BP
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Drone Physics")
	float MaxThrust = 500.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone Physics")
	float CurrentThrust = 500.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Drone Physics")
	float Drag = 200.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Drone Physics")
	float Mass = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Drone Physics")
	float Gravity = 10.0f;

	// Input Multipliers -- Exposed to BP

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone Input Mulitpliers")
	float PitchSpeed = 5.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone Input Mulitpliers")
	float YawSpeed = 5.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone Input Mulitpliers")
	float RollSpeed = 5.0f;

	// InputActions -- Exposed to BP

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UInputAction* IA_Throttle;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UInputAction* IA_Pitch;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UInputAction* IA_Yaw;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UInputAction* IA_Roll;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UInputMappingContext* DroneMappingContext;

	// Input Trackers
	float ThrottleInput = 0.0f;
	float PitchInput = 0.0f;
	float YawInput = 0.0f;
	float RollInput = 0.0f;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
