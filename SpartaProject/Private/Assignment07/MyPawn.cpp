// Fill out your copyright notice in the Description page of Project Settings.


#include "Assignment07/MyPawn.h"
#include "Assignment07/MyPawnController.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"


// Sets default values
AMyPawn::AMyPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	// 1. 캡슐 컴포넌트를 루트 컴포넌트로
	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComp"));
	CapsuleComp->InitCapsuleSize(42.f, 96.f);
	CapsuleComp->SetSimulatePhysics(false);
	CapsuleComp->SetCollisionProfileName(TEXT("Pawn"));
	SetRootComponent(CapsuleComp);

    // 2. SkeletalMesh → Root에 부착
    MeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("MeshComp"));
    MeshComp->SetupAttachment(CapsuleComp);
    MeshComp->SetSimulatePhysics(false);
    MeshComp->SetRelativeLocation(FVector(0.f, 0.f, -96.f));

    // 3. SpringArm → Root에 부착
    SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComp"));
    SpringArmComp->SetupAttachment(CapsuleComp);
    SpringArmComp->TargetArmLength = 300.f;
    SpringArmComp->bUsePawnControlRotation = false;

    // 4. Camera → SpringArm에 부착
    CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComp"));
    CameraComp->SetupAttachment(SpringArmComp, USpringArmComponent::SocketName);
    CameraComp->bUsePawnControlRotation = false;
}

// Called to bind functionality to input
void AMyPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        // MyPawnController에서 IA를 가져옴
        if (AMyPawnController* PC = Cast<AMyPawnController>(GetController()))
        {
            if (PC->MoveAction)
            {
                EnhancedInput->BindAction(
                    PC->MoveAction, ETriggerEvent::Triggered, this, &AMyPawn::Move);
            }
            if (PC->LookAction)
            {
                EnhancedInput->BindAction(
                    PC->LookAction, ETriggerEvent::Triggered, this, &AMyPawn::Look);
            }
        }
    }
}

void AMyPawn::Move(const FInputActionValue& Value)
{
    FVector2D Input = Value.Get<FVector2D>();
    UE_LOG(LogTemp, Warning, TEXT("Move Input: X=%f, Y=%f"), Input.X, Input.Y);

    // 로컬 기준 이동 (Forward = X, Right = Y)
    FVector Direction = FVector(Input.X, Input.Y, 0.f);
    FVector DeltaMove = Direction * MoveSpeed * GetWorld()->GetDeltaSeconds();

    AddActorLocalOffset(DeltaMove, false);
}

void AMyPawn::Look(const FInputActionValue& Value)
{
    FVector2D Input = Value.Get<FVector2D>();

    // Yaw -> Pawn 자체 회전
    float YawValue = Input.X * MouseSensitivity;
    AddActorLocalRotation(FRotator(0.f, YawValue, 0.f));

    // Pitch -> SpringArm에만 적용 (Pawn 뒤집힘 방지)
    float PitchValue = Input.Y * MouseSensitivity * -1.f;
    FRotator CurrentRot = SpringArmComp->GetRelativeRotation();
    float NewPitch = FMath::Clamp(CurrentRot.Pitch + PitchValue, -80.f, 80.f);
    SpringArmComp->SetRelativeRotation(FRotator(NewPitch, 0.f, 0.f));
}