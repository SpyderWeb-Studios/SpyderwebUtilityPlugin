// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "TimeDilationWrapperSubsystem.generated.h"

/**
 * 
 */
UCLASS()
class SPYDERWEBUTILITYPLUGIN_API UTimeDilationWrapperSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTimeDilationDelegate, float, NewTimeDilation);

public:

	UPROPERTY(BlueprintAssignable, Category = "Time Dilation")
	FTimeDilationDelegate OnTimeDilationChanged;

	UPROPERTY(BlueprintAssignable, Category = "Time Dilation")
	FTimeDilationDelegate OnTimeDilationInverseChanged;

	UFUNCTION(BlueprintAuthorityOnly, BlueprintCallable, Category = "Time Dilation")
	void SetGlobalTimeDilation(float NewTimeDilation);

	UFUNCTION(BlueprintAuthorityOnly, BlueprintCallable, Category = "Time Dilation")
	void RegisterTimeDilationResistantActor(AActor* Actor);

	UFUNCTION(BlueprintAuthorityOnly, BlueprintCallable, Category = "Time Dilation")
	void UnregisterTimeDilationResistantActor(AActor* Actor);

	UFUNCTION(BlueprintAuthorityOnly, BlueprintCallable, Category = "Time Dilation")
	void ToggleTimeDilation(bool bEnable);
	
protected:

	UPROPERTY(BlueprintReadOnly, Category = "Time Dilation Wrapper")
	TArray<AActor*> RegisteredTimeDilationResistantActors;

	void ApplyTimeDilationToActors(float TimeDilation);

	bool bIsTimeDilationEnabled = true;
};
