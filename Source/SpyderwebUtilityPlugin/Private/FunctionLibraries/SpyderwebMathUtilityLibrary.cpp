
#include "FunctionLibraries/SpyderwebMathUtilityLibrary.h"

#include "GameplayTagContainer.h"

void USpyderwebMathUtilityLibrary::Conv_ToTransformArray(const TArray<FVector>& Vectors, 
                                                         TArray<FTransform>& Transforms,
                                                         const FRotator& Rotation,
                                                         const FVector& Scale)
{
	Transforms.Reset();
	Transforms.Reserve(Vectors.Num());
	for(const FVector& Vector : Vectors)
	{
		FTransform Transform = FTransform(Rotation, Vector, Scale);
		Transforms.Add(Transform);
	}
}

FTransform USpyderwebMathUtilityLibrary::AddOffsetToTransform(const FTransform& Transform, const FVector& Offset)
{
	return FTransform(Transform.GetRotation(), Transform.GetTranslation() + Offset, Transform.GetScale3D());
}

int32 USpyderwebMathUtilityLibrary::Conv_SumIntArray(const TArray<int32>& IntArray)
{
	int32 Sum = 0;
	for(const int32 Value : IntArray)
	{
		Sum += Value;
	}
	return Sum;
}

FString USpyderwebMathUtilityLibrary::Conv_IntPointToString(const FIntPoint& IntPoint)
{
	return IntPoint.ToString();
}

FVector USpyderwebMathUtilityLibrary::VClamp(const FVector& Value, const FVector& Min, const FVector& Max)
{
	return FVector(
		FMath::Clamp(Value.X, Min.X, Max.X),
		FMath::Clamp(Value.Y, Min.Y, Max.Y),
		FMath::Clamp(Value.Z, Min.Z, Max.Z)
	);
}

FVector USpyderwebMathUtilityLibrary::GetClosestValidPointInBox(const FBox& PointBox, const FBox& Box, const UObject* WorldContextObject)
{
	if (PointBox.GetExtent().IsZero() || Box.GetExtent().IsZero())
	{
		return FVector::ZeroVector; // Return zero vector if box or point extent is zero
	}
#if WITH_EDITOR
	DrawDebugBox(WorldContextObject->GetWorld(), Box.GetCenter(), Box.GetExtent(), FColor::Green, false);
	DrawDebugBox(WorldContextObject->GetWorld(), PointBox.GetCenter(), PointBox.GetExtent(), FColor::Yellow, false);
#endif

	
	FVector ClosestPoint = Box.GetClosestPointTo(PointBox.GetCenter());
	// Translate the closest point to ensure it is within the bounds of the box when the point box's extent is applied
	ClosestPoint.X = FMath::Clamp(ClosestPoint.X,
		Box.GetCenter().X - Box.GetExtent().X + PointBox.GetExtent().X,
	Box.GetCenter().X + Box.GetExtent().X - PointBox.GetExtent().X);

	ClosestPoint.Y = FMath::Clamp(ClosestPoint.Y,
		Box.GetCenter().Y - Box.GetExtent().Y + PointBox.GetExtent().Y,
	Box.GetCenter().Y + Box.GetExtent().Y - PointBox.GetExtent().Y);

	ClosestPoint.Z = FMath::Clamp(ClosestPoint.Z,
		Box.GetCenter().Z - Box.GetExtent().Z + PointBox.GetExtent().Z,
	Box.GetCenter().Z + Box.GetExtent().Z - PointBox.GetExtent().Z);

	
#if WITH_EDITOR
	DrawDebugBox(WorldContextObject->GetWorld(), ClosestPoint, PointBox.GetExtent(),
		 Box.IsInsideOrOn(ClosestPoint)? FColor::Blue :	FColor::Red,
		false);
	UE_LOG(LogTemp, Warning, TEXT("Closest Valid Point: [%s]"), *ClosestPoint.ToString());
#endif
	
	return ClosestPoint; // Return the closest point adjusted by the point box's extent
}

