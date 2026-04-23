// Fill out your copyright notice in the Description page of Project Settings.


#include "EnvironmentQuery/Generators/EnvQueryGenerator_SoftActorsOfClass.h"

#include "EngineUtils.h"
#include "EnvironmentQuery/EnvQueryTypes.h"
#include "EnvironmentQuery/Contexts/EnvQueryContext_Querier.h"
#include "EnvironmentQuery/Items/EnvQueryItemType_Actor.h"

#define LOCTEXT_NAMESPACE "EnvQueryGenerator"

UEnvQueryGenerator_SoftActorsOfClass::UEnvQueryGenerator_SoftActorsOfClass()
{
	ItemType = UEnvQueryItemType_Actor::StaticClass();

	SearchedActorClass = nullptr;
	GenerateOnlyActorsInRadius.DefaultValue = true;
	SearchRadius.DefaultValue = 500.0f;
	SearchCenter = UEnvQueryContext_Querier::StaticClass();
}

void UEnvQueryGenerator_SoftActorsOfClass::GenerateItems(FEnvQueryInstance& QueryInstance) const
{

	if(!ensureAlwaysMsgf(!SearchedActorClass.IsNull(), TEXT("EnvQueryGenerator_Interface: FilterActorClass is not valid!")))
	{
		return;
	}

	TArray<AActor*> MatchingActors;
	const TSubclassOf<AActor> FilterActorClass = SearchedActorClass.LoadSynchronous();
	
	for (FActorIterator It(QueryInstance.World); It; ++It)
	{
		AActor* Actor = *It;

		if(!Actor->IsA(FilterActorClass))
		{
			continue;
		}
		
		MatchingActors.AddUnique(Actor);
	}

	QueryInstance.AddItemData<UEnvQueryItemType_Actor>(MatchingActors);

}

FText UEnvQueryGenerator_SoftActorsOfClass::GetDescriptionTitle() const
{
	FFormatNamedArguments Args;
	Args.Add(TEXT("DescriptionTitle"), Super::GetDescriptionTitle());
	Args.Add(TEXT("ActorsClass"), FText::FromString(GetNameSafe(SearchedActorClass.LoadSynchronous())));

	if (!GenerateOnlyActorsInRadius.IsDynamic() && !GenerateOnlyActorsInRadius.GetValue())
	{
		return FText::Format(LOCTEXT("DescriptionGenerateActors", "{DescriptionTitle}: generate set of actors of {ActorsClass}"), Args);
	}

	Args.Add(TEXT("DescribeContext"), UEnvQueryTypes::DescribeContext(SearchCenter));
	return FText::Format(LOCTEXT("DescriptionGenerateActorsAroundContext", "{DescriptionTitle}: generate set of actors of {ActorsClass} around {DescribeContext}"), Args);
}

FText UEnvQueryGenerator_SoftActorsOfClass::GetDescriptionDetails() const
{
	FFormatNamedArguments Args;
	Args.Add(TEXT("Radius"), FText::FromString(SearchRadius.ToString()));

	FText Desc = FText::Format(LOCTEXT("ActorsOfClassDescription", "radius: {Radius}"), Args);

	return Desc;
}


#undef LOCTEXT_NAMESPACE