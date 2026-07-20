# UE Setup

Current repository status:

- The `OpenWorldEditor` target **compiles cleanly** against UE 5.8 on macOS (Apple Silicon).
- The Unreal Editor **launches and reaches `Engine is initialized`** with this project.
- `Content/` exists but is empty. There are no maps, so nothing is playable yet and save/load is unverified.
- `AExplorerGameMode` logs one expected error at startup until Third Person content is added — see [Default Pawn does not spawn](#default-pawn-does-not-spawn).
- UE 5.8's Third Person template has been inspected. See [UE 5.8 Third Person Template Facts](#ue-58-third-person-template-facts).

## Development Environment

The reference machine for this project:

| Component | Version | Notes |
| --- | --- | --- |
| Unreal Engine | 5.8 | Launcher install at `/Users/Shared/Epic Games/UE_5.8` |
| macOS | 26.5.1 | Apple M5, 32GB RAM |
| Xcode | 26.2 | Required toolchain for UE on macOS |
| git-lfs | 3.7.1 | For binary assets once `Content/` exists |

`OpenWorld.uproject` sets `"EngineAssociation": "5.8"`. Change this string if you build against a different engine version.

### macOS Toolchain Checks

UE will not compile on macOS unless Xcode is selected and its license is accepted. Verify before building:

```bash
xcode-select -p                 # expect /Applications/Xcode.app/Contents/Developer
xcodebuild -version             # errors or prompts here mean the license is not accepted
```

Only if those fail:

```bash
sudo xcode-select -s /Applications/Xcode.app/Contents/Developer
sudo xcodebuild -license accept
```

### Metal Toolchain (Xcode 26 and newer)

Xcode 26 no longer bundles the Metal toolchain. It ships as a separate downloadable component, and **a passing `xcodebuild -version` does not imply it is present**. Install it:

```bash
xcodebuild -downloadComponent MetalToolchain
```

Without it, the C++ code still compiles normally — the failure happens later, at Editor startup. `MetalRHI` loads, then the Editor shows a modal dialog and exits:

```text
Xcode Metal Compiler error: error: cannot execute tool 'metal'
      due to missing Metal Toolchain; use: xcodebuild -downloadComponent MetalToolchain
LogMac: FPlatformMisc::RequestExit(1)
```

If the dialog is not visible (launched from a headless or sandboxed shell), the process simply appears to hang at roughly 3MB RSS and near-zero CPU. That hang is the dialog, not a deadlock.

Confirm the engine install finished before creating a project. A partial Launcher download leaves a `.egstore` folder with no `Engine/` directory, which looks installed but is not:

```bash
ls "/Users/Shared/Epic Games/UE_5.8/Engine/Binaries/Mac/UnrealEditor.app"
```

A complete UE 5.8 install is roughly 80-120GB.

## Create the Real UE Project

1. Launch Unreal Editor.
2. Create a new project:
   - Category: `Games`
   - Template: `Third Person`
   - Project type: `C++`
   - Target platform: `Desktop`
   - Quality preset: `Maximum`
   - Starter Content: optional
3. Name the project. Recommended:
   - `OpenWorld`, if keeping the current module name.
   - Or a generic final name such as `ChineseCity`, `CityExperience`, or `CityExplorer`.
   - Avoid `BeijingExplorer` as the top-level module unless this is only a throwaway prototype.
4. Open the project once and let UE generate baseline files.
5. Close the Editor before copying code.

## UE 5.8 Third Person Template Facts

Verified against the installed engine. These differ from older UE versions and from earlier drafts of this document.

| Item | UE 5.8 value |
| --- | --- |
| Default map | `/Game/ThirdPerson/Lvl_ThirdPerson` (not `ThirdPersonMap`) |
| Character BP | `/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter` |
| GameMode BP | `/Game/ThirdPerson/Blueprints/BP_ThirdPersonGameMode` |
| PlayerController BP | `/Game/ThirdPerson/Blueprints/BP_ThirdPersonPlayerController` |

The template also ships three gameplay variants — `Variant_Combat`, `Variant_Platforming`, `Variant_SideScrolling` — with AI, StateTree, and UMG content. These are not needed by this project.

### Build.cs Dependency Warning

The 5.8 template module declares far more dependencies than this project's `OpenWorld.Build.cs`:

```csharp
"Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput",
"AIModule", "StateTreeModule", "GameplayStateTreeModule", "UMG", "Slate"
```

If you create a Third Person C++ project and then overwrite its `Build.cs` with this repository's version, **the template's variant source files will fail to compile** on the missing modules.

Choose one:

- Delete the `Variant_*` source folders and their content, then use the lean dependency list. Preferred, since this project does not use combat, platforming, or side-scrolling.
- Or keep the variants and merge the template's full dependency list plus its `PublicIncludePaths` entries.

`BP_ThirdPersonCharacter` is parented to the template's C++ character class, which UE renames to match your project name at creation time. Keep that class if you keep the Blueprint.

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
   - `EnhancedInput`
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
   - `EnhancedInput`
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

### Target modifies properties of the shared build environment

Symptom, before any compilation starts:

```text
OpenWorldEditor modifies the values of properties: [ bStrictConformanceMode: False != True, ... ].
This is not allowed, as OpenWorldEditor has build products in common with UnrealEditor.
```

Cause:

`DefaultBuildSettings = BuildSettingsVersion.V2` in the Target files. Launcher-installed engines use a shared build environment, so a Target may not override settings the engine binaries were compiled with. V2 is far older than UE 5.8's defaults, so it changes several.

Fix:

In both `OpenWorld.Target.cs` and `OpenWorldEditor.Target.cs`:

```csharp
DefaultBuildSettings = BuildSettingsVersion.V7;
IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_8;
```

This also moves the module to C++20, which the current code compiles under cleanly.

### Where to find the Editor log

The Editor writes to the user log directory, **not** `Saved/Logs/`, which may not exist at all after a startup failure:

```bash
~/Library/Logs/Unreal Engine/OpenWorldEditor/OpenWorld.log
```

Check here first when the Editor exits without a visible error.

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

`AExplorerGameMode` hardcodes the template pawn path:

```cpp
TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter")
```

This path is **correct for the UE 5.8 `TP_ThirdPerson` template**, verified against the installed engine at
`Templates/TP_ThirdPerson/Content/ThirdPerson/Blueprints/BP_ThirdPersonCharacter.uasset`.

Cause, if the pawn still does not spawn:

`FClassFinder` failures are swallowed by the `Succeeded()` guard, so a wrong path produces no error and no pawn — only an empty view at Play. This happens if the project was made from a different template, or the Blueprint was moved.

Fix:

Set `Default Pawn Class` in `BP_ExplorerGameMode` explicitly. Relying on the hardcoded path couples this project to one template layout.

### F5/F9 do nothing

`AExplorerPlayerController` binds F5/F9 with the legacy `InputComponent->BindKey()` API. This still works under Enhanced Input, because `UEnhancedInputComponent` derives from `UInputComponent` — the bindings do not need rewriting.

The most likely cause on UE 5.8: the template's own `BP_ThirdPersonGameMode` sets

```text
PlayerControllerClass = /Game/ThirdPerson/Blueprints/BP_ThirdPersonPlayerController
```

UE 5.8 ships a Blueprint PlayerController in the Third Person template, which older UE versions did not. If that GameMode stays active, `AExplorerPlayerController` never possesses the player and F5/F9 are dead. Use `BP_ExplorerGameMode` instead, or reparent.

Possible causes:

- The active PlayerController is not `AExplorerPlayerController`.
- A Blueprint GameMode overrides the PlayerController class.
- An Enhanced Input mapping or UI focus is consuming the key first.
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