FVector2D USpyderwebMathUtilityLibrary::GetRandomPositionOnUnitCircle()
{
	return FVector2D(FMath::Cos(FMath::RandRange(0.f, 2 * PI)), FMath::Sin(FMath::RandRange(0.f, 2 * PI)));
}

float USpyderwebMathUtilityLibrary::FInterpToTolerance(float Current, float Target, float DeltaTime, float InterpSpeed, float Tolerance,
	bool& bReachedTarget)
{
	bReachedTarget = false;
	// If no interp speed, jump to target value
	if( InterpSpeed <= 0.f )
	{
		bReachedTarget = true;
		return Target;
	}

	// Distance to reach
	const float Dist = Target - Current;

	// If distance is too small, just set the desired value
	if( FMath::Abs(Dist) < Tolerance )
	{
		bReachedTarget = true;
		return Target;
	}

	// Delta Move, Clamp so we do not over shoot.
	const float DeltaMove = Dist * FMath::Clamp<float>(DeltaTime * InterpSpeed, 0.f, 1.f);

	return Current + DeltaMove;
}

int32 USpyderwebMathUtilityLibrary::WrapIndexForArray(int32 Index, int32 ArrayLength)
{
	// If the Index is negative, wrap it around
	if (Index < 0)
	{
		return (Index % ArrayLength + ArrayLength) % ArrayLength;
	}
	// If the Index exceeds the array length, wrap it around
	if (Index >= ArrayLength)
	{
		return Index % ArrayLength;
	}
	return Index; // Index is within bounds
}


static FORCEINLINE bool IsFinitePositive(float V)
{
    return FMath::IsFinite(V) && V > 0.f;
}


/*
 * Bridson's Poisson Disk Sampling (3D) with grid acceleration.
 *
 * High-level flow:
 * 1) Choose a random initial point inside the (sphere/circle) region and put it in OutPoints and the ActiveList.
 * 2) While ActiveList not empty and we haven't hit NumPoints:
 *      - Pick a random "spawn" point from ActiveList.
 *      - Try up to MaxSamples random candidates in an annulus/spherical shell [r, 2r] from that spawn point.
 *      - For each candidate:
 *          * Reject if outside the region (sphere or circle if flattened).
 *          * Compute candidate's grid cell; check only neighboring cells for conflicts (<= r).
 *          * If no conflict, accept: store in OutPoints, add to ActiveList, mark its grid cell with its index.
 *      - If none accepted, remove the spawn point from ActiveList.
 *
 * Complexity:
 * - Expected O(N) due to grid acceleration (constant-time neighbor checks).
 */
