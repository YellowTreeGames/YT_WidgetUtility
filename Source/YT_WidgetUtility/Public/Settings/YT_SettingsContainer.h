#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"

#include "YT_SettingsContainer.generated.h"

/** Applies every UYT_SettingWidgetBase in its tree. Activatable, so the first control gets focus. */
UCLASS(Blueprintable, BlueprintType)
class YT_WIDGETUTILITY_API UYT_SettingsContainer : public UCommonActivatableWidget
{
	GENERATED_BODY()

//////////
// Core //
//////////
public:
	UYT_SettingsContainer(const FObjectInitializer& ObjectInitializer);

protected:
	virtual UWidget* NativeGetDesiredFocusTarget() const override;

/////////////
// Methods //
/////////////
public:
	/** Applies every setting widget found within this container's widget tree. */
	UFUNCTION(BlueprintCallable, Category = "Settings")
	void ApplySettings();
};
