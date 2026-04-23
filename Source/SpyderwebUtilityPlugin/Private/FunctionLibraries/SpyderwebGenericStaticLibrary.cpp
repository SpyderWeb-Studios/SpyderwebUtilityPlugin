// Fill out your copyright notice in the Description page of Project Settings.


#include "FunctionLibraries/SpyderwebGenericStaticLibrary.h"

#include "GameFramework/GameModeBase.h"
#include "GameFramework/GameStateBase.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

#pragma region Time

float USpyderwebGenericStaticLibrary::GetRealTimeDeltaSeconds(const UObject* WorldContext)
{
	return WorldContext ? WorldContext->GetWorld()->GetRealTimeDeltaSeconds() : 0.f;
}

bool USpyderwebGenericStaticLibrary::GetAllSupportedResolutionsWithNames(TMap<FName, FIntPoint>& Resolutions)
{
	TArray<FIntPoint> ResArray;
	if (UKismetSystemLibrary::GetSupportedFullscreenResolutions(ResArray))
	{
		for (const FIntPoint& Res : ResArray)
		{
			FName ResName = FName(*FString::Printf(TEXT("%dx%d"), Res.X, Res.Y));
			Resolutions.Add(ResName, Res);
		}
		return true;
	}
	return false;
	
}

AGameModeBase* USpyderwebGenericStaticLibrary::GetGameModeAs(const UObject* WorldContextObject, TSubclassOf<AGameModeBase> GameMode)
{
	AGameModeBase* const CurrentGameMode = UGameplayStatics::GetGameMode(WorldContextObject);
	return CurrentGameMode && CurrentGameMode->IsA(GameMode) ? CurrentGameMode : nullptr;
}

AGameStateBase* USpyderwebGenericStaticLibrary::GetGameStateAs(const UObject* WorldContextObject, TSubclassOf<AGameStateBase> GameState)
{
	AGameStateBase* const CurrentGameState = UGameplayStatics::GetGameState(WorldContextObject);
	return CurrentGameState && CurrentGameState->IsA(GameState) ? CurrentGameState : nullptr;
}

#pragma endregion 
