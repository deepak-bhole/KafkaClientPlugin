// Copyright (c) 2023-2024 Dhriti Tech.

#pragma once
#include "KafkaAdminConfig.generated.h"

UENUM(BlueprintType, meta = (ToolTip = "Kafka Admin Client Configurations"))

enum class EKafkaAdminConfig : uint8
{
	BOOTSTRAP_SERVERS UMETA(ToolTip = "host:port pairs of brokers splitted ,."),
	SECURITY_PROTOCOL UMETA(ToolTip = "Protocol used to communicate with brokers."),
	SASL_MECHANISMS UMETA(ToolTip = "Mechanism used to communicate with brokers."),
	SASL_USERNAME UMETA(ToolTip = "username of user for communication to brokers."),
	SASL_PASSWORD UMETA(ToolTip = "password of user for communication to brokers."),
	SASL_KERBEROS_KINIT_CMD UMETA(ToolTip = "Shell command to refresh or acquire the client's Kerberos ticket."),
	SASL_KERBEROS_SERVICE_NAME UMETA(ToolTip = " The client's Kerberos principal name.")
};