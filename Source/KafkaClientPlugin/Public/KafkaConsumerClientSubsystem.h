// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"
#include "Subsystems/EngineSubsystem.h"
#include "Templates/SharedPointer.h"
#include "ConsumerCallback.h"
#include "ConsumerRecord.h"
#include "KafkaClients.h"
#include "KafkaConsumerClientSubsystem.generated.h"

/**
 * 
 */
UCLASS()
class KAFKACLIENTS_API UKafkaConsumerClientSubsystem : public UEngineSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	/*
				  Consumer Note
	Don't use manual commit unless you go single thread
	Instead of using Events
	Otherwise you might end up reading the message twice.
	*/
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FConsumerError, const FString&, Error);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FConsumingStopped);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCommit, const FConsumerCallback&, CommitCallback);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnNewMessage, const TArray<FConsumerRecord>&, Messages);

	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Create Consumer", ToolTip = "Create a kafka Consumer. Call it once.", Keywords = "KafkaClient sample test testing"), Category = "KafkaClient|Consumer")
		void CreateConsumerDefault(FString Servers, FString UserName, FString Password);
	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Create Consumer", ToolTip = "Create a kafka Consumer. Call it once.", Keywords = "KafkaClient sample test testing"), Category = "KafkaClient|Consumer")
		void CreateConsumer(FString Servers, FString UserName, FString Password, TMap<EKafkaConsumerConfig, FString> Configuration);
	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Create Consumer", ToolTip = "Create a kafka Consumer. Call it once.", Keywords = "KafkaClient sample test testing"), Category = "KafkaClient|Consumer")
		void CreateConsumerStr(FString Servers, FString UserName, FString Password, TMap<FString, FString> Configuration);
	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Subscribe", ToolTip = "Subscribe to topics", Keywords = "KafkaClient sample test testing"), Category = "KafkaClient|Consumer")
		void Subscribe(TArray<FString> Topics, int Timeout = 1000);
	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Unsubscribe", ToolTip = "Unsubscribe from all topics.", Keywords = "KafkaClient sample test testing"), Category = "KafkaClient|Consumer")
		void Unsubscribe(int Timeout = 1000);
	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Commit", ToolTip = "Commit offsets synchronous.warning Blocking.might consume same record multiple times.", Keywords = "KafkaClient sample test testing"), Category = "KafkaClient|Consumer")
		bool Commit();
	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Commit Async", ToolTip = "", Keywords = "KafkaClient sample test testing"), Category = "KafkaClient|Consumer")
		void CommitAsync();
	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Start Consuming", ToolTip = "Start Consuming async.", Keywords = "KafkaClient sample test testing"), Category = "KafkaClient|Consumer")
		int32 StartConsuming();
	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Stop Consuming", ToolTip = "Stop Consuming async, OnStop callback called.", Keywords = "KafkaClient sample test testing"), Category = "KafkaClient|Consumer")
		void StopConsuming();
	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Pause Consuming", ToolTip = "Pause consuming records until ContinueConsuming is called.", Keywords = "KafkaClient sample test testing"), Category = "KafkaClient|Consumer")
		void PauseConsuming();
	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Resume Consuming", ToolTip = "Resume consuming records after pause.", Keywords = "KafkaClient sample test testing"), Category = "KafkaClient|Consumer")
		void ResumeConsuming();
	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Get Subscription", ToolTip = "Get all subscription topics.", Keywords = "KafkaClient sample test testing"), Category = "KafkaClient|Consumer")
		TArray<FString> GetSubscription();
	UFUNCTION(BlueprintCallable, meta = (DisplayName = "SetGoupId", ToolTip = "Set group Id of this consumer.", Keywords = "KafkaClient sample test testing"), Category = "KafkaClient|Consumer")
		void SetGroupId(FString GroupId);
	UPROPERTY(BlueprintAssignable, meta = (DisplayName = "OnConsumerError", ToolTip = "On consumer error callback.", Keywords = ""), Category = "KafkaClient|Consumer")
		FConsumerError OnConsumerError;
	UPROPERTY(BlueprintAssignable, meta = (DisplayName = "OnConsumeStopped", ToolTip = "On Stop consuming callback.", Keywords = ""), Category = "KafkaClient|Consumer")
		FConsumingStopped OnConsumingStopped;
	UPROPERTY(BlueprintAssignable, meta = (DisplayName = "OnCommit", ToolTip = "On Commit async callback.", Keywords = ""), Category = "KafkaClient|Consumer")
		FOnCommit OnCommit;
	UPROPERTY(BlueprintAssignable, meta = (DisplayName = "OnNewMessage", ToolTip = "On new messages consumed callback.", Keywords = ""), Category = "KafkaClient|Consumer")
		FOnNewMessage OnNewMessage;

	TSharedPtr<FKafkaClientsModule> GetKafkaClientPlugin();

private:

	TSharedPtr<FKafkaClientsModule> KafkaClients = nullptr;
	void OnConsumingError(const FString& Error);
	void OnNewMessageCallback(const TArray<FConsumerRecord>& Messages);
	void OnCommitCallback(const FConsumerCallback& callback);
	void OnStopConsuming();

};
