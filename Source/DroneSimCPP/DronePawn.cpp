// Fill out your copyright notice in the Description page of Project Settings.


#include "DronePawn.h"
#include "EnhancedInputComponent.h"

// Sets default values
ADronePawn::ADronePawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ADronePawn::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PlayerController = Cast<APlayerController>(Controller);

	if (PlayerController) {
		ULocalPlayer* LocalPlayer = PlayerController->GetLocalPlayer();

		if (LocalPlayer) {
			UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();

			if (Subsystem) {
				Subsystem->AddMappingContext(DroneMappingContext, 0);
			}
		}
	}
	
}

// Called every frame
void ADronePawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ADronePawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UE_LOG(LogTemp, Warning, TEXT("SetupPlayerInputComponent called"));

	UEnhancedInputComponent* EnhancedInputComponent =
		Cast<UEnhancedInputComponent>(PlayerInputComponent);
	
	if (EnhancedInputComponent) {

		UE_LOG(LogTemp, Warning, TEXT("Enhanced Input Component found"));

		EnhancedInputComponent->BindAction(
			IA_Throttle,
			ETriggerEvent::Triggered,
			this,
			&ADronePawn::HandleThrottle);

		EnhancedInputComponent->BindAction(
			IA_Pitch,
			ETriggerEvent::Triggered,
			this,
			&ADronePawn::HandlePitch);

		EnhancedInputComponent->BindAction(
			IA_Yaw,
			ETriggerEvent::Triggered,
			this,
			&ADronePawn::HandleYaw);

		EnhancedInputComponent->BindAction(
			IA_Roll,
			ETriggerEvent::Triggered,
			this,
			&ADronePawn::HandleRoll);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Enhanced Input Component cast failed"));
	}

}

void ADronePawn::HandleThrottle(const FInputActionValue& Value) {

	ThrottleInput = Value.Get<float>();
	UE_LOG(LogTemp, Warning, TEXT("Throttle: %f"), ThrottleInput);
}

void ADronePawn::HandlePitch(const FInputActionValue& Value) {

	PitchInput = Value.Get<float>();
	UE_LOG(LogTemp, Warning, TEXT("Pitch: %f"), PitchInput);
}

void ADronePawn::HandleYaw(const FInputActionValue& Value) {

	YawInput = Value.Get<float>();
	UE_LOG(LogTemp, Warning, TEXT("Yaw: %f"), YawInput);
}

void ADronePawn::HandleRoll(const FInputActionValue& Value) {

	RollInput = Value.Get<float>();
	UE_LOG(LogTemp, Warning, TEXT("Roll: %f"), RollInput);
}

