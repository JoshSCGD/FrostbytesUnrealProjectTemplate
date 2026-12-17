#include "FunctionOverrideDetails.h"

#include "DetailLayoutBuilder.h"
#include "DetailCategoryBuilder.h"
#include "DetailWidgetRow.h"
#include "Widgets/Input/SCheckBox.h"
#include "Widgets/Text/STextBlock.h"
#include "Engine/Blueprint.h"
#include "EdGraph/EdGraph.h"
#include "K2Node_FunctionEntry.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "ScopedTransaction.h"

DEFINE_LOG_CATEGORY_STATIC(LogOverrideToggle, Log, All);

#define LOCTEXT_NAMESPACE "FunctionOverrideDetails"

TSharedRef<IDetailCustomization> FFunctionOverrideDetails::MakeInstance()
{
	return MakeShared<FFunctionOverrideDetails>();
}

void FFunctionOverrideDetails::CustomizeDetails(IDetailLayoutBuilder& DetailBuilder)
{
	TArray<TWeakObjectPtr<UObject>> Objects;
	DetailBuilder.GetObjectsBeingCustomized(Objects);

	UE_LOG(LogOverrideToggle, Log, TEXT("CustomizeDetails: %d object(s), first class = %s"),
		Objects.Num(),
		(Objects.Num() > 0 && Objects[0].IsValid()) ? *Objects[0]->GetClass()->GetName() : TEXT("none"));

	if (Objects.Num() != 1) { return; }

	UEdGraph* Graph = Cast<UEdGraph>(Objects[0].Get());
	if (!Graph) { UE_LOG(LogOverrideToggle, Log, TEXT("Exit: not a UEdGraph")); return; }

	UBlueprint* BP = FBlueprintEditorUtils::FindBlueprintForGraph(Graph);
	if (!BP || !BP->ParentClass) { UE_LOG(LogOverrideToggle, Log, TEXT("Exit: no blueprint")); return; }

	if (!BP->FunctionGraphs.Contains(Graph)) { UE_LOG(LogOverrideToggle, Log, TEXT("Exit: not in FunctionGraphs")); return; }

	if (BP->ParentClass->FindFunctionByName(Graph->GetFName())) { UE_LOG(LogOverrideToggle, Log, TEXT("Exit: parent has this function")); return; }

	TArray<UK2Node_FunctionEntry*> Entries;
	Graph->GetNodesOfClass<UK2Node_FunctionEntry>(Entries);
	if (Entries.Num() != 1) { UE_LOG(LogOverrideToggle, Log, TEXT("Exit: %d entry nodes"), Entries.Num()); return; }

	UE_LOG(LogOverrideToggle, Log, TEXT("Adding row for %s"), *Graph->GetName());

	Blueprint = BP;
	EntryNode = Entries[0];

	IDetailCategoryBuilder& Category = DetailBuilder.EditCategory("Graph");

	Category.AddCustomRow(LOCTEXT("FilterText", "override overridable virtual final"))
		.IsEnabled(TAttribute<bool>::CreateSP(this, &FFunctionOverrideDetails::IsCheckEnabled))
		.NameContent()
		[
			SNew(STextBlock)
			.Text(LOCTEXT("OverridableLabel", "Overridable in Child Blueprints"))
			.ToolTipText(LOCTEXT("OverridableTooltip",
				"When unchecked, child Blueprints cannot override this function and it will not appear in their Override dropdown. Only applies to public and protected functions."))
			.Font(DetailBuilder.GetDetailFont())
		]
		.ValueContent()
		[
			SNew(SCheckBox)
			.IsChecked(this, &FFunctionOverrideDetails::GetCheckState)
			.OnCheckStateChanged(this, &FFunctionOverrideDetails::OnCheckStateChanged)
		];
}

ECheckBoxState FFunctionOverrideDetails::GetCheckState() const
{
	const UK2Node_FunctionEntry* Entry = EntryNode.Get();
	if (!Entry)
	{
		return ECheckBoxState::Checked;
	}
	return (Entry->GetExtraFlags() & FUNC_BlueprintEvent) ? ECheckBoxState::Checked : ECheckBoxState::Unchecked;
}

bool FFunctionOverrideDetails::IsCheckEnabled() const
{
	const UK2Node_FunctionEntry* Entry = EntryNode.Get();
	// Private functions can't be overridden anyway.
	return Entry && !(Entry->GetExtraFlags() & FUNC_Private);
}

void FFunctionOverrideDetails::OnCheckStateChanged(ECheckBoxState NewState)
{
	UK2Node_FunctionEntry* Entry = EntryNode.Get();
	UBlueprint* BP = Blueprint.Get();
	if (!Entry || !BP)
	{
		return;
	}

	const FScopedTransaction Transaction(LOCTEXT("ToggleOverridable", "Change Function Overridability"));
	BP->Modify();
	Entry->Modify();

	if (NewState == ECheckBoxState::Checked)
	{
		Entry->AddExtraFlags(FUNC_BlueprintEvent);
	}
	else
	{
		Entry->ClearExtraFlags(FUNC_BlueprintEvent);
	}

	// Function flags changed, so recompile this Blueprint and its dependents.
	FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(BP);
}

#undef LOCTEXT_NAMESPACE
