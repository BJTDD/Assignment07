// Fill out your copyright notice in the Description page of Project Settings.


#include "Assignment07/MyPawnController.h"
#include "EnhancedInputSubsystems.h"

AMyPawnController::AMyPawnController()
	: InputMappingContext(nullptr)
	, MoveAction(nullptr)
	, LookAction(nullptr)
{
}

void AMyPawnController::BeginPlay()
{
	Super::BeginPlay();

	// 컨트롤로가 조종하고 있는 로컬 플레이어 객체 반환
	if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			if (InputMappingContext)
			{
				Subsystem->AddMappingContext(InputMappingContext, 0);
			}
		}
	}
}
