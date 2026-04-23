#pragma once

#include "CoreMinimal.h"
#include "VectorUtil.h"
#include "Structs/FPoissonDiskSampleInput.h"
#include "Kismet/KismetMathLibrary.h"
#include "Runtime/Engine/Classes/Kismet/BlueprintFunctionLibrary.h"
#include "SpyderwebMathUtilityLibrary.generated.h"



/**
 * 
 */
UCLASS(meta=(BlueprintThreadSafe, ScriptName = "SpyderwebMathLibrary"), MinimalAPI)
class USpyderwebMathUtilityLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:

#pragma region Conversion Functions

	/*
	 * Converts an array of FVector to an array of FTransform.
	 */
	UFUNCTION(BlueprintPure, Category="Math|Conversion", meta=(ScriptMethod = "ToTransformArray",
		Keywords="vector, transform", CompactNodeTitle="ToTransformArray", BlueprintAutocast, AutoCreateRefTerm="Rotation,Scale"))
	static SPYDERWEBUTILITYPLUGIN_API void Conv_ToTransformArray(const TArray<FVector>& Vectors,
		TArray<FTransform>& Transforms,
		const FRotator& Rotation = FRotator::ZeroRotator,
		const FVector& Scale = FVector(1.f, 1.f, 1.f))	;

	UFUNCTION(BlueprintPure, Category="Math|Interpolation", meta=(ScriptMethod = "RInterpTo", Keywords="rotation"))
	static SPYDERWEBUTILITYPLUGIN_API FRotator RInterpToTolerance( const FRotator& Current, const FRotator& Target, float DeltaTime, float InterpSpeed, float Tolerance);
	
	UFUNCTION(BlueprintPure, Category="Math|Transform|Offset", meta=(Keywords="transform, vector", CompactNodeTitle="AddOffsetToTransforms", BlueprintAutocast))
	static SPYDERWEBUTILITYPLUGIN_API FTransform AddOffsetToTransform(const FTransform& Transform,
		const FVector& Offset = FVector(0.f, 0.f, 0.f));
	

	// Converts an array of integers into the sum of the elements
	UFUNCTION(BlueprintPure, Category="Math|Conversion", meta=(ScriptMethod = "Sum", Keywords="int, sum", CompactNodeTitle="SumIntArray", BlueprintAutocast))
	static SPYDERWEBUTILITYPLUGIN_API int32 Conv_SumIntArray(const TArray<int32>& IntArray);

	UFUNCTION(BlueprintPure, Category="Math|Conversion", meta=(CompactNodeTitle="IntPointToString", BlueprintAutocast))
	static SPYDERWEBUTILITYPLUGIN_API FString Conv_IntPointToString(const FIntPoint& IntPoint);

	UFUNCTION(BlueprintPure, meta = (DisplayName = "To Vector4 (LinearColor)", ScriptMethod = "ToRGBVector4", CompactNodeTitle = "->", Keywords = "cast convert", BlueprintAutocast), Category = "Math|Conversions")
	static SPYDERWEBUTILITYPLUGIN_API FVector4 Conv_LinearColorToVector4(FLinearColor InLinearColor);
	
#pragma endregion 
	
