// Copyright Epic Games, Inc. All Rights Reserved.

#include "SmartGameUserSettings.h"
#include "GameplayTagsManager.h"
#include "Misc/Paths.h"

#define LOCTEXT_NAMESPACE "FSmartGameUserSettingsModule"

void FSmartGameUserSettingsModule::StartupModule()
{
	UGameplayTagsManager::Get().AddTagIniSearchPath(
		FPaths::ProjectPluginsDir() /
		TEXT("SmartGameUserSettings/Config/Tags")
	);
}

void FSmartGameUserSettingsModule::ShutdownModule()
{
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FSmartGameUserSettingsModule, SmartGameUserSettings)