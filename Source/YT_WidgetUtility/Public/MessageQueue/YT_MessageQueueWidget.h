#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"

#include "MessageQueueTypes.h"

#include "YT_MessageQueueWidget.generated.h"

class UYT_MessageQueueMessageWidget;
class UMessageQueueManager;

UCLASS()
class YT_WIDGETUTILITY_API UYT_MessageQueueWidget : public UUserWidget
{
	GENERATED_BODY()

//////////
// Core //
//////////
public:
	UYT_MessageQueueWidget(const FObjectInitializer& ObjectInitializer);

protected:
	virtual void NativeConstruct() override;

/////////////
// Methods //
/////////////
public:
	UFUNCTION()
	void HandleMessageInFocus(const FMessageQueueMessage& Message);

	UFUNCTION()
	void HandleMessageOutFocus(const FMessageQueueMessage& Message);

	UFUNCTION()
	void BindManagerEvents();

	/** Set the message queue manager and automatically bind events */
	UFUNCTION(BlueprintCallable, Category = "Message Queue")
	void SetMessageQueueManager(UMessageQueueManager* NewManager);

////////////////
// Components //
////////////////
public:
	UPROPERTY(meta = (BindWidget))
	UPanelWidget* MessageContainer;

////////////////
// Attributes //
////////////////
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Message Queue")
	TSubclassOf<UYT_MessageQueueMessageWidget> MessageWidgetClass;

	UPROPERTY(BlueprintReadWrite, Category = "Message Queue")
	UMessageQueueManager* MessageQueueManager;

	/** Map of active message widgets keyed by message ID */
	UPROPERTY(VisibleAnywhere, Category = "Message Queue")
	TMap<FGuid, UYT_MessageQueueMessageWidget*> ActiveMessageWidgets;
};
