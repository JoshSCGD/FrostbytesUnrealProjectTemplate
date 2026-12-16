#include "SmartUILayers.h"
#include "GameplayTagsManager.h"
#include "Misc/Paths.h"

#define LOCTEXT_NAMESPACE "FSmartUILayersModule"

void FSmartUILayersModule::StartupModule()
{
    UGameplayTagsManager::Get().AddTagIniSearchPath(
        FPaths::Combine(
            FPaths::ProjectPluginsDir(),
            TEXT("SmartUILayers/Config/Tags")
        )
    );
}

void FSmartUILayersModule::ShutdownModule()
{
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FSmartUILayersModule, SmartUILayers)