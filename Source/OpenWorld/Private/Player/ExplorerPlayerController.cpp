#include "Player/ExplorerPlayerController.h"

#include "Engine/World.h"
#include "InputCoreTypes.h"
#include "Systems/ExplorationSaveSubsystem.h"
#include "TimerManager.h"

void AExplorerPlayerController::BeginPlay()
{
	Super::BeginPlay();

	FTimerHandle StartupRestoreTimerHandle;
	GetWorldTimerManager().SetTimer(
		StartupRestoreTimerHandle,
		this,
		&AExplorerPlayerController::RestoreFromSaveAfterStartupDelay,
		0.2f,
		false);
}

void AExplorerPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (!InputComponent)
	{
		return;
	}

	InputComponent->BindKey(EKeys::F5, IE_Pressed, this, &AExplorerPlayerController::DebugSave);
	InputComponent->BindKey(EKeys::F9, IE_Pressed, this, &AExplorerPlayerController::DebugLoad);
}

void AExplorerPlayerController::RestoreFromSaveAfterStartupDelay()
{
	if (UExplorationSaveSubsystem* SaveSystem = GetGameInstance()->GetSubsystem<UExplorationSaveSubsystem>())
	{
		if (SaveSystem->HasSavedGame())
		{
			SaveSystem->LoadPlayer(this);
		}
	}
}

void AExplorerPlayerController::DebugSave()
{
	if (UExplorationSaveSubsystem* SaveSystem = GetGameInstance()->GetSubsystem<UExplorationSaveSubsystem>())
	{
		SaveSystem->SavePlayer(this);
	}
}

void AExplorerPlayerController::DebugLoad()
{
	if (UExplorationSaveSubsystem* SaveSystem = GetGameInstance()->GetSubsystem<UExplorationSaveSubsystem>())
	{
		SaveSystem->LoadPlayer(this);
	}
}
