#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"

#include "YT_ConfirmationReceiverInterface.generated.h"

/** Implemented by whatever requests a confirmation and receives its result. */
UINTERFACE(Blueprintable, MinimalAPI)
class UYT_ConfirmationReceiverInterface : public UInterface
{
    GENERATED_BODY()
};

class YT_WIDGETUTILITY_API IYT_ConfirmationReceiverInterface
{
    GENERATED_BODY()

//////////////////////////
// Events and Delegates //
//////////////////////////
public:
    /** ContextToken is the caller's value from the config. ChoiceId is the chosen OptionId. */
    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "YT Helpers|Confirmation")
    void ReceiveConfirmationResult(FName ContextToken, FName ChoiceId);
};