#pragma region Vector Functions
	UFUNCTION(BlueprintPure, Category="Math|Interpolation", meta=(ScriptMethod = "InterpTo", Keywords="position"))
	static SPYDERWEBUTILITYPLUGIN_API FVector VInterpToTolerance(const FVector& Current, const FVector& Target, float DeltaTime, float InterpSpeed, float Tolerance, bool& bReachedTarget);

	UFUNCTION(BlueprintPure, Category="Math|Interpolation", meta=(ScriptMethod = "InterpTo", Keywords="position"))
	static SPYDERWEBUTILITYPLUGIN_API FVector4 V_4_InterpToTolerance(const FVector4& Current, const FVector4& Target, float DeltaTime, float InterpSpeed, float Tolerance);

	UFUNCTION(BlueprintPure, Category="Math|Interpolation", meta=(ScriptMethod = "InterpTo", Keywords="position"))
	static SPYDERWEBUTILITYPLUGIN_API FVector4 V_4_Interp(const FVector4& Current, const FVector4& Target, float alpha);

	UFUNCTION(BlueprintPure, Category="Math|Inversion", meta=(ScriptMethod = "Invert", Keywords="vector"))
	static SPYDERWEBUTILITYPLUGIN_API FVector VInvert(const FVector& Vector);

	UFUNCTION(BlueprintPure, Category="Math|Floor", meta=(ScriptMethod = "Floor", Keywords="vector"))
	static SPYDERWEBUTILITYPLUGIN_API FVector VFloor(const FVector& Vector);

	UFUNCTION(BlueprintPure, Category="Math|Modulo", meta=(ScriptMethod = "Modulo", Keywords="vector"))
	static SPYDERWEBUTILITYPLUGIN_API FVector VModulo(const FVector& Vector, const FVector& Modulo);

	UFUNCTION(BlueprintPure, Category="Math|Interlopation", meta=(ScriptMethod = "Interp", Keywords="vector"))
	static SPYDERWEBUTILITYPLUGIN_API FVector VLerp(const FVector& Current, const FVector& Target, const FVector Alpha);

	UFUNCTION(BlueprintPure, Category="Math|Vector", meta=(ScriptMethod = "Clamp", Keywords="vector, vector", CompactNodeTitle="VClamp", AutoCreateRefTerm="Min,Max"))
	static SPYDERWEBUTILITYPLUGIN_API FVector VClamp(const FVector& Value, const FVector& Min, const FVector& Max);
	
	UFUNCTION(BlueprintPure, Category="Math|Vector", meta=(ScriptMethod = "MultiplyRotation", Keywords="vector, rotation", CompactNodeTitle="VMultiplyRotation"))
	static SPYDERWEBUTILITYPLUGIN_API FRotator VMultiplyRotation(const FVector& Vector, const FRotator& Rotation);
	
	UFUNCTION(BlueprintPure, Category="Math|Box")
	static SPYDERWEBUTILITYPLUGIN_API FVector GetClosestValidPointInBox(const FBox& PointBox, const FBox& Box, const UObject* WorldContextObject = nullptr);

	UFUNCTION(BlueprintPure, Category="Math|Random|Circle", meta=(Keywords="unit circle, random position"))
	static SPYDERWEBUTILITYPLUGIN_API FVector2D GetRandomPositionOnUnitCircle();

	
	
#pragma endregion
	
#pragma  region Float Functions
	
	UFUNCTION(BlueprintPure, Category="Math|Interpolation", meta=(ScriptMethod = "InterpTo", Keywords="float"))
	static SPYDERWEBUTILITYPLUGIN_API float FInterpToTolerance(float Current, float Target, float DeltaTime, float InterpSpeed, float Tolerance, bool& bReachedTarget);
	
#pragma endregion

#pragma region Math Macros Wrappers

	UFUNCTION(BlueprintPure, Category="Math|Float Macros")
	static float GetMinFloat()
	{
		return MIN_flt;
	}
	
	UFUNCTION(BlueprintPure, Category="Math|Float Macros")
	static float GetMaxFloat()
	{
		return MAX_flt;
	}
	
	UFUNCTION(BlueprintPure, Category="Math|Int Macros")
	static int32 GetMinInt()
	{
		return MIN_int32;
	}

	UFUNCTION(BlueprintPure, Category="Math|Int Macros")
	static int32 GetMaxInt()
	{
		return MAX_int32;
	}

#pragma endregion 
	
#pragma region Int Functions

	UFUNCTION(BlueprintPure, Category="Math|Wrapping", meta=(ScriptMethod = "Wrap", Keywords="int, wrap", CompactNodeTitle="WrapInt"))
	static SPYDERWEBUTILITYPLUGIN_API int32 WrapIndexForArray(int32 Index, int32 ArrayLength);
