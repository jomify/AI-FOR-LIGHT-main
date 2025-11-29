// AIRayTracingOptimizer.cpp - 主插件实现文件
#include "AIRayTracingOptimizer.h"

#define LOCTEXT_NAMESPACE "FAIRayTracingOptimizerModule"

void FAIRayTracingOptimizerModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
}

void FAIRayTracingOptimizerModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FAIRayTracingOptimizerModule, AIRayTracingOptimizer)