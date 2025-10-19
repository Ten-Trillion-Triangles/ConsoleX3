// Copyright Ten Trillion Triangles LLC 2023. All Rights Reserved.

#pragma once

#include "Modules/ModuleManager.h"

class FConsoleX3Module : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

	
};
