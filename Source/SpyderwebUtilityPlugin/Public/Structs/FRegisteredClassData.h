#pragma once
#include "CoreMinimal.h"
#include "AssetRegistry/AssetRegistryModule.h"

template <typename T>
struct FRegisteredClassData
{

	FRegisteredClassData()
	{
		static_assert(TIsDerivedFrom<T, UObject>::Value, "T must be a UObject-derived class");
	}

	void Initialise(FARFilter Filter);

	TArray<TSoftClassPtr<T>> Subclasses;
	
};



template <typename T>
void FRegisteredClassData<T>::Initialise(FARFilter Filter)
{
	/********* Native C++ Classes *********/
	for(TObjectIterator< UClass > ClassIt; ClassIt; ++ClassIt)
	{
		UClass* Class = *ClassIt;

		// Only interested in native C++ classes
		if(!Class->IsNative())
		{
			continue;
		}

		// Ignore deprecated and abstract classes
		if(Class->HasAnyClassFlags(CLASS_Deprecated | CLASS_NewerVersionExists | CLASS_Abstract))
		{
			continue;
		}



		// Check this class is a subclass of Base
		if(!Class->IsChildOf(T::StaticClass()))
		{
			continue;
		}

		// Add this class
		Subclasses.Add(Class);
	}
	
	/********* Blueprint Classes *********/
	/*
	For blueprint classes, things are complicated by the fact that the UClass may not have been loaded into memory yet.
	The approach taken here is a bit more complicated than it has to be, but allows us to gather the list of subclasses
	without force loading anything.
	*/

	static const FName GeneratedClassTag = TEXT("GeneratedClass");
	static const FName ClassFlagsTag = TEXT("ClassFlags");

	check(T::StaticClass());

	// Load the asset registry module
	FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked< FAssetRegistryModule >(FName("AssetRegistry"));
	IAssetRegistry& AssetRegistry = AssetRegistryModule.Get();
	// The asset registry is populated asynchronously at startup, so there's no guarantee it has finished.
	// This simple approach just runs a synchronous scan on the entire content directory.
	// Better solutions would be to specify only the path to where the relevant blueprints are,
	// or to register a callback with the asset registry to be notified of when it's finished populating.
	TArray< FString > ContentPaths;
	ContentPaths.Add(TEXT("/Game"));
	AssetRegistry.ScanPathsSynchronous(ContentPaths);

	FTopLevelAssetPath BaseClassName = T::StaticClass()->GetClassPathName();

	// Use the asset registry to get the set of all class names deriving from Base
	TSet<FTopLevelAssetPath> DerivedNames;
	{
		TArray<FTopLevelAssetPath> BaseNames;
		BaseNames.Add(BaseClassName);

		const TSet<FTopLevelAssetPath> Excluded;
		AssetRegistry.GetDerivedClassNames(BaseNames, Excluded, DerivedNames);
	}

	// Set up a filter and then pull asset data for all blueprints in the specified path from the asset registry.
	// Note that this works in packaged builds too. Even though the blueprint itself cannot be loaded, its asset data
	// still exists and is tied to the UBlueprint type.
	Filter.ClassPaths.Add(UBlueprint::StaticClass()->GetClassPathName());
	Filter.bRecursiveClasses = true;
	Filter.bRecursivePaths = true;

	TArray< FAssetData > AssetList;
	AssetRegistry.GetAssets(Filter, AssetList);

	// Iterate over retrieved blueprint assets
	for(auto const& Asset : AssetList)
	{
		// Get the the class this blueprint generates (this is stored as a full path)
		auto GeneratedClassPathPtr = Asset.TagsAndValues.FindTag(GeneratedClassTag);
		if(GeneratedClassPathPtr.IsSet())
		{
			// Optionally ignore abstract classes
			// As of 4.12 I do not believe blueprints can be marked as abstract, but this may change so included for completeness.
			
			auto ClassFlagsPtr = Asset.TagsAndValues.FindTag(ClassFlagsTag);
			if(ClassFlagsPtr.IsSet())
			{
				int32 ClassFlags = FCString::Atoi(*ClassFlagsPtr.GetValue());
				if((ClassFlags & CLASS_Abstract) != 0)
				{
					continue;
				}
			}
			

			// Convert path to just the name part
			const FString ClassObjectPath = FPackageName::ExportTextPathToObjectPath(GeneratedClassPathPtr.GetValue());
			const FTopLevelAssetPath ClassName = FTopLevelAssetPath(ClassObjectPath);
			// Check this class is a subclass of Base
			if(!DerivedNames.Contains(ClassName))
			{
				continue;
			}
			
			// Store using the path to the generated class
			Subclasses.Add(TSoftClassPtr<T>(ClassObjectPath));
		}
	}
}