#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"

#include "YTWidget_Pause.generated.h"

class UCommonActivatableWidgetSwitcher;
class UYT_ButtonBase;
class UYT_SettingsScreen;

/** Activatable pause menu with optional buttons. Back resumes unless a sub-screen is open. */
UCLASS(BlueprintType, Blueprintable)
class YT_WIDGETUTILITY_API UYTWidget_Pause : public UCommonActivatableWidget
{
	GENERATED_BODY()

//////////
// Core //
//////////
public:
	UYTWidget_Pause(const FObjectInitializer& ObjectInitializer);

protected:
	virtual void NativeConstruct() override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;
	virtual bool NativeOnHandleBackAction() override;

///////////
// Pause //
///////////
public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnResumeRequested);

	UPROPERTY(BlueprintAssignable, Category = "Pause|Events")
	FOnResumeRequested OnResumeRequested;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnExitToMenuRequested);

	UPROPERTY(BlueprintAssignable, Category = "Pause|Events")
	FOnExitToMenuRequested OnExitToMenuRequested;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnExitDesktopRequested);

	UPROPERTY(BlueprintAssignable, Category = "Pause|Events")
	FOnExitDesktopRequested OnExitDesktopRequested;

	UFUNCTION(BlueprintCallable, Category = "Pause")
	void RequestResume();

	UFUNCTION(BlueprintCallable, Category = "Pause")
	void RequestExitToMenu();

	UFUNCTION(BlueprintCallable, Category = "Pause")
	void RequestExitDesktop();

protected:
	/** Default gamepad focus target on activation. */
	UPROPERTY(BlueprintReadOnly, Category = "Pause", meta = (BindWidgetOptional))
	TObjectPtr<UYT_ButtonBase> ResumeButton;

	/** Leaves the current session and returns to the main menu. */
	UPROPERTY(BlueprintReadOnly, Category = "Pause", meta = (BindWidgetOptional))
	TObjectPtr<UYT_ButtonBase> ExitToMenuButton;

	/** Quits the game entirely. Bind only on platforms that allow quitting to desktop. */
	UPROPERTY(BlueprintReadOnly, Category = "Pause", meta = (BindWidgetOptional))
	TObjectPtr<UYT_ButtonBase> ExitDesktopButton;

	/** Hosts sub-screens such as Settings. Index 0 is the menu itself. */
	UPROPERTY(BlueprintReadOnly, Category = "Pause", meta = (BindWidgetOptional))
	TObjectPtr<UCommonActivatableWidgetSwitcher> ScreenSwitcher;

private:
	void HandleResumeButtonClicked();
	void HandleExitToMenuButtonClicked();
	void HandleExitDesktopButtonClicked();

	//////////////
	// Settings //
	//////////////
public:
	/** Closes the Settings sub-screen if it is currently open. Returns true if it was open and closed. */
	UFUNCTION(BlueprintCallable, Category = "Pause")
	bool TryCloseSettings();

protected:
	/** Opens the Settings sub-screen over this menu's own buttons. */
	UPROPERTY(BlueprintReadOnly, Category = "Pause", meta = (BindWidgetOptional))
	TObjectPtr<UYT_ButtonBase> SettingsButton;

	/** Settings sub-screen instance pushed/popped on ScreenSwitcher. */
	UPROPERTY(BlueprintReadOnly, Category = "Pause", meta = (BindWidgetOptional))
	TObjectPtr<UYT_SettingsScreen> SettingsScreen;

private:
	void HandleSettingsButtonClicked();

	UFUNCTION()
	void HandleSettingsClosed();
};