void USpyderwebMathUtilityLibrary::PoissonDiskSampling(FPoissonDiskInput SampleInput, TArray<FVector>& OutPoints)
{    OutPoints.Empty();

    if (SampleInput.Radius <= 0.f || SampleInput.MinDistance <= 0.f || SampleInput.NumPoints <= 0 || SampleInput.MaxSamples <= 0)
    {
        return;
    }

    // --- Random Stream (deterministic if Seed > 0) ---
    FRandomStream RandStream;
    if (SampleInput.Seed == 0)
    {
        RandStream.GenerateNewSeed();
    }
    else
    {
        RandStream.Initialize(SampleInput.Seed);
    }

    // Grid setup (same as before)
    const float CellSize = SampleInput.MinDistance / FMath::Sqrt(3.f);
    const int32 GridExtent = FMath::CeilToInt(SampleInput.Radius / CellSize);
    const int32 GridSize   = (GridExtent * 2) + 1;

    if (GridSize > 512) return; // prevent runaway allocations

    TArray<int32> Grid;
    Grid.Init(-1, GridSize * GridSize * GridSize);

    auto WorldToCell = [&](const FVector& P, int32& cx, int32& cy, int32& cz) -> bool
    {
        const FVector Rel = (P - SampleInput.Center) / CellSize;
        cx = FMath::FloorToInt(Rel.X) + GridExtent;
        cy = FMath::FloorToInt(Rel.Y) + GridExtent;
        cz = FMath::FloorToInt(Rel.Z) + GridExtent;
        return (cx >= 0 && cx < GridSize && cy >= 0 && cy < GridSize && cz >= 0 && cz < GridSize);
    };

    auto CellToIndex = [&](int32 cx, int32 cy, int32 cz) -> int32
    {
        return (cz * GridSize * GridSize) + (cy * GridSize) + cx;
    };

    auto InsideRegion = [&](const FVector& P) -> bool
    {
        return (P - SampleInput.Center).SizeSquared() <= SampleInput.Radius * SampleInput.Radius;
    };

    auto RandomUnitDirection = [&]() -> FVector
    {
        FVector V;
        float LenSq = 0.f;
        do
        {
            V.X = RandStream.FRandRange(-1.f, 1.f);
            V.Y = RandStream.FRandRange(-1.f, 1.f);
            V.Z = RandStream.FRandRange(-1.f, 1.f);
            LenSq = V.SizeSquared();
        } while (LenSq < KINDA_SMALL_NUMBER || LenSq > 1.f);
        V /= FMath::Sqrt(LenSq);
        return V;
    };

    // --- Initial point ---
    FVector FirstPoint;
    do
    {
        if (SampleInput.bFlatten)
        {
            float x = RandStream.FRandRange(-SampleInput.Radius, SampleInput.Radius);
            float y = RandStream.FRandRange(-SampleInput.Radius, SampleInput.Radius);
            FirstPoint = FVector(SampleInput.Center.X + x, SampleInput.Center.Y + y, SampleInput.Center.Z);
        }
        else
        {
            FirstPoint = FVector(
                RandStream.FRandRange(-SampleInput.Radius, SampleInput.Radius),
                RandStream.FRandRange(-SampleInput.Radius, SampleInput.Radius),
                RandStream.FRandRange(-SampleInput.Radius, SampleInput.Radius)
            ) + SampleInput.Center;
        }
    } while (!InsideRegion(FirstPoint));

    OutPoints.Add(FirstPoint);
    TArray<FVector> ActiveList;
    ActiveList.Add(FirstPoint);

    int32 cx, cy, cz;
    if (WorldToCell(FirstPoint, cx, cy, cz))
    {
        Grid[CellToIndex(cx, cy, cz)] = 0;
    }

    const int32 NeighborRange = 2;
    const float MinDistSq = SampleInput.MinDistance * SampleInput.MinDistance;

    while (ActiveList.Num() > 0 && OutPoints.Num() < SampleInput.NumPoints)
    {
        int32 SpawnIdx = RandStream.RandRange(0, ActiveList.Num() - 1);
        FVector SpawnCenter = ActiveList[SpawnIdx];
        bool bAccepted = false;

        for (int32 attempt = 0; attempt < SampleInput.MaxSamples; attempt++)
        {
            FVector Dir = RandomUnitDirection();
            float Distance = RandStream.FRandRange(SampleInput.MinDistance, 2.f * SampleInput.MinDistance);
            FVector Candidate = SpawnCenter + Dir * Distance;
            if (SampleInput.bFlatten) Candidate.Z = SampleInput.Center.Z;

            if (!InsideRegion(Candidate)) continue;

            int32 ccx, ccy, ccz;
            if (!WorldToCell(Candidate, ccx, ccy, ccz)) continue;

            bool bValid = true;
            for (int32 dz = -NeighborRange; dz <= NeighborRange && bValid; dz++)
            {
                for (int32 dy = -NeighborRange; dy <= NeighborRange && bValid; dy++)
                {
                    for (int32 dx = -NeighborRange; dx <= NeighborRange && bValid; dx++)
                    {
                        int32 nx = ccx + dx, ny = ccy + dy, nz = ccz + dz;
                        if (nx < 0 || nx >= GridSize || ny < 0 || ny >= GridSize || nz < 0 || nz >= GridSize) continue;

                        int32 NeighborIdx = Grid[CellToIndex(nx, ny, nz)];
                        if (NeighborIdx >= 0)
                        {
                            if (FVector::DistSquared(OutPoints[NeighborIdx], Candidate) < MinDistSq)
                            {
                                bValid = false;
                            }
                        }
                    }
                }
            }

            if (bValid)
            {
                int32 NewIdx = OutPoints.Add(Candidate);
                ActiveList.Add(Candidate);
                Grid[CellToIndex(ccx, ccy, ccz)] = NewIdx;
                bAccepted = true;
                break;
            }
        }

        if (!bAccepted)
        {
            ActiveList.RemoveAtSwap(SpawnIdx);
        }
    }

#if WITH_EDITOR || UE_BUILD_DEBUG || UE_BUILD_DEVELOPMENT
	// --- Debug Draw ---
	if (SampleInput.bDebugDraw && GWorld)
	{
		for (const FVector& P : OutPoints)
		{
			// Draw the point itself
			DrawDebugPoint(GWorld, SampleInput.Center + P, 10.f, FColor::Green, false, SampleInput.DebugLifetime);

			// Line back to the center
			DrawDebugLine(GWorld, SampleInput.Center, P, FColor::Cyan, false, SampleInput.DebugLifetime, 0, 0.5f);

			// Sphere around the point representing the exclusion radius
			DrawDebugSphere(GWorld, SampleInput.Center + P, SampleInput.MinDistance, 8, FColor::Yellow, false, SampleInput.DebugLifetime);
		}

		// Also draw the overall sampling boundary
		DrawDebugSphere(GWorld, SampleInput.Center, SampleInput.Radius, 16, FColor::Red, false, SampleInput.DebugLifetime);
	}
#endif

}

