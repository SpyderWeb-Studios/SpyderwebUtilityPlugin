#pragma once

#include "CoreMinimal.h"
#include "SpyderwebUtilityPlugin.h"
#include "AssetRegistry/AssetRegistryModule.h"

template <typename T>
struct FRegisteredAssetData
{
	FRegisteredAssetData()
	{
		static_assert(TIsDerivedFrom<T, UObject>::Value, "T must be a UObject-derived class");
	}

	void Initialise(const FARFilter& Filter);

	void GetSoftObjectPtrs(TArray<TSoftObjectPtr<T>>& OutArray) const;

	void GetSoftUObjectPtrs(TArray<TSoftObjectPtr<UObject>>& OutArray) const;

	void FilterAssetsByPredicate(const TFunctionRef<bool(const FAssetData&)>& Predicate, TArray<TSoftObjectPtr<T>>& OutArray) const
	{
		OutArray.Empty();
		for (const FAssetData& Asset : RegisteredAssetData)
		{
			if (Predicate(Asset))
			{
				OutArray.Add(TSoftObjectPtr<T>(Asset.GetSoftObjectPath()));
			}
		}
	}

	bool Contains(const TSoftObjectPtr<T>& Element) const;
	int32 Num();
	
	void GetLoadedObjects(TArray<T*> Array) const;
	void GetLoadedUObjects(TArray<UObject*> Array) const
	{
		Array.Empty();
		Array.Reserve(RegisteredAssetData.Num());
		for (const FAssetData& Asset : RegisteredAssetData)
		{
			if (Asset.IsValid())
			{
				UObject* LoadedObject = Asset.GetAsset();
				if (LoadedObject)
				{
					Array.Add(LoadedObject);
				}
			}
		}
		Array.Shrink();
	}

protected:

	TArray<FAssetData> RegisteredAssetData;

};

template <typename T>
void FRegisteredAssetData<T>::Initialise(const FARFilter& Filter)
{
	// UE_LOG(LogSpyderwebUtility, Log, TEXT("URuneRegistrationSubsystem Initialized"));
	const FAssetRegistryModule& AssetRegistry = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
	
	TArray<FAssetData> AssetData;
	AssetRegistry.Get().GetAssets(Filter, AssetData);
	
	for (const FAssetData& Asset : AssetData)
	{
		// UE_LOG(LogSpyderwebUtility, Log, TEXT("Found Asset: %s"), *Asset.GetFullName());
		if (Asset.IsValid())
		{
			// UE_LOG(LogSpyderwebUtility, Log, TEXT("Registered Asset: %s"), *Asset.GetFullName());
			RegisteredAssetData.Add(Asset);
		}
	}
}

template <typename T>
void FRegisteredAssetData<T>::GetSoftObjectPtrs(TArray<TSoftObjectPtr<T>>& OutArray) const
{	
	OutArray.Empty();
	OutArray.Reserve(RegisteredAssetData.Num());
	for (const FAssetData& Asset : RegisteredAssetData)
	{
		if (Asset.IsValid())
		{
			OutArray.Add(TSoftObjectPtr<T>(Asset.GetSoftObjectPath()));
		}
	}
	OutArray.Shrink();
}

template<typename T>
void FRegisteredAssetData<T>::GetSoftUObjectPtrs(TArray<TSoftObjectPtr<UObject>>& OutArray) const
{
	OutArray.Empty();
	OutArray.Reserve(RegisteredAssetData.Num());
	for (const FAssetData& Asset : RegisteredAssetData)
	{
		if (Asset.IsValid())
		{
			OutArray.Add(TSoftObjectPtr(Asset.GetSoftObjectPath()));
		}
	}
	OutArray.Shrink();
}

template <typename T>
bool FRegisteredAssetData<T>::Contains(const TSoftObjectPtr<T>& Element) const
{
	return RegisteredAssetData.ContainsByPredicate([&Element](const FAssetData& Asset)
	{
		return Asset.GetSoftObjectPath() == Element.ToSoftObjectPath();
	});
}

template <typename T>
int32 FRegisteredAssetData<T>::Num()
{
	return RegisteredAssetData.Num();
}

template <typename T>
void FRegisteredAssetData<T>::GetLoadedObjects(TArray<T*> Array) const
{
	Array.Empty();
	Array.Reserve(RegisteredAssetData.Num());
	for (const FAssetData& Asset : RegisteredAssetData)
	{
		if (Asset.IsValid())
		{
			UObject* LoadedObject = Asset.GetAsset();
			if (LoadedObject)
			{
				T* CastedObject = Cast<T>(LoadedObject);
				if (CastedObject)
				{
					Array.Add(CastedObject);
				}
			}
		}
	}
	Array.Shrink();
}