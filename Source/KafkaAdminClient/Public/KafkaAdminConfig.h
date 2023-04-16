// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "KafkaAdminConfig.generated.h"

UENUM(BlueprintType, meta = (ToolTip = "Kafka Client Configurations"))
enum class EKafkaAdminConfig : uint8
{
	BOOTSTRAP_SERVERS UMETA(ToolTip = "host:port pairs of brokers splitted ,."),
	SECURITY_PROTOCOL UMETA(ToolTip = "Protocol used to communicate with brokers."),
	SASL_KERBEROS_KINIT_CMD UMETA(ToolTip = "Shell command to refresh or acquire the client's Kerberos ticket."),
	SASL_KERBEROS_SERVICE_NAME UMETA(ToolTip = " The client's Kerberos principal name.")
};