# Architecture

## Overview

The MVP architecture separates stable gameplay systems from iteration-heavy city content.

C++ owns:

- save data format
- save/load behavior
- startup restore timing
- player controller debug bindings
- base game mode defaults

Blueprint owns:

- third-person character tuning
- city block layout
- prototype buildings
- subway entrance actor
- road spline actors
- PCG graphs
- art swaps and visual iteration
- debug widgets

## Core Runtime Flow

Startup:

1. Map loads.
2. GameMode spawns default pawn.
3. PlayerController begins play.
4. PlayerController starts a 0.2 second timer.
5. Timer calls save subsystem.
6. Save subsystem checks whether a save exists.
7. If valid save exists for current map, pawn location and rotation are restored.
8. If save belongs to another map, the saved map is opened.

Manual save:

1. Player presses F5.
2. PlayerController calls `UExplorationSaveSubsystem::SavePlayer`.
3. Subsystem reads pawn location and rotation.
4. Subsystem reads current map name.
5. Subsystem writes `UOpenWorldSaveGame` to slot `PlayerProgress`.

Manual load:

1. Player presses F9.
2. PlayerController calls `UExplorationSaveSubsystem::LoadPlayer`.
3. Subsystem loads slot `PlayerProgress`.
4. If map matches, pawn is teleported to saved transform.
5. If map differs, saved map is opened.

## C++ Responsibilities

### `UOpenWorldSaveGame`

Persistent data container.

Current fields:

- `SaveVersion`
- `MapName`
- `PlayerLocation`
- `PlayerRotation`
- `bHasValidSave`

Future fields:

- district id
- checkpoint id
- time of day
- weather preset
- save timestamp
- player settings
- visited areas
- PCG seed if city generation needs deterministic restore

### `UExplorationSaveSubsystem`

Save/load service owned by GameInstance.

Responsibilities:

- create save objects
- write save slots
- read save slots
- validate save data
- restore pawn transform
- open saved map if needed
- print debug feedback during MVP

Non-responsibilities:

- city generation
- UI layout
- input mapping beyond calls from PlayerController
- long-term save migration UI

### `AExplorerPlayerController`

Player-facing runtime control point.

Responsibilities:

- bind F5 to save
- bind F9 to load
- perform startup delayed restore
- call subsystem rather than owning save logic

Future changes:

- move F5/F9 to Enhanced Input actions if the project standardizes on Enhanced Input
- expose debug save/load to a UI widget
- add developer-only guards for debug keys

### `AExplorerGameMode`

Base gameplay mode.

Responsibilities:

- set default PlayerController class
- optionally point to the template Third Person pawn if it exists

Preferred final setup:

- Create `BP_ExplorerGameMode`.
- Set Default Pawn Class in Blueprint.
- Keep C++ GameMode thin.

## Blueprint Responsibilities

### `BP_ExplorerCharacter`

Based on UE Third Person Character.

Responsibilities:

- movement speed
- camera distance
- character mesh
- animation Blueprint
- footstep hooks later

Recommended early tuning:

- walk/run speed should feel like exploration, not action combat
- camera should show enough street context
- collision capsule should fit alley widths

### `BP_PrototypeCityBlock`

Editor-only or runtime prototype block actor.

Responsibilities:

- place floor, roads, alleys, plaza, and placeholder buildings
- expose dimensions for 300m x 300m layout
- help quickly rebuild block layout

Eventually this may be replaced by hand-authored sublevels plus PCG.

### `BP_RoadSpline`

Reusable city layout primitive.

Responsibilities:

- define road centerline
- expose road width and sidewalk width
- provide spline input for PCG
- identify district style

### PCG Graphs

PCG should begin as decoration, not as the authority for the whole city.

Initial PCG:

- trees along road splines
- street lights along road splines
- benches near square and sidewalks

Later PCG:

- storefront props
- signboards
- building massing
- parked bikes
- bollards
- trash bins
- wall-mounted details

## Save System Design Rules

Save durable player state:

- map name
- player location
- player rotation

Do not save:

- transient PCG instances
- spawned decoration actors if deterministic
- loaded level streaming state unless needed later
- camera manager internals

Save slot:

```text
PlayerProgress
```

MVP save method:

```text
UGameplayStatics::SaveGameToSlot
UGameplayStatics::LoadGameFromSlot
```

Possible future upgrade:

- async save
- multiple slots
- autosave
- save migration by `SaveVersion`

## PCG Architecture Direction

Use spline-led PCG.

Core inputs:

- road spline
- district style data asset
- exclusion volumes
- plaza volumes
- building lot volumes

Recommended PCG graph split:

```text
PCG_RoadsideProps
PCG_StreetTrees
PCG_Benches
PCG_BuildingPlaceholders
PCG_Signboards
PCG_HutongDetails
```

Keep data in DataAssets:

```text
DA_DistrictStyle_Hutong
DA_DistrictStyle_Avenue
DA_DistrictStyle_Commercial
DA_DistrictStyle_Plaza
```

Each style can define:

- road width
- tree spacing
- light spacing
- building height range
- facade material set
- sign density
- prop density

## World Partition Direction

Do not start with World Partition complexity in v0.1 unless the template creates it by default.

Recommended path:

v0.1:

- one small map
- one block
- no streaming requirement

v0.2:

- one persistent map
- organized city block actors
- PCG volumes

v0.3:

- evaluate World Partition or sublevels
- split city into block cells
- confirm save restore works after streaming

Save/load with World Partition:

- keep saving world-space `PlayerLocation` and `PlayerRotation`
- restore after relevant cells are loaded
- add a loading hold or temporary floor if needed
- consider saving `DistrictId` or `CellId` for debugging and future UI

