// Copyright Spyderweb Studios Ltd, 2026. All Rights Reserved.

#pragma once

#include "Modules/ModuleManager.h"

class FSpyderwebUtilityPluginModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};

DECLARE_LOG_CATEGORY_EXTERN(LogSpyderwebUtility, Verbose, All);