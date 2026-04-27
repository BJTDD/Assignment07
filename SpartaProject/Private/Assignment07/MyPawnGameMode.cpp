// Fill out your copyright notice in the Description page of Project Settings.


#include "Assignment07/MyPawnGameMode.h"
#include "Assignment07/MyPawn.h"
#include "Assignment07/MyPawnController.h"

AMyPawnGameMode::AMyPawnGameMode()
{
	DefaultPawnClass = AMyPawn::StaticClass();
	PlayerControllerClass = AMyPawnController::StaticClass();
}
