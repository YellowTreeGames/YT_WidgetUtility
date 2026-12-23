#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"

#include "YTWidget_MainMenu.generated.h"

class UCommonActivatableWidgetSwitcher;
class UYT_ButtonBase;
class UYT_SettingsScreen;

/** Activatable, so CommonUI routes gamepad focus and back to it. */
UCLASS(BlueprintType, Blueprintable)
class YT_WIDGETUTILITY_API UYTWidget_MainMenu : public UCommonActivatableWidget
{
	GENERATED_BODY()

//////////
// Core //
//////////
public:
	UYTWidget_MainMenu(const FObjectInitializer& ObjectInitializer);

protected:
	virtual void NativeConstruct() override;

	/** Hosts sub-screens such as Settings. Index 0 is the menu itself. */
	UPROPERTY(BlueprintReadOnly, Category = "Main Menu", meta = (BindWidgetOptional))
	TObjectPtr<UCommonActivatableWidgetSwitcher> ScreenSwitcher;

////////////////////////
// Events & Delegates //
////////////////////////
public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnExitRequested);

	UPROPERTY(BlueprintAssignable, Category = "Main Menu|Events")
	FOnExitRequested OnExitRequested;

/////////////
// Methods //
/////////////
public:
	UFUNCTION(BlueprintCallable, Category = "Main Menu")
	void RequestExit();

	//////////////
	// Settings //
	//////////////
public:
	/** Closes the Settings sub-screen if it is currently open. Returns true if it was open and closed. */
	UFUNCTION(BlueprintCallable, Category = "Main Menu")
	bool TryCloseSettings();

protected:
	/** Opens the Settings sub-screen over this menu's own buttons. */
	UPROPERTY(BlueprintReadOnly, Category = "Main Menu", meta = (BindWidgetOptional))
	TObjectPtr<UYT_ButtonBase> SettingsButton;

	/** Settings sub-screen instance pushed/popped on ScreenSwitcher. */
	UPROPERTY(BlueprintReadOnly, Category = "Main Menu", meta = (BindWidgetOptional))
	TObjectPtr<UYT_SettingsScreen> SettingsScreen;

private:
	void HandleSettingsButtonClicked();

	UFUNCTION()
	void HandleSettingsClosed();
};
