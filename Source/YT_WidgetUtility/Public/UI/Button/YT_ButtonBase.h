#pragma once

#include "CoreMinimal.h"
#include "CommonButtonBase.h"

#include "YT_ButtonBase.generated.h"

class UTextBlock;

/** Button base. Style it in a Blueprint subclass and reuse that subclass across buttons. */
UCLASS()
class YT_WIDGETUTILITY_API UYT_ButtonBase : public UCommonButtonBase
{
	GENERATED_BODY()

//////////
// Core //
//////////
public:
	UYT_ButtonBase(const FObjectInitializer& ObjectInitializer);

protected:
	virtual void NativePreConstruct() override;

////////////////
// Components //
////////////////
protected:
	/** Optional text label. SetButtonText no-ops if the Blueprint doesn't bind this. */
	UPROPERTY(BlueprintReadOnly, Category = "Button", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> ButtonLabel;

////////////////
// Attributes //
////////////////
public:
	/** Change at runtime through SetButtonText, so ButtonLabel stays in sync. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Button")
	FText ButtonText;

/////////////
// Methods //
/////////////
public:
	/** Sets the button's label text, if this Blueprint binds a ButtonLabel text block. */
	UFUNCTION(BlueprintCallable, Category = "Button")
	void SetButtonText(const FText& InText);
};
