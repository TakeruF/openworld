# Milestones

This project is currently in a pre-Unreal planning phase. The milestone plan keeps useful work moving before UE is installed, then narrows quickly once the Editor is available.

## Phase 0: Before UE Is Installed

Can be completed now:

- MVP spec.
- Architecture plan.
- UE setup and migration plan.
- City design guide.
- Art direction.
- Asset list.
- Block layout plan.
- PCG placement rules.
- Codex/Claude prompt templates.
- Save/load C++ draft for later migration.

Done conditions:

- README states UE code is uncompiled and unverified.
- Documentation explains v0.1/v0.2/v0.3.
- Save/load draft files are clearly treated as drafts.
- City block dimensions and layout are documented.
- Asset priorities are clear enough to implement without re-planning.

## Phase 1: Immediately After UE Is Installed

Goal:

Create a clean UE5 Third Person C++ baseline and verify the template before adding city work.

Tasks:

1. Install UE5.
2. Create Third Person C++ project.
3. Compile untouched template project.
4. Open template map.
5. Confirm third-person movement works.
6. Commit clean template baseline.

Done conditions:

- Editor opens successfully.
- C++ template compiles.
- Player can move in PIE.
- No project-specific code has been migrated yet.

## Phase 2: Save/Load Migration

Goal:

Move the existing save/load draft into the real UE project.

Tasks:

1. Copy SaveGame class.
2. Copy SaveSubsystem class.
3. Copy PlayerController class.
4. Copy GameMode class.
5. Fix module API macro.
6. Fix include paths.
7. Set GameMode and PlayerController.
8. Compile.
9. Test F5 save.
10. Test F9 load.
11. Test startup restore after 0.2 seconds.

Done conditions:

- F5 saves `MapName`, `PlayerLocation`, and `PlayerRotation`.
- F9 restores location and rotation.
- Restarting PIE restores after delay.
- No-save case does not crash.
- Different-map save either opens the map or is intentionally deferred with a documented note.

## Phase 3: v0.1 City Block

Goal:

Build the first playable 300m x 300m Beijing-inspired block.

Tasks:

1. Create `L_MVP_Block01`.
2. Add 300m x 300m ground.
3. Add one wide avenue.
4. Add two hutong-style alleys.
5. Add one plaza.
6. Add one subway entrance placeholder.
7. Add box buildings:
   - tall apartment blocks
   - low hutong blocks
   - commercial blocks
8. Add minimal materials.
9. Place PlayerStart near plaza.
10. Verify walking, collision, and camera.
11. Re-test F5/F9.

Done conditions:

- The level reads as a city block from the first viewport.
- Player can walk through the avenue, alleys, plaza, and subway entrance area.
- Buildings are placeholders but scaled plausibly.
- Save/load still works inside the block.
- No PCG is required yet unless time permits.

## Phase 4: v0.1 PCG Props

Goal:

Add simple repeatable roadside life without expanding scope.

Tasks:

1. Enable PCG plugin.
2. Create `BP_RoadSpline`.
3. Add avenue spline.
4. Add alley splines if useful.
5. Create PCG graph for trees.
6. Add street lights.
7. Add benches.
8. Add exclusion around subway entrance and intersections.
9. Verify performance and readability.

Done conditions:

- Trees, street lights, and benches appear along intended paths.
- Props do not block movement.
- District differences are visible at least between avenue and plaza.
- Save/load remains unaffected by generated props.

## Phase 5: v0.2 Place-Making

Goal:

Make the block feel more Beijing-inspired and less like a gray box test.

Tasks:

1. Add storefront signboards.
2. Add gray-brick hutong materials.
3. Add apartment window grid materials.
4. Improve subway entrance.
5. Add railings, bollards, trash bins, and bicycles.
6. Add plaza edge detail.
7. Add simple debug UI for save/load.
8. Add ambient audio placeholders.

Done conditions:

- The block has distinct avenue, hutong, commercial, plaza, and apartment areas.
- Player can identify landmarks for orientation.
- Storefronts and subway entrance are readable.
- No real brand names are used.
- Save/load test UI or messages are clear.

## Phase 6: v0.3 Expansion Prep

Goal:

Prepare the project to grow beyond one block.

Tasks:

1. Split content into reusable block actors or sublevels.
2. Create district style data assets.
3. Evaluate World Partition versus sublevels.
4. Add one adjacent block.
5. Convert some hand-placed props to PCG.
6. Add save versioning notes or migration path.
7. Add performance sanity checks.

Done conditions:

- One adjacent block connects naturally to v0.1 block.
- District style settings are reusable.
- Save/load works after moving between block areas.
- Expansion path is documented before adding many more assets.

## Release Labels

Suggested tags:

```text
planning-docs
ue-template-baseline
save-load-v0.1
city-block-v0.1
pcg-props-v0.1
place-making-v0.2
expansion-prep-v0.3
```