#pragma endregion 
	
#pragma region Random Functions

	static bool IsValidPoint(const FVector& CandidatePoint, const TArray<FVector>& ExistingPoints, float MinDistance)
	{
		for (const FVector& Point : ExistingPoints)
		{
			if (FVector::DistSquared(CandidatePoint, Point) < FMath::Square(MinDistance))
			{
				return false; // Candidate point is too close to an existing point
			}
		}
		return true; // Candidate point is valid
	}

	
	
	/**
		 * Poisson Disk Sampling using Bridson's algorithm (3D sphere region).
		 *
		 * - Efficient neighbor checks via a 3D grid (cell size = r / sqrt(3)), so at most one point per cell.
		 * - If bFlatten is true, points are constrained to Z = Center.Z (useful for 2D placement with spherical/circular bounds).
		 * - Stops when the active list is exhausted or NumPoints is reached.
		 *
		 * @param SampleInput Struct containing all input parameters for the sampling.
		 * @param OutPoints   Output array of generated sample points.
		 */
	UFUNCTION(BlueprintCallable, Category="Math|Sampling")
	static SPYDERWEBUTILITYPLUGIN_API void PoissonDiskSampling(
	 FPoissonDiskInput SampleInput, TArray<FVector>& OutPoints
	);

	UFUNCTION(BlueprintCallable, Category="Math|Sampling", meta=(Keywords="vector, random offset"))
	static SPYDERWEBUTILITYPLUGIN_API void PoissonDiskSamplingCone(
		TArray<FVector>& OutPoints,
		const FVector& ConeApex,
		const FVector& ConeDirection,
		float ConeAngleDegrees,
		float ConeHeight,
		float LayerHeight,
		FPoissonDiskInput SampleInput
	);

	UFUNCTION(BlueprintCallable, Category="Math|Random|Vector")
	static SPYDERWEBUTILITYPLUGIN_API TArray<FVector> AddRandomVectorOffsetToArray(
		TArray<FVector> Vectors,
		const FVector& Offset = FVector(0.f, 0.f, 0.f),
		int32 Seed = 0
	);
	
#pragma endregion 
	
#pragma region Shape Functions

	/**
	 * Returns a random point inside a sphere defined by the center and radius.
	 * @param Angle
	 * @return A random point inside the sphere.
	 */
	UFUNCTION(BlueprintPure, Category="Math|Circle")
	static SPYDERWEBUTILITYPLUGIN_API FVector2D GetCartesianPointOnUnitCircle(const float& Angle);

	UFUNCTION(BlueprintPure, Category="Math|Sphere", meta=(Keywords="sphere"))
	static SPYDERWEBUTILITYPLUGIN_API FVector GetCartesianPointOnUnitSphere(const float& AngleX, const float& AngleY);

	UFUNCTION(BlueprintPure, Category = "Math|Geometry", meta=(DisplayName = "Get Extents (Box)"))
	static SPYDERWEBUTILITYPLUGIN_API FVector GetBoxExtents(const FBox& InBox);

#pragma endregion 

#pragma region Proportion Functions

	// Finds the Proportion of an integer compared to the sum of an array of integers
	UFUNCTION(BlueprintPure, Category="Math|Proportion", meta=(ScriptMethod = "GetProportion", Keywords="proportion, int", CompactNodeTitle="GetProportion", AutoCreateRefTerm="IntArray"))
	static SPYDERWEBUTILITYPLUGIN_API float GetIntProportion(int32 Value, const TArray<int32>& IntArray);
	
#pragma endregion

