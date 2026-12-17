#pragma once

#include "CoreMinimal.h"
#include "IDetailCustomization.h"

class UBlueprint;
class UK2Node_FunctionEntry;

/** Adds an "Overridable in Child Blueprints" checkbox to the Graph category of Blueprint function details. */
class FFunctionOverrideDetails : public IDetailCustomization
{
public:
	static TSharedRef<IDetailCustomization> MakeInstance();

	virtual void CustomizeDetails(IDetailLayoutBuilder& DetailBuilder) override;

private:
	ECheckBoxState GetCheckState() const;
	void OnCheckStateChanged(ECheckBoxState NewState);
	bool IsCheckEnabled() const;

	TWeakObjectPtr<UBlueprint> Blueprint;
	TWeakObjectPtr<UK2Node_FunctionEntry> EntryNode;
};
