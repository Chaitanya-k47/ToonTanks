// Fill out your copyright notice in the Description page of Project Settings.


#include "Tank.h"
#include "Camera/CameraComponent.h"      // For UCameraComponent
#include "GameFramework/SpringArmComponent.h" // For USpringArmComponent
#include "DrawDebugHelpers.h" // For debugging purposes, if needed

ATank::ATank()
{
    PrimaryActorTick.bCanEverTick = true;

    CameraPivot = CreateDefaultSubobject<USceneComponent>(TEXT("Camera Pivot"));
    CameraPivot->SetupAttachment(RootComponent);

    SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm"));
    SpringArm->SetupAttachment(CameraPivot);

    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Camera->SetupAttachment(SpringArm);

}

// Called when the game starts or when spawned
void ATank::BeginPlay()
{
	Super::BeginPlay();

    PlayerControllerPtr = Cast<APlayerController>(GetController());

}

// Called every frame
void ATank::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

    if(PlayerControllerPtr)
    {
        FHitResult HitResult;
        PlayerControllerPtr->GetHitResultUnderCursor(ECollisionChannel::ECC_Visibility, false, HitResult);

        RotateTurret(HitResult.ImpactPoint);
    }    

}

// Called to bind functionality to input
void ATank::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &ATank::Move);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &ATank::Turn);

    PlayerInputComponent->BindAction(TEXT("Fire"), IE_Pressed, this, &ATank::Fire);

}

void ATank::Move(float Value)
{
    FVector DeltaLocation = FVector::ZeroVector;
    DeltaLocation.X = Value*Speed*(GetWorld()->GetDeltaSeconds());
    AddActorLocalOffset(DeltaLocation, true);
}

void ATank::Turn(float Value)
{
    FRotator DeltaRotation = FRotator::ZeroRotator;
    DeltaRotation.Yaw = Value*TurnRate*(GetWorld()->GetDeltaSeconds());
    AddActorLocalRotation(DeltaRotation, true);
}

void ATank::HandleDestruction()
{
    Super::HandleDestruction();
    SetActorHiddenInGame(true);
    SetActorTickEnabled(false);
}

void ATank::RotateTurret(FVector LookAtTarget)
{
    Super::RotateTurret(LookAtTarget); // Call the base class method to rotate the turret

    FVector ToTarget = LookAtTarget - (CameraPivot->GetComponentLocation());
	FRotator LookAtRotation = FRotator(0.f, ToTarget.Rotation().Yaw, 0.f);

	CameraPivot->SetWorldRotation(
		FMath::RInterpTo(
			CameraPivot->GetComponentRotation(),
			LookAtRotation,
			GetWorld()->GetDeltaSeconds(),
			2.5 // Interpolation speed (degrees per second)
		)
	);
}
