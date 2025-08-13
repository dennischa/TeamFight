// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/TFCharacterNonPlayer.h"

#include "AI/TFAIController.h"

ATFCharacterNonPlayer::ATFCharacterNonPlayer()
{
	AIControllerClass = ATFAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}


