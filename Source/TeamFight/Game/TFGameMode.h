// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "TFGameMode.generated.h"

/**
 * 
 */
UCLASS()
class TEAMFIGHT_API ATFGameMode : public AGameMode
{
	GENERATED_BODY()

public:
	ATFGameMode();
	void BeginPlay() override;
	void SpawnNPCs();

protected:
	UPROPERTY(EditDefaultsOnly, Category=NPC)
	TSubclassOf<class ATFCharacterNonPlayer> NPCClass;

	UPROPERTY(EditAnywhere, Category=NPC)
	int32 NumNPCs = 300;

	bool GetRandomPointOnNav(FVector& OutLoc) const;
};
