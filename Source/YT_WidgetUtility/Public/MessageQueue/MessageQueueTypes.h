#pragma once

#include "CoreMinimal.h"

#include "MessageQueueTypes.generated.h"

USTRUCT(BlueprintType, Blueprintable)
struct FMessageQueueMessage
{
	GENERATED_BODY()

//////////
// Core //
//////////
public:
	FMessageQueueMessage();

	FMessageQueueMessage(const FString& InMessage);

////////////////
// Attributes //
////////////////
public:
	UPROPERTY(BlueprintReadOnly, Category = "Message Queue")
	FGuid MessageId;

	UPROPERTY(BlueprintReadWrite, Category = "Message Queue")
	FString Message;

/////////////
// Methods //
/////////////
public:
	bool operator==(const FMessageQueueMessage& Other) const
	{
		return MessageId == Other.MessageId;
	}

	bool operator!=(const FMessageQueueMessage& Other) const
	{
		return !(*this == Other);
	}

	friend uint32 GetTypeHash(const FMessageQueueMessage& Message)
	{
		return GetTypeHash(Message.MessageId);
	}
};
