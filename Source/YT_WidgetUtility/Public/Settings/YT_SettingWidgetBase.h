#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"

#include "GameUserSettings/Definitions/YT_SettingDefinition.h"

#include "YT_SettingWidgetBase.generated.h"

class UTextBlock;

/** Knows only its setting definition asset and the gameplay tags. */
UCLASS(Abstract)
class YT_WIDGETUTILITY_API UYT_SettingWidgetBase : public UUserWidget
{
	GENERATED_BODY()

//////////
// Core //
//////////
protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	virtual void SynchronizeProperties() override;

////////////////
// Components //
////////////////
protected:
	UPROPERTY(BlueprintReadOnly, Category = "Components", meta = (BindWidget, OptionalWidget = true))
	UTextBlock* DisplayNameText;

////////////////
// Attributes //
////////////////
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Setting", meta = (ExposeOnSpawn = true))
	UYT_SettingDefinition* SettingDefinition;

/////////////
// Methods //
/////////////
protected:
	void UpdateDisplayName();

	/** Updates the widget's visuals based on the current pending value in GameUserSettings */
	UFUNCTION(BlueprintNativeEvent, Category = "Setting")
	void UpdateWidgetVisuals();

	UFUNCTION()
	void OnSettingPendingChanged(FGameplayTag SettingTag);

	UFUNCTION()
	void OnSettingChanged(FGameplayTag SettingTag);

public:
	/** Control to focus when the settings menu activates, or nullptr. */
	virtual UWidget* GetFocusTarget() const { return nullptr; }
};
