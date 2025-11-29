// AIRayTracingOptimizer.h - 主插件头文件
#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

class FAIRayTracingOptimizerModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};