void USpyderwebMathUtilityLibrary::PoissonDiskSamplingCone(TArray<FVector>& OutPoints, const FVector& ConeApex, const FVector& ConeDirection,
                                                           float ConeAngleDegrees, float ConeHeight, 
                                                           float LayerHeight, FPoissonDiskInput SampleInput)
{
	// Separate cone into Layers and perform 2D Poisson Disk Sampling on each layer
	OutPoints.Empty();
	if (ConeHeight <= 0.f || SampleInput.MinDistance <= 0.f || SampleInput.NumPoints <= 0 || SampleInput.MaxSamples <= 0 || LayerHeight <= 0.f)
	{
		return;
	}
	const int32 NumLayers = FMath::CeilToInt(ConeHeight / LayerHeight);
	for (int32 LayerIdx = 0; LayerIdx < NumLayers; LayerIdx++)
	{
		const float CurrentHeight = FMath::Min((LayerIdx + 1) * LayerHeight, ConeHeight);
		const float CurrentRadius = FMath::Tan(FMath::DegreesToRadians(ConeAngleDegrees)) * CurrentHeight;
		const FVector LayerCenter = ConeApex + ConeDirection.GetSafeNormal() * CurrentHeight;

		TArray<FVector> LayerPoints;
		FPoissonDiskInput SampleInputCopy = SampleInput;
		SampleInputCopy.Center = LayerCenter;
		SampleInputCopy.Radius = CurrentRadius;
		
		PoissonDiskSampling(SampleInputCopy,LayerPoints);

		OutPoints.Append(LayerPoints);
	}
}

TArray<FVector> USpyderwebMathUtilityLibrary::AddRandomVectorOffsetToArray(TArray<FVector> Vectors, const FVector& Offset, int32 Seed)
{
	FRandomStream RandStream;
	if (Seed == 0)
	{
		RandStream.GenerateNewSeed();
	}
	else
	{
		RandStream.Initialize(Seed);
	}
	for(FVector& Vector : Vectors)
	{
		Vector += Offset * FVector(
			RandStream.FRandRange(-1.f, 1.f),
			RandStream.FRandRange(-1.f, 1.f),
			RandStream.FRandRange(-1.f, 1.f)
		);
	}

	return Vectors;
}

FVector USpyderwebMathUtilityLibrary::GetBoxExtents(const FBox& InBox)
{
	return InBox.GetExtent();
}

FVector2D USpyderwebMathUtilityLibrary::GetCartesianPointOnUnitCircle(const float& Angle)
{
	return FVector2D(
		FMath::Cos(Angle),
		FMath::Sin(Angle)
	);
}

