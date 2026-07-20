# Chinese City Explorer MVP Spec

## Goal

Create a non-combat third-person exploration MVP in Unreal Engine 5. The player walks through a compact modern Chinese urban block, saves their last position and facing direction, and resumes from that same state on next launch.

The first implementation target is a Beijing-inspired block. The repository architecture should remain multi-city: Beijing is the first `CityDefinition`, not a hardcoded project identity. Future cities may include Shanghai, Shenzhen, Chengdu, Guangzhou, Xi'an, Chongqing, Wuhan, or other Chinese regions.

The first city does not need to match real Beijing. The target is a believable "Beijing-like" atmosphere: wide roads, apartment compounds, hutong-style alleys, subway entrances, shops, trees, benches, street lights, signboards, and a public square.

## Design Principles

- Start small: build a dense 300m x 300m block before expanding the city.
- Prefer readable prototype geometry over visual polish in v0.1.
- Keep combat, quests, inventory, NPC schedules, vehicles, and dialogue out of the MVP.
- Save stable gameplay state only. Do not save generated city meshes or transient actors.
- Use C++ for durable systems and Blueprint for iteration-heavy city and content work.

## v0.1 Scope

Core traversal and save/load.

Required features:

- UE5 Third Person C++ project.
- Player can walk in third-person view.
- One 300m x 300m prototype city block.
- One wide avenue.
- Two hutong-style alleys.
- One subway entrance.
- One square.
- Box-mesh placeholder buildings.
- SaveGame stores:
  - `PlayerLocation`
  - `PlayerRotation`
  - `MapName`
- F5 saves.
- F9 loads.
- Startup restores the previous location and direction after a 0.2 second delay if save data exists.
- PCG is limited to trees, street lights, and benches, or postponed if the save/load slice is being implemented first.

Out of scope for v0.1:

- Real Beijing GIS data.
- Cesium.
- Combat.
- Quests.
- NPCs.
- Vehicles.
- Streaming city districts.
- Full art pass.
- Advanced PCG building generation.

## v0.2 Scope

Make the prototype block feel like a place.

Required features:

- Improved 300m x 300m city block layout.
- Road, sidewalk, alley, square, and subway entrance materials.
- Beijing-inspired signboards and storefront props.
- Distinct district styles:
  - wide avenue
  - hutong alleys
  - apartment compound
  - shopping street
  - square
- Basic PCG roadside placement:
  - trees
  - street lights
  - benches
  - trash bins or bollards if cheap
- Simple debug UI:
  - save confirmation
  - load confirmation
  - current map name
  - current location

Out of scope for v0.2:

- Large-scale world partition.
- High-fidelity modular building kit.
- Complex procedural building interiors.
- Dynamic traffic.

## v0.3 Scope

Prepare for expansion beyond the first block.

Required features:

- City block split into reusable sublevels or World Partition cells.
- PCG rules organized by district style.
- Building placeholder system upgraded from raw boxes to modular facade presets.
- Optional day/night lighting preset.
- Optional ambient audio:
  - traffic bed
  - pedestrian murmur
  - subway entrance hum
  - shop street ambience
- Save data versioning and migration path.
- One additional adjacent block connected to v0.1 block.

Out of scope for v0.3:

- Full open world.
- Real geographic coordinate persistence.
- Production art.
- Quest system.

## Completion Criteria

The MVP is complete when:

- The project opens in UE5.
- The player can start a level and walk in third-person view.
- The level contains a readable 300m x 300m Beijing-inspired block.
- The block includes:
  - one wide avenue
  - two hutong-style alleys
  - one subway entrance
  - one square
  - placeholder buildings
- Pressing F5 saves the current player location, rotation, and map.
- Pressing F9 restores the saved location and rotation.
- Restarting play restores the previous location and direction after a short delay.
- Save/load behavior is confirmed in PIE and standalone play.

## Acceptance Tests

Manual tests:

1. Start the map from the default PlayerStart.
2. Walk to a different visible location.
3. Rotate the character/camera to a recognizable direction.
4. Press F5.
5. Move elsewhere.
6. Press F9.
7. Confirm the player returns to the saved place and direction.
8. Stop PIE.
9. Start PIE again.
10. Confirm the player restores after 0.2 seconds.

Edge cases:

- F9 with no save file should not crash.
- Saving before a pawn exists should fail gracefully.
- Loading before a pawn exists should fail gracefully or be retried by startup delay.
- Loading a save from a different map should open that map, then restore after that map starts.
