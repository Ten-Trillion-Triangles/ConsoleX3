// Copyright Ten Trillion Triangles LLC 2023. All Rights Reserved.

#include "ConsoleX3BPLibrary.h"
#include "ConsoleX3.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "HAL/Platform.h"

#if PLATFORM_LINUX
#include "Linux/LinuxPlatformApplicationMisc.h"
#endif

#if PLATFORM_ANDROID
#include "Android/AndroidPlatformApplicationMisc.h"
#endif

#if PLATFORM_WINDOWS
#include "Windows/WindowsPlatformApplicationMisc.h"
#endif

#if PLATFORM_IOS
#include "IOS/IOSPlatformApplicationMisc.h"
#endif

#if PLATFORM_MAC
#include "Mac/MacPlatformApplicationMisc.h"
#endif




UConsoleX3BPLibrary::UConsoleX3BPLibrary(const FObjectInitializer& ObjectInitializer)
: Super(ObjectInitializer)
{

}

float UConsoleX3BPLibrary::ConsoleX3SampleFunction(float Param)
{
	return -1;
}

void UConsoleX3BPLibrary::CopyClipboard(FString target)
{
	const TCHAR* Tconvert = *target;
	//FGenericPlatformMisc::ClipboardCopy(Tconvert);

	/*A bug exists in FGenericApplicationPlatformMisc::ClipboardCopy. This is a workaround.
	 *In 4.18 they deprecated the only working version of this function. And planned to move it to FGenericPlatformMisc.
	 *However, instead of doing that they declared an empty function. They then removed the only working version at 5.4.
	 *After tracing things back we found that a shim was being used to do void pointer to a global function.
	 *Declaring a void pointer inside a function is a fairly big hack, but it allows us to hook to the global function.
	 *Someone connected this shim but did not use in the function it was supposed to. But because it does exist we can
	 *attempt to call it here. And surprisingly it works.
	 */
	CORE_API extern void (*ClipboardCopyShim)(const TCHAR* Text);
	ClipboardCopyShim = &FPlatformApplicationMisc::ClipboardCopy;

	if(ClipboardCopyShim == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to find ClipboardCopyShim"));
	}
	ClipboardCopyShim(Tconvert);
}


//Spawns a C++ actor.
AActor* UConsoleX3BPLibrary::SpawnActorCpp(UClass* SpawnClass)
{
	// Get a reference to the world
	UWorld* World = GetWorld();

	// Define the spawn transform (location, rotation, scale)
	FTransform SpawnTransform;

	

	// Spawn the actor
	AActor* SpawnedActor = World->SpawnActor<AActor>(SpawnClass, SpawnTransform);

	return SpawnedActor;
	
}

AActor* UConsoleX3BPLibrary::SpawnActorBp(UObject* WorldContext, UClass* TargetClass)
{
	// Get a reference to the world
	UWorld* World = WorldContext->GetWorld();

	// Load the blueprint class
	UClass* BlueprintClass = TargetClass;
	AActor* SpawnedActor;

	if(BlueprintClass->IsChildOf(AActor::StaticClass()))
	{
		// Define the spawn transform (location, rotation, scale)
		FTransform SpawnTransform;

		// Spawn the actor
		 SpawnedActor = World->SpawnActor<AActor>(BlueprintClass, SpawnTransform);

		return SpawnedActor;
		
	}

	else
	{
		return nullptr;
	}

	

}



//Checks if the given class is a child of the target class.
bool UConsoleX3BPLibrary::IsChildOfBp(UClass* IsChildOf, UClass* TargetClass)
{
	if(IsChildOf->IsChildOf(TargetClass))
	{
		return true;
	}

	return false;
}




//Sets the net cull distance of an actor dynamically.
void UConsoleX3BPLibrary::SetNetCullBp(AActor* TargetActor)
{

#if PLATFORM_WINDOWS
	
	TargetActor->NetCullDistanceSquared = FLT_MAX;

#else
	TargetActor->NetCullDistanceSquared = DBL_MAX;
#endif
	
}

int UConsoleX3BPLibrary::CountMatchingChars(const FString& StringA, const FString& StringB)
{
	int MatchingChars = 0;
	int LengthA = StringA.Len();
	int LengthB = StringB.Len();

	for (int IndexA = 0; IndexA < LengthA; IndexA++)
	{
		TCHAR CharacterA = StringA[IndexA];
		for (int IndexB = 0; IndexB < LengthB; IndexB++)
		{
			TCHAR CharacterB = StringB[IndexB];
			if (CharacterA == CharacterB)
			{
				MatchingChars++;
				break;
			}
		}
	}

	return MatchingChars;
}








//Sort FString array by len
TArray<FString> UConsoleX3BPLibrary::SortStringsByLength(const TArray<FString>& InputStrings)
{
	// Create a vector of pairs where the first element is the input string and the second element is the length of the string
	TArray<TPair<FString, int32>> StringPairs;
	for (const auto& Str : InputStrings)
	{
		StringPairs.Emplace(Str, Str.Len());
	}

	
	// Sort the vector of pairs by the length of the string in descending order
	StringPairs.Sort([](const TPair<FString, int32>& A, const TPair<FString, int32>& B)
		{
			return A.Value > B.Value;
		});

	// Extract the sorted strings from the sorted vector of pairs and return as TArray<FString>
	TArray<FString> SortedStrings;
	for (const auto& Pair : StringPairs)
	{
		SortedStrings.Emplace(Pair.Key);
	}
	return SortedStrings;
}



