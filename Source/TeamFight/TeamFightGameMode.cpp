// Copyright Epic Games, Inc. All Rights Reserved.

#include "TeamFightGameMode.h"
#include "TeamFightPlayerController.h"
#include "TeamFightCharacter.h"
#include "UObject/ConstructorHelpers.h"

ATeamFightGameMode::ATeamFightGameMode()
{
	// use our custom PlayerController class
	PlayerControllerClass = ATeamFightPlayerController::StaticClass();

	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/TopDown/Blueprints/BP_TopDownCharacter"));
	if (PlayerPawnBPClass.Class != nullptr)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}

	// set default controller to our Blueprinted controller
	static ConstructorHelpers::FClassFinder<APlayerController> PlayerControllerBPClass(TEXT("/Game/TopDown/Blueprints/BP_TopDownPlayerController"));
	if(PlayerControllerBPClass.Class != NULL)
	{
		PlayerControllerClass = PlayerControllerBPClass.Class;
	}
}