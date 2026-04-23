#pragma once


#ifndef GET_NET_ROLE_AS_STRING
#define GET_NET_ROLE_AS_STRING(Role) \
GetNetRoleAsString(Role); 

#include "Engine/EngineTypes.h"

inline FString GetNetRoleAsString(ENetRole NetRole)
{
	return UEnum::GetValueAsString(NetRole);
}
#endif

#ifndef GET_NET_MODE_AS_STRING

#define GET_NET_MODE_AS_STRING(Mode) \
GetNetModeAsString(Mode);

#include "Engine/EngineBaseTypes.h"

inline FString GetNetModeAsString(ENetMode NetMode)
{
	switch (NetMode) {
	case NM_Standalone:
		return "Standalone";
	case NM_DedicatedServer:
		return "Dedicated Server";
	case NM_ListenServer:
		return "Listen Server";
	case NM_Client:
		return "Client";
	case NM_MAX:
		break;
	}
	return "_";
}

#endif

#ifndef FORMAT_STRING_WITH_NETMODE
#define FORMAT_STRING_WITH_NETMODE(Object, Message, ...) \
TEXT("%s"), *MyLog(Object, TEXT(Message), ##__VA_ARGS__)

#include "Engine/World.h"

inline void AddObjectInfo(const UObject* OwningObject, FString& Message)
{
	if (IsValid(OwningObject))
	{
		FString Prefix;

		// NetMode (if world is valid)
		if (IsValid(OwningObject->GetWorld()))
		{
			const FString NetMode = GET_NET_MODE_AS_STRING(OwningObject->GetWorld()->GetNetMode());
			Prefix += "[" + NetMode + "]";
		}
		

		// Object name
		Prefix += "[" + GetNameSafe(OwningObject) + "] ";

		// Prepend
		Message = Prefix + Message;
	}
	else
	{
		Message = "[InvalidObject] " + Message;
	}
}

// Arguments that have ->GetName()
template<typename F, typename = void, typename = void, typename... R> // +2 voids
auto FillArgs(FStringFormatOrderedArguments& Args, F&& First, R&&... Rest)
	-> std::void_t<decltype(First->GetName())>
{
	Args.Add(First != nullptr ? First->GetName() : TEXT("null"));
	FillArgs(Args, Forward<R>(Rest)...);
}

template<typename... T>
FString MyLog(const UObject* Object, const TCHAR* Format, T&&... Args)
{
	FStringFormatOrderedArguments OrderedArgs;
	FillArgs(OrderedArgs, Forward<T>(Args)...); // We'll write this next
	FString Message = FString::Format(Format, MoveTemp(OrderedArgs));

	AddObjectInfo(Object, Message);
	return Message;
}

#endif