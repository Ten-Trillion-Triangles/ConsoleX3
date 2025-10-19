// Copyright Ten Trillion Triangles LLC 2023. All Rights Reserved.

#include "ConsoleX3.h"

#define LOCTEXT_NAMESPACE "FConsoleX3Module"

void FConsoleX3Module::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
	
}

void FConsoleX3Module::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
	
}



#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FConsoleX3Module, ConsoleX3)