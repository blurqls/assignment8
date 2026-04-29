// Fill out your copyright notice in the Description page of Project Settings.

#include "TestGameMode.h"
#include "assignment8/TestCharacter.h"
#include "assignment8/TestCharacterController.h"

ATestGameMode::ATestGameMode()
{
	DefaultPawnClass = ATestCharacter::StaticClass();
	PlayerControllerClass = ATestCharacterController::StaticClass();
	
}
