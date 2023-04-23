// Copyright (c) 2023-2024 Dhriti Tech.

using System.IO;
using UnrealBuildTool;

public class KafkaProducerClient : ModuleRules
{
	public KafkaProducerClient(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;
		CppStandard = CppStandardVersion.Cpp17;

		PublicIncludePaths.AddRange(
			new string[] {
			
			}
			);
				
		
		PrivateIncludePaths.AddRange(
			new string[] {
				
			}
			);
			
		
		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"CoreUObject"
			}
			);
			
		
		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"Engine",
				"KafkaClientPluginLibrary"	
			}
			);

		bEnableExceptions = true;
		bUseRTTI = true;
	}
}
