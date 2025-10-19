// Copyright Ten Trillion Triangles LLC 2023. All Rights Reserved.

#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"
#include "ConsoleX3BPLibrary.generated.h"

/* 
*	Function library class.
*	Each function in it is expected to be static and represents blueprint node that can be called in any blueprint.
*
*	When declaring function you can define metadata for the node. Key function specifiers will be BlueprintPure and BlueprintCallable.
*	BlueprintPure - means the function does not affect the owning object in any way and thus creates a node without Exec pins.
*	BlueprintCallable - makes a function which can be executed in Blueprints - Thus it has Exec pins.
*	DisplayName - full name of the node, shown when you mouse over the node and in the blueprint drop down menu.
*				Its lets you name the node using characters not allowed in C++ function names.
*	CompactNodeTitle - the word(s) that appear on the node.
*	Keywords -	the list of keywords that helps you to find node when you search for it using Blueprint drop-down menu. 
*				Good example is "Print String" node which you can find also by using keyword "log".
*	Category -	the category your node will be under in the Blueprint drop-down menu.
*
*	For more info on custom blueprint nodes visit documentation:
*	https://wiki.unrealengine.com/Custom_Blueprint_Node_Creation
*/
UCLASS()
class UConsoleX3BPLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_UCLASS_BODY()

	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Execute Sample function", Keywords = "ConsoleX3 sample test testing"), Category = "ConsoleX3Testing")
	static float ConsoleX3SampleFunction(float Param);


	//Wrapper function that copies target string onto the system clipboard.
	UFUNCTION(BlueprintCallable, Category = Copy)
	static void CopyClipboard(FString target);


	//Spawns a C++ actor
	UFUNCTION()
	AActor* SpawnActorCpp(UClass* SpawnClass);


	
	//Spawns a blueprint Actor
	UFUNCTION(BlueprintCallable, Category= "ConsoleX3Utils")
	static AActor* SpawnActorBp(UObject* WorldContext, UClass* TargetClass);


	/** Checks if the given class is a child of the target class.
	 *@param IsChildOf: The class we want to check is a child of the target class.
	 *@param TargetClass: The class we want to check the child class against.
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="ConsoleX3Utils")
	bool IsChildOfBp (UClass* IsChildOf, UClass* TargetClass);


	//Sets the net cull distance of an actor dynamically.
	UFUNCTION(BlueprintCallable, Category="ConsoleX3Utils")
	static void SetNetCullBp(AActor* TargetActor);


	//Compare strings substring
	UFUNCTION(BlueprintCallable, Category="X3 Utils")
	static int CountMatchingChars(const FString& StringA, const FString& StringB);


	// Sorts an array of FStrings by string length from longest to shortest
	UFUNCTION(BlueprintCallable, Category="X3 utils")
	static TArray<FString> SortStringsByLength(const TArray<FString>& InputStrings);
	
};
