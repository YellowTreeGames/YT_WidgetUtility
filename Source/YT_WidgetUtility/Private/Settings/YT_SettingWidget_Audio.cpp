#include "Settings/YT_SettingWidget_Audio.h"

#include "GameUserSettings/Definitions/YT_SettingDef_Numeric.h"
#include "YT_WidgetUtilityLogging.h"

#include "AudioSlider.h"
#include "Components/TextBlock.h"

void UYT_SettingWidget_Audio::NativeConstruct()
{
	Super::NativeConstruct();

	if (UYT_SettingDef_Numeric* NumericDef = Cast<UYT_SettingDef_Numeric>(SettingDefinition))
	{
		if (AudioSlider)
		{
			AudioSlider->Value = NumericDef->GetPendingValue();
			AudioSlider->OnValueChanged.RemoveDynamic(this, &UYT_SettingWidget_Audio::OnSliderValueChanged);
			AudioSlider->OnValueChanged.AddDynamic(this, &UYT_SettingWidget_Audio::OnSliderValueChanged);
		}
	}
}

void UYT_SettingWidget_Audio::NativeDestruct()
{
	if (AudioSlider)
	{
		AudioSlider->OnValueChanged.RemoveDynamic(this, &UYT_SettingWidget_Audio::OnSliderValueChanged);
	}
	Super::NativeDestruct();
}

void UYT_SettingWidget_Audio::UpdateWidgetVisuals_Implementation()
{
	if (UYT_SettingDef_Numeric* NumericDef = Cast<UYT_SettingDef_Numeric>(SettingDefinition))
	{
		float PendingValue = NumericDef->GetPendingValue();
		if (AudioSlider)
		{
			AudioSlider->Value = PendingValue;
		}

		if (ValueText)
		{
			int32 PercentValue = FMath::RoundToInt(PendingValue * 100.0f);
			ValueText->SetText(FText::Format(FText::FromString(TEXT("{0}%")), FText::AsNumber(PercentValue)));
		}
	}
}

void UYT_SettingWidget_Audio::OnSliderValueChanged(float NewValue)
{
	if (UYT_SettingDef_Numeric* NumericDef = Cast<UYT_SettingDef_Numeric>(SettingDefinition))
	{
		UE_LOG(LogYT_WidgetUtility_Settings, Verbose, TEXT("%s audio slider value changed to %f."), *GetName(), NewValue);
		NumericDef->SetPendingValue(NewValue);
	}
}

UWidget* UYT_SettingWidget_Audio::GetFocusTarget() const
{
	return AudioSlider;
}
