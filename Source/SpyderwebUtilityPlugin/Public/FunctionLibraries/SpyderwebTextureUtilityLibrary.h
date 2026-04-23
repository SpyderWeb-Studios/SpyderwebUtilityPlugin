// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Runtime/Engine/Classes/Kismet/BlueprintFunctionLibrary.h"
#include "SpyderwebTextureUtilityLibrary.generated.h"

/**
 * 
 */
UCLASS()
class SPYDERWEBUTILITYPLUGIN_API USpyderwebTextureUtilityLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable, Category = "Texture Utility")
	static int GetNumberOfTexturesInArray(UTexture2DArray* Textures);
};
