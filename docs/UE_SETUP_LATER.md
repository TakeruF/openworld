# UE Setup Later

This document is for the point when Unreal Engine 5 becomes available.

Current repository status:

- UE is not installed in the current environment.
- `Source/OpenWorld/` is a draft implementation.
- No UnrealBuildTool build has been run.
- No Unreal Editor validation has been performed.

## Recommended Engine Version

Use Unreal Engine 5.3 or newer if possible. UE 5.4/5.5/5.6 should also be fine, but project file version strings and template paths may differ.

## Create the Real UE Project

1. Install Unreal Engine 5 through Epic Games Launcher or source build.
2. Launch Unreal Editor.
3. Create a new project:
   - Category: `Games`
   - Template: `Third Person`
   - Project type: `C++`
   - Target platform: `Desktop`
   - Quality preset: `Maximum`
   - Starter Content: optional
4. Name the project. Recommended:
   - `OpenWorld`, if keeping the current module name.
   - Or a generic final name such as `ChineseCity`, `CityExperience`, or `CityExplorer`.
   - Avoid `BeijingExplorer` as the top-level module unless this is only a throwaway prototype.
5. Open the project once and let UE generate baseline files.
6. Close the Editor before copying code.

## Migration Option A: Keep Module Name `OpenWorld`

Use this if the final project is also named `OpenWorld`.

1. Copy the current `Source/OpenWorld/Public/Save` folder into the real project.
2. Copy the current `Source/OpenWorld/Public/Systems` folder into the real project.
3. Copy the current `Source/OpenWorld/Public/Player` folder into the real project.
4. Copy the current `Source/OpenWorld/Public/Game` folder into the real project.
5. Copy matching `Private` folders.
6. Compare `OpenWorld.Build.cs` with the real project's generated Build.cs.
7. Ensure dependencies include:
   - `Core`
   - `CoreUObject`
   - `Engine`
   - `InputCore`
8. Add or merge `Config/DefaultEngine.ini` GameMode settings.
9. Regenerate project files.
10. Build the Editor target.

## Migration Option B: Rename Module to Final Project Name

Use this if the real project is named `ChineseCity`, `CityExperience`, `CityExplorer`, or anything other than `OpenWorld`.

1. Copy the class files, not the whole `Source/OpenWorld` module.
2. Replace API macros:
   - `OPENWORLD_API` -> `BEIJINGEXPLORER_API` or the real module API macro.
3. Update include paths if the folder layout changes.
4. Update class/file names only if desired. It is fine to keep class names like `UExplorationSaveSubsystem`.
5. Add dependencies to the real module Build.cs:
   - `Core`
   - `CoreUObject`
   - `Engine`
   - `InputCore`
6. Set the GameMode in Project Settings or config.

## Set GameMode in Editor

Preferred production setup:

1. Create `BP_ExplorerGameMode` from `AExplorerGameMode`.
2. Create or use the template character:
   - `BP_ThirdPersonCharacter`
3. Create `BP_ExplorerPlayerController` from `AExplorerPlayerController`, or use the C++ class directly.
4. In `BP_ExplorerGameMode`:
   - Default Pawn Class: `BP_ThirdPersonCharacter`
   - Player Controller Class: `BP_ExplorerPlayerController`
5. Project Settings > Maps & Modes:
   - Default GameMode: `BP_ExplorerGameMode`
6. Per map, verify World Settings does not override the GameMode unexpectedly.

## Verify Save/Load

1. Open the main test map.
2. Press Play.
3. Move away from PlayerStart.
4. Press F5.
5. Confirm on-screen message: `Saved player location.`
6. Move somewhere else.
7. Press F9.
8. Confirm on-screen message: `Loaded player location.`
9. Stop PIE.
10. Press Play again.
11. Confirm the player moves to the saved location after 0.2 seconds.

## Common Build Errors

### `OPENWORLD_API` is undefined

Cause:

The files were copied into a project whose module is not named `OpenWorld`.

Fix:

Replace `OPENWORLD_API` with the real module API macro, for example:

```cpp
CITYEXPERIENCE_API
```

### Cannot open include file for `Systems/ExplorationSaveSubsystem.h`

Cause:

The folder structure does not match the include paths.

Fix:

Either preserve:

```text
Source/<ModuleName>/Public/Systems/ExplorationSaveSubsystem.h
```

or update the include lines to match the real path.

### `EKeys` is undeclared

Cause:

Missing InputCore include or dependency.

Fix:

In `.cpp`, include:

```cpp
#include "InputCoreTypes.h"
```

In Build.cs, include:

```csharp
"InputCore"
```

### Default Pawn does not spawn

Cause:

The GameMode does not know which pawn to use, or the Third Person template path differs.

Fix:

Set `Default Pawn Class` in `BP_ExplorerGameMode` manually. Do not rely on the hardcoded template asset path if the project template differs.

### F5/F9 do nothing

Possible causes:

- The active PlayerController is not `AExplorerPlayerController`.
- A Blueprint GameMode overrides the PlayerController class.
- Enhanced Input or UI focus is consuming the key.
- PIE window is not focused.

Fix:

Check Maps & Modes and World Settings. Confirm the possessed controller class at runtime.

### Player restores too early and falls

Cause:

The pawn restores before the world, floor, or streamed content is ready.

Fix:

Increase startup delay from `0.2f` to `0.5f` or `1.0f`, or defer restore until level streaming/PCG generation completes.

### Loading a different map opens map but does not restore

Cause:

The new map uses a different controller or GameMode, or startup restore is not running after map load.

Fix:

Ensure all playable maps use `AExplorerPlayerController` or its Blueprint child.

## Recommended First UE Session

Do this before touching city generation:

1. Compile the code.
2. Create `BP_ExplorerGameMode`.
3. Assign Third Person Character.
4. Make a blank test map with a floor and PlayerStart.
5. Verify F5/F9.
6. Verify restart restore.
7. Commit the known-good save/load baseline.