#pragma region Bitflag Functions

	// Sets a bitflag on an integer
	UFUNCTION(BlueprintPure, Category="Math|Bitflag", meta=(ScriptMethod = "SetFlag", Keywords="bitflag, set", CompactNodeTitle="SetFlag"))
	static SPYDERWEBUTILITYPLUGIN_API int32 SetBitflag(int32 Flags, int32 FlagToSet);

	// Clears a bitflag on an integer
	UFUNCTION(BlueprintPure, Category="Math|Bitflag", meta=(ScriptMethod = "ClearFlag", Keywords="bitflag, clear", CompactNodeTitle="ClearFlag"))
	static SPYDERWEBUTILITYPLUGIN_API int32 ClearBitflag(int32 Flags, int32 FlagToClear);

	// Toggles a bitflag on an integer
	UFUNCTION(BlueprintPure, Category="Math|Bitflag", meta=(ScriptMethod = "ToggleFlag", Keywords="bitflag, toggle", CompactNodeTitle="ToggleFlag"))
	static SPYDERWEBUTILITYPLUGIN_API int32 ToggleBitflag(int32 Flags, int32 FlagToToggle);

	// Checks if a specific bitflag is set on an integer
	UFUNCTION(BlueprintPure, Category="Math|Bitflag", meta=(ScriptMethod = "HasFlag", Keywords="bitflag, has", CompactNodeTitle="HasFlag"))
	static SPYDERWEBUTILITYPLUGIN_API bool HasBitflag(int32 Flags, int32 FlagToCheck);

	// Checks if any of the specified bitflags are set on an integer
	UFUNCTION(BlueprintPure, Category="Math|Bitflag", meta=(ScriptMethod = "HasAnyFlag", Keywords="bitflag, has any", CompactNodeTitle="HasAnyFlag"))
	static SPYDERWEBUTILITYPLUGIN_API bool HasAnyBitflag(int32 Flags, int32 FlagsToCheck);

	// Checks if all of the specified bitflags are set on an integer
	UFUNCTION(BlueprintPure, Category="Math|Bitflag", meta=(ScriptMethod = "HasAllFlags", Keywords="bitflag, has all", CompactNodeTitle="HasAllFlags"))
	static SPYDERWEBUTILITYPLUGIN_API bool HasAllBitflags(int32 Flags, int32 FlagsToCheck);

#pragma endregion

#pragma region GUID Functions

	// Generates a GUID from an FIntPoint
	UFUNCTION(BlueprintPure, Category="Math|GUID", meta=(ScriptMethod = "FromIntPoint", Keywords="guid, intpoint", CompactNodeTitle="GuidFromIntPoint"))
	static SPYDERWEBUTILITYPLUGIN_API FGuid GenerateGuidFromIntPoint(const FIntPoint& Point);

	// Generates a GUID from an FGameplayTag
	UFUNCTION(BlueprintPure, Category="Math|GUID", meta=(ScriptMethod = "FromGameplayTag", Keywords="guid, gameplay tag", CompactNodeTitle="GuidFromGameplayTag"))
	static SPYDERWEBUTILITYPLUGIN_API FGuid GenerateGuidFromGameplayTag(const struct FGameplayTag& Tag);
	
	// Compose a new GUID from int32 parts
	UFUNCTION(BlueprintPure, Category="Math|GUID", meta=(ScriptMethod = "ComposeGuid", Keywords="guid, compose", CompactNodeTitle="ComposeGuid"))
	static SPYDERWEBUTILITYPLUGIN_API FGuid ComposeGuid(const int32& A, const int32& B, const int32& C, const int32& D);
	
	// Hash FGameplayTag into a int32
	UFUNCTION(BlueprintPure, Category="Math|GUID", meta=(ScriptMethod = "HashGameplayTag", Keywords="guid, gameplay tag", CompactNodeTitle="HashGameplayTag"))
	static SPYDERWEBUTILITYPLUGIN_API int32 HashGameplayTag(const FGameplayTag& Tag);

	// Hash FIntPoint into a int32
	UFUNCTION(BlueprintPure, Category="Math|GUID", meta=(ScriptMethod = "HashIntPoint", Keywords="guid, intpoint", CompactNodeTitle="HashIntPoint"))
	static SPYDERWEBUTILITYPLUGIN_API int32 HashIntPoint(const FIntPoint& Point);
	
#pragma endregion
};

inline FVector4 USpyderwebMathUtilityLibrary::Conv_LinearColorToVector4(FLinearColor InLinearColor)
{
	return FVector4(InLinearColor.R, InLinearColor.G, InLinearColor.B, InLinearColor.A);
}

inline FVector USpyderwebMathUtilityLibrary::VInterpToTolerance(const FVector& Current,
                                                                const FVector& Target, float DeltaTime, float InterpSpeed, float Tolerance, bool& bReachedTarget)
{
	bReachedTarget = false;
	// If no interp speed, jump to target value
	if( InterpSpeed <= 0.f )
	{
		bReachedTarget = true;
		return Target;
	}

	// Distance to reach
	const FVector Dist = Target - Current;

	// If distance is too small, just set the desired location
	if( Dist.SizeSquared() < Tolerance )
	{
		bReachedTarget = true;
		return Target;
	}

	// Delta Move, Clamp so we do not over shoot.
	const FVector	DeltaMove = Dist * FMath::Clamp<float>(DeltaTime * InterpSpeed, 0.f, 1.f);
	
	return Current + DeltaMove;
}

inline FVector4 USpyderwebMathUtilityLibrary::V_4_InterpToTolerance(const FVector4& Current, const FVector4& Target, float DeltaTime, const float InterpSpeed,
                                                                   float Tolerance)
{
	// If no interp speed, jump to target value
	if( InterpSpeed <= 0.f )
	{
		return Target;
	}

	// Distance to reach
	const FVector4 Dist = Target - Current;

	// If distance is too small, just set the desired location
	if( Dist.SizeSquared() < Tolerance )
	{
		return Target;
	}

	// Delta Move, Clamp so we do not over shoot.
	const FVector4 DeltaMove = Dist * FMath::Clamp<float>(DeltaTime * InterpSpeed, 0.f, 1.f);

	return Current + DeltaMove;
}

inline FVector4 USpyderwebMathUtilityLibrary::V_4_Interp(const FVector4& Current, const FVector4& Target, float alpha)
{
	return FMath::Lerp(Current, Target, alpha);
}

inline FVector USpyderwebMathUtilityLibrary::VInvert(const FVector& Vector)
{
	UE_LOG(LogTemp, Warning, TEXT("VInvert: [%s]"), *Vector.ToString());
	return FVector(1-Vector.X, 1-Vector.Y, 1-Vector.Z);
}

inline FVector USpyderwebMathUtilityLibrary::VFloor(const FVector& Vector)
{
	return FVector(FMath::FloorToInt(Vector.X), FMath::FloorToInt(Vector.Y), FMath::FloorToInt(Vector.Z));
}

inline FVector USpyderwebMathUtilityLibrary::VModulo(const FVector& Vector, const FVector& Modulo)
{
	return FVector(FMath::Fmod(Vector.X, Modulo.X), FMath::Fmod(Vector.Y, Modulo.Y), FMath::Fmod(Vector.Z, Modulo.Z));
}

inline FVector USpyderwebMathUtilityLibrary::VLerp(const FVector& Current, const FVector& Target, const FVector Alpha)
{
	return FVector(FMath::Lerp(Current.X, Target.X, Alpha.X), FMath::Lerp(Current.Y, Target.Y, Alpha.Y), FMath::Lerp(Current.Z, Target.Z, Alpha.Z));
}

inline FRotator USpyderwebMathUtilityLibrary::VMultiplyRotation(const FVector& Vector, const FRotator& Rotation)
{
	return FRotator(
		Vector.X * Rotation.Pitch,
		Vector.Y * Rotation.Yaw,
		Vector.Z * Rotation.Roll
	);
}

