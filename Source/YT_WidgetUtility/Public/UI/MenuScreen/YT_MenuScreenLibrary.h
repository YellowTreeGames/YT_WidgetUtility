#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"

#include "YT_MenuScreenLibrary.generated.h"

class UCommonActivatableWidget;
class UCommonActivatableWidgetSwitcher;
class UUserWidget;

/** Push and pop of sub-screens in a menu's UCommonActivatableWidgetSwitcher. */
UCLASS()
class YT_WIDGETUTILITY_API UYT_MenuScreenLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

/////////////
// Methods //
/////////////
public:
	/** Adds SubScreen to Switcher if not already a child, then makes it the active widget. */
	UFUNCTION(BlueprintCallable, Category = "YT Helpers|Menu Screen")
	static void PushSubScreen(UCommonActivatableWidgetSwitcher* Switcher, UUserWidget* SubScreen);

	/** Returns Switcher to its base index (0), e.g. the menu's own button panel. */
	UFUNCTION(BlueprintCallable, Category = "YT Helpers|Menu Screen")
	static void PopSubScreen(UCommonActivatableWidgetSwitcher* Switcher);

	/** Restores focus after the transition back to index 0, which CommonUI misses. Call once per widget. */
	UFUNCTION(BlueprintCallable, Category = "YT Helpers|Menu Screen")
	static void BindSubScreenFocusRestoration(UCommonActivatableWidgetSwitcher* Switcher, UCommonActivatableWidget* OwningWidget);
};
