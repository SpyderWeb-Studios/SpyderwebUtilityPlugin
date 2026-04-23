// Fill out your copyright notice in the Description page of Project Settings.
#include "FunctionLibraries/SpyderwebTextureUtilityLibrary.h"

#include "Engine/Texture2DArray.h"

int USpyderwebTextureUtilityLibrary::GetNumberOfTexturesInArray(UTexture2DArray* Textures)
{
	if(!IsValid(Textures))
	{
		return 0;
	}
	
	return Textures->GetArraySize();
}