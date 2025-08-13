// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/TFGameMode.h"

#include "EngineUtils.h"
#include "NavigationSystem.h"
#include "TeamFight.h"
#include "TeamFightPlayerController.h"
#include "Character/TFCharacterNonPlayer.h"
#include "Kismet/KismetMathLibrary.h"
#include "NavMesh/NavMeshBoundsVolume.h"

ATFGameMode::ATFGameMode()
{
	static ConstructorHelpers::FClassFinder<ATFCharacterNonPlayer> NPCClassRef(TEXT("/Script/Engine.Blueprint'/Game/TopDown/Blueprints/BP_TFCharacterNonPlayer.BP_TFCharacterNonPlayer_C'"));
	if (NPCClassRef.Class)
	{
		NPCClass = NPCClassRef.Class;
	}

	// 임시 코드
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

void ATFGameMode::BeginPlay()
{
	Super::BeginPlay();

	// Server Only
	SpawnNPCs();
}

void ATFGameMode::SpawnNPCs()
{
	if (!ensure(NPCClass))
		return;

	const FVector Origin = FVector::ZeroVector;

	for (int32 i=0; i < NumNPCs; i++)
	{
		FVector SpawnLoc;
		if (GetRandomPointOnNav(SpawnLoc))
		{
			const FRotator SpawnRot = FRotator::ZeroRotator;
			FActorSpawnParameters Params;
			Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

			auto* NPC = GetWorld()->SpawnActor<ATFCharacterNonPlayer>(NPCClass, SpawnLoc, SpawnRot, Params);

			if (!NPC)
			{
				TF_LOG(LogTF, Warning, TEXT("%s"), TEXT("Failed tp Spawn NPC"));
				//UE_LOG(LogTemp, Warning, TEXT("NPC spawn failed (%d)"), i);
				continue;
			}
		}
		
	}
}

bool ATFGameMode::GetRandomPointOnNav(FVector& OutLoc) const
{
	UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(GetWorld());
	if (!NavSys) return false;
	
	for (auto Vol : TActorRange<ANavMeshBoundsVolume>(GetWorld()))
	{
		// 볼륨의 바운딩 박스
		const FBox Box = Vol->GetComponentsBoundingBox(true);
		const FVector Center = Box.GetCenter();
		const FVector Extent = Box.GetExtent();

		// 4) 박스 내부의 임의 점
		const FVector Candidate = UKismetMathLibrary::RandomPointInBoundingBox(Center, Extent);

		// 5) 그 점을 네비 메시로 스냅(ProjectPointToNavigation)
		FNavLocation Projected;
		// QueryExtent: 수직/수평 허용 오차 (맵 스케일에 맞게 조정)
		const FVector QueryExtent(300.f, 300.f, 1000.f);

		if (NavSys->ProjectPointToNavigation(Candidate, Projected, QueryExtent))
		{
			OutLoc = Projected.Location;
			return true;
		}
	}

	return false;
}
