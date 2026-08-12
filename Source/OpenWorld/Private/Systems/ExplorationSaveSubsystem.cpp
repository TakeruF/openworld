#include "Systems/ExplorationSaveSubsystem.h"

#include "Engine/Engine.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"
#include "Save/OpenWorldSaveGame.h"

FName UExplorationSaveSubsystem::GetCurrentMapName(const UWorld* World) const
{
	if (!World)
	{
		return NAME_None;
	}

	return FName(*UGameplayStatics::GetCurrentLevelName(World, true));
}

bool UExplorationSaveSubsystem::HasSavedGame() const
{
	return UGameplayStatics::DoesSaveGameExist(SlotName, UserIndex);
}

bool UExplorationSaveSubsystem::SavePlayer(APlayerController* PlayerController)
{
	if (!PlayerController || !PlayerController->GetPawn())
	{
		PrintDebugMessage(TEXT("Save failed: player pawn is not ready."), FColor::Red);
		return false;
	}

	UOpenWorldSaveGame* SaveGame = Cast<UOpenWorldSaveGame>(
		UGameplayStatics::CreateSaveGameObject(UOpenWorldSaveGame::StaticClass()));

	if (!SaveGame)
	{
		PrintDebugMessage(TEXT("Save failed: could not create save object."), FColor::Red);
		return false;
	}

	const APawn* Pawn = PlayerController->GetPawn();
	SaveGame->MapName = GetCurrentMapName(PlayerController->GetWorld());
	SaveGame->PlayerLocation = Pawn->GetActorLocation();
	SaveGame->PlayerRotation = Pawn->GetActorRotation();
	SaveGame->bHasValidSave = true;

	const bool bSaved = UGameplayStatics::SaveGameToSlot(SaveGame, SlotName, UserIndex);
	PrintDebugMessage(bSaved ? TEXT("Saved player location.") : TEXT("Save failed."), bSaved ? FColor::Green : FColor::Red);
	return bSaved;
}

bool UExplorationSaveSubsystem::LoadPlayer(APlayerController* PlayerController)
{
	if (!PlayerController)
	{
		PrintDebugMessage(TEXT("Load failed: player controller is not ready."), FColor::Red);
		return false;
	}

	if (!HasSavedGame())
	{
		PrintDebugMessage(TEXT("No saved game found."), FColor::Yellow);
		return false;
	}

	UOpenWorldSaveGame* SaveGame = Cast<UOpenWorldSaveGame>(
		UGameplayStatics::LoadGameFromSlot(SlotName, UserIndex));

	if (!SaveGame || !SaveGame->bHasValidSave)
	{
		PrintDebugMessage(TEXT("Load failed: save data is invalid."), FColor::Red);
		return false;
	}

	UWorld* World = PlayerController->GetWorld();
	const FName CurrentMapName = GetCurrentMapName(World);

	if (!SaveGame->MapName.IsNone() && SaveGame->MapName != CurrentMapName)
	{
		UGameplayStatics::OpenLevel(World, SaveGame->MapName);
		return true;
	}

	return RestorePlayerFromSave(PlayerController, SaveGame);
}

bool UExplorationSaveSubsystem::RestorePlayerFromSave(APlayerController* PlayerController, const UOpenWorldSaveGame* Save) const
{
	if (!PlayerController || !Save)
	{
		return false;
	}

	APawn* Pawn = PlayerController->GetPawn();
	if (!Pawn)
	{
		PrintDebugMessage(TEXT("Load failed: player pawn is not ready."), FColor::Red);
		return false;
	}

	Pawn->SetActorLocation(Save->PlayerLocation, false, nullptr, ETeleportType::TeleportPhysics);
	Pawn->SetActorRotation(Save->PlayerRotation, ETeleportType::TeleportPhysics);

	PrintDebugMessage(TEXT("Loaded player location."), FColor::Cyan);
	return true;
}

void UExplorationSaveSubsystem::PrintDebugMessage(const FString& Message, const FColor& Color) const
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, Color, Message);
	}
}
