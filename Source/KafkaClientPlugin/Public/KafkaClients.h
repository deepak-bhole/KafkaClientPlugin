// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Modules/ModuleManager.h"
#include "KafkaConsumerClient.h"
#include "KafkaProducerClient.h"
#include "KafkaAdminClient.h"

DECLARE_LOG_CATEGORY_EXTERN(LogKafkaClients, Log, All);


class KAFKACLIENTS_API FKafkaClientsModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

	/**
		* Get Kafka Consumer singleton.
		*
		* @return TSharedPtr<FKafkaConsumerModule> singleton
		*/
	FORCEINLINE TSharedPtr<FKafkaConsumerClientModule> GetConsumer() const {
		return KafkaConsumer;
	}

	/**
	* Get Kafka Producer singleton.
	*
	* @return TSharedPtr<FKafkaProducerModule> singleton
	*/
	FORCEINLINE TSharedPtr<FKafkaProducerClientModule> GetProducer() const {
		return KafkaProducer;
	}

	/**
	* Get Kafka Admin singleton.
	*
	* @return TSharedPtr<FKafkaAdminModule> singleton
	*/
	FORCEINLINE TSharedPtr<FKafkaAdminClientModule> GetAdmin() const {
		return KafkaAdmin;
	}

	/**
	* Get Easy kafka singleton.
	*
	* @return FEasyKafkaModule ref.
	*/
	static FKafkaClientsModule& Get();
private:
	TSharedPtr<FKafkaConsumerClientModule> KafkaConsumer = nullptr;
	TSharedPtr<FKafkaProducerClientModule> KafkaProducer = nullptr;
	TSharedPtr<FKafkaAdminClientModule> KafkaAdmin = nullptr;
	static FKafkaClientsModule* KafkaClients;

};
