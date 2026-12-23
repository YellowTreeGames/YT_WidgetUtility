#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"

#include "UI/Confirmation/YT_ConfirmationReceiverInterface.h"
#include "UI/Confirmation/YT_ConfirmationTypes.h"

#include "YT_ConfirmationMenuInterface.generated.h"

/** Implement on any widget used as a confirmation dialog. UYT_ConfirmationWidget is a ready base. */
UINTERFACE(Blueprintable, MinimalAPI)
class UYT_ConfirmationMenuInterface : public UInterface
{
    GENERATED_BODY()
};

class YT_WIDGETUTILITY_API IYT_ConfirmationMenuInterface
{
    GENERATED_BODY()

/////////////
// Methods //
/////////////
public:
    /** Store the receiver, call ReceiveConfirmationResult on a choice, then remove the widget. */
    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "YT Helpers|Confirmation")
    void SetupConfirmation(const FYT_ConfirmationConfig& Config, const TScriptInterface<IYT_ConfirmationReceiverInterface>& Receiver);
};
