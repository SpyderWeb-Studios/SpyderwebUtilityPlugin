// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "SpyderwebGenericStaticLibrary.generated.h"

/**
 * 
 */
UCLASS()
class SPYDERWEBUTILITYPLUGIN_API USpyderwebGenericStaticLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()


	
#pragma region Time

	UFUNCTION(BlueprintPure, Category="Time", meta=(Keywords="DeltaSeconds, Real Time, WorldContextObject", 
		WorldContext="WorldContextObject"))
	static float GetRealTimeDeltaSeconds(const UObject* WorldContext);
	
#pragma endregion

	UFUNCTION(BlueprintCallable, Category="System", meta=(Keywords="Resolutions, Supported Resolutions"))
	static bool GetAllSupportedResolutionsWithNames(TMap<FName, FIntPoint>& Resolutions);

	UFUNCTION(BlueprintPure, Category="Game", meta=(WorldContext="WorldContextObject", DeterminesOutputType="GameMode"))
	static class AGameModeBase* GetGameModeAs(const UObject* WorldContextObject, TSubclassOf<AGameModeBase> GameMode);

	UFUNCTION(BlueprintPure, Category="Game", meta=(WorldContext="WorldContextObject", DeterminesOutputType="GameState"))
	static class AGameStateBase* GetGameStateAs(const UObject* WorldContextObject, TSubclassOf<AGameStateBase> GameState);
	
};