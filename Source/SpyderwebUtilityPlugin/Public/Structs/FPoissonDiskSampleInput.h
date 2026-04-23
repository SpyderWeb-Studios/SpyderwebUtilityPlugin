#pragma once
#include "CoreMinimal.h"
#include "FPoissonDiskSampleInput.generated.h"

USTRUCT(BlueprintType)
struct FPoissonDiskInput
{

	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Poisson Disc Sampling")
	FVector Center;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Poisson Disc Sampling")
	float Radius;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Poisson Disc Sampling")
	int32 NumPoints;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Poisson Disc Sampling")
	float MinDistance;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Poisson Disc Sampling")
	int32 MaxSamples;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Poisson Disc Sampling")
	bool bFlatten;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Poisson Disc Sampling")
	int32 Seed;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Poisson Disc Sampling")
	bool bDebugDraw;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Poisson Disc Sampling")
	float DebugLifetime;

	FPoissonDiskInput()
		: Center(FVector::ZeroVector)
		, Radius(100.f)
		, NumPoints(100)
		, MinDistance(10.f)
		, MaxSamples(30)
		, bFlatten(false)
		, Seed(0)
		, bDebugDraw(false)
		, DebugLifetime(10.f)
	{}
};