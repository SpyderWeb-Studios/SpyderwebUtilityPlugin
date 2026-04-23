// Fill out your copyright notice in the Description page of Project Settings.


#include "Subsystems/TimeDilationWrapperSubsystem.h"


void UTimeDilationWrapperSubsystem::SetGlobalTimeDilation(float NewTimeDilation)
{
	if(!bIsTimeDilationEnabled)
	{
		UE_LOG(LogBlueprintUserMessages, Warning, TEXT("Time Dilation is disabled. Cannot set global time dilation."));
		return;
	}
	
	UWorld* const World = GEngine->GetWorldFromContextObject(GetWorld(), EGetWorldErrorMode::LogAndReturnNull);
	if (World != nullptr)
	{
		AWorldSettings* const WorldSettings = World->GetWorldSettings();
		if (WorldSettings != nullptr)
		{
			float const ActualTimeDilation = WorldSettings->SetTimeDilation(NewTimeDilation);
			if (NewTimeDilation != ActualTimeDilation)
			{
				UE_LOG(LogBlueprintUserMessages, Warning, TEXT("Time Dilation must be between %f and %f.  Clamped value to that range."), WorldSettings->MinGlobalTimeDilation, WorldSettings->MaxGlobalTimeDilation);
			}

			OnTimeDilationChanged.Broadcast(ActualTimeDilation);
			OnTimeDilationInverseChanged.Broadcast(1.0f / ActualTimeDilation);

			ApplyTimeDilationToActors(1.0f / ActualTimeDilation);
		}
	}
}

void UTimeDilationWrapperSubsystem::RegisterTimeDilationResistantActor(AActor* Actor)
{
	
	RegisteredTimeDilationResistantActors.AddUnique(Actor);
}

void UTimeDilationWrapperSubsystem::UnregisterTimeDilationResistantActor(AActor* Actor)
{
	RegisteredTimeDilationResistantActors.Remove(Actor);
}

void UTimeDilationWrapperSubsystem::ToggleTimeDilation(bool bEnable)
{
	if (!bEnable)
	{
		SetGlobalTimeDilation(1.0f); // Reset to normal time dilation
	}
	bIsTimeDilationEnabled = bEnable;
}

void UTimeDilationWrapperSubsystem::ApplyTimeDilationToActors(float TimeDilation)
{
	UE_LOG(LogTemp, Log, TEXT("Applying Time Dilation: %f to %d actors"), TimeDilation, RegisteredTimeDilationResistantActors.Num());
	for(AActor* Actor : RegisteredTimeDilationResistantActors)
	{
		if (IsValid(Actor))
		{
			// Apply the time dilation to the actor
			Actor->CustomTimeDilation = TimeDilation;
		}
	}
}