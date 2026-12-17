#include "Modules/ModuleManager.h"
#include "PropertyEditorModule.h"
#include "FunctionOverrideDetails.h"

class FBlueprintOverrideToggleModule : public IModuleInterface
{
public:
	virtual void StartupModule() override
	{
		FPropertyEditorModule& PropertyModule =
			FModuleManager::LoadModuleChecked<FPropertyEditorModule>("PropertyEditor");

		// The function details panel in the Blueprint editor shows the function's UEdGraph.
		PropertyModule.RegisterCustomClassLayout(
			"Object",
			FOnGetDetailCustomizationInstance::CreateStatic(&FFunctionOverrideDetails::MakeInstance));
		PropertyModule.NotifyCustomizationModuleChanged();
	}

	virtual void ShutdownModule() override
	{
		if (FModuleManager::Get().IsModuleLoaded("PropertyEditor"))
		{
			FPropertyEditorModule& PropertyModule =
				FModuleManager::GetModuleChecked<FPropertyEditorModule>("PropertyEditor");
			PropertyModule.UnregisterCustomClassLayout("Object");
			PropertyModule.NotifyCustomizationModuleChanged();
		}
	}
};

IMPLEMENT_MODULE(FBlueprintOverrideToggleModule, BlueprintOverrideToggle)