FVector USpyderwebMathUtilityLibrary::GetCartesianPointOnUnitSphere(const float& AngleX, const float& AngleY)
{
	return FVector(
		FMath::Cos(AngleX) * FMath::Sin(AngleY),
		FMath::Sin(AngleX) * FMath::Sin(AngleY),
		FMath::Cos(AngleY)
	);
}

float USpyderwebMathUtilityLibrary::GetIntProportion(int32 Value, const TArray<int32>& IntArray)
{
	const int32 Sum = Conv_SumIntArray(IntArray);
	return static_cast<float>(Value) / FMath::Max(static_cast<float>(Sum), 1.f);
}

int32 USpyderwebMathUtilityLibrary::SetBitflag(int32 Flags, int32 FlagToSet)
{
	return Flags | FlagToSet;
}

int32 USpyderwebMathUtilityLibrary::ClearBitflag(int32 Flags, int32 FlagToClear)
{
	return Flags & (~FlagToClear);
}

int32 USpyderwebMathUtilityLibrary::ToggleBitflag(int32 Flags, int32 FlagToToggle)
{
	return Flags ^ FlagToToggle;
}

bool USpyderwebMathUtilityLibrary::HasBitflag(int32 Flags, int32 FlagToCheck)
{
	UE_LOG(LogTemp, Warning, TEXT("Checking Flags: [%d] for Flag: [%d] Result: [%s]"), Flags, FlagToCheck, (Flags & FlagToCheck) != 0 ? TEXT("True") : TEXT("False"));
	return (Flags & FlagToCheck) != 0;
}

bool USpyderwebMathUtilityLibrary::HasAnyBitflag(int32 Flags, int32 FlagsToCheck)
{
	return (Flags & FlagsToCheck) != 0;
}

bool USpyderwebMathUtilityLibrary::HasAllBitflags(int32 Flags, int32 FlagsToCheck)
{
	return (Flags & FlagsToCheck) == FlagsToCheck;
}

FGuid USpyderwebMathUtilityLibrary::GenerateGuidFromIntPoint(const FIntPoint& Point)
{
	return FGuid(
		GetTypeHash(Point.X),
		GetTypeHash(Point.Y),
		GetTypeHash(Point.X) ^ GetTypeHash(Point.Y),
		(GetTypeHash(Point.X) + GetTypeHash(Point.Y)) % INT32_MAX
	);
}

FGuid USpyderwebMathUtilityLibrary::GenerateGuidFromGameplayTag(const FGameplayTag& Tag)
{
	return FGuid(
		GetTypeHash(Tag),
		0u,
		0u,
		0u
	);
}

FGuid USpyderwebMathUtilityLibrary::ComposeGuid(const int32& A,const  int32& B,const  int32& C,const  int32& D)
{
	return FGuid(
		static_cast<uint32>(A),
		static_cast<uint32>(B),
		static_cast<uint32>(C),
		static_cast<uint32>(D)
	);
}

int32 USpyderwebMathUtilityLibrary::HashGameplayTag(const FGameplayTag& Tag)
{
	return GetTypeHash(Tag);
}

int32 USpyderwebMathUtilityLibrary::HashIntPoint(const FIntPoint& Point)
{
	return GetTypeHash(Point);
}

FRotator USpyderwebMathUtilityLibrary::RInterpToTolerance( const FRotator& Current, const FRotator& Target, float DeltaTime, float InterpSpeed, float Tolerance)
{
	// if DeltaTime is 0, do not perform any interpolation (Location was already calculated for that frame)
	if( DeltaTime == 0.f || Current == Target )
	{
		return Current;
	}

	// If no interp speed, jump to target value
	if( InterpSpeed <= 0.f )
	{
		return Target;
	}

	const float DeltaInterpSpeed = InterpSpeed * DeltaTime;

	const FRotator Delta = (Target - Current).GetNormalized();
	
	// If steps are too small, just return Target and assume we have reached our destination.
	if (Delta.IsNearlyZero(Tolerance))
	{
		return Target;
	}

	// Delta Move, Clamp so we do not over shoot.
	const FRotator DeltaMove = Delta * FMath::Clamp<float>(DeltaInterpSpeed, 0.f, 1.f);
	return (Current + DeltaMove).GetNormalized();
}