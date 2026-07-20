# City Design Guide

## Target Feel

The city should read as Beijing-inspired, not as a precise replica.

This is the first city style guide, not the entire project's identity. Shared systems should remain city-neutral so Shanghai, Shenzhen, Chengdu, and other Chinese city profiles can be added later.

Core impressions:

- broad avenues with strong perspective lines
- large apartment blocks and compounds
- narrower hutong-style alleys
- gray brick walls and low courtyard-like masses
- subway entrances with clear signage
- local shops with dense signboards
- plane-tree or scholar-tree style street planting
- public square space with hard paving
- red, white, green, gray, concrete, and muted metal accents

Avoid making everything one color. Beijing-inspired does not mean all red or all gray. The city needs contrast between concrete towers, gray brick alleys, shop signs, tree canopies, road asphalt, and subway signage.

## 300m x 300m MVP Block

Scale:

```text
300m x 300m
Unreal units: 30000uu x 30000uu
Assumption: 1m = 100uu
```

Recommended coordinate layout:

```text
Block center: X=0, Y=0
Block extent: -15000..15000 on X and Y
```

Layout idea:

```text
North

Y +15000
  -------------------------------------------------
  | Apartment compound       | Hutong homes       |
  | tall box buildings       | low gray boxes     |
  |                          |                    |
  |---------- alley A ----------------------------|
  |                                               |
  | Wide east-west avenue with sidewalks          |
  | subway entrance near plaza                    |
  |                                               |
  |---------- alley B ----------------------------|
  |                          |                    |
  | Shopping street          | Public square      |
  | shopfront boxes/signs    | open paved area    |
  -------------------------------------------------
Y -15000

X -15000                                      X +15000
```

Recommended elements:

- Avenue:
  - east-west through center
  - 24m road width
  - 5m sidewalks on each side
- Hutong alley A:
  - north-south or east-west secondary route
  - 6m to 8m width
  - low walls and small shop doors
- Hutong alley B:
  - offset from alley A
  - tighter sightline
  - more gray brick
- Square:
  - 60m x 60m
  - placed near the subway entrance
  - benches and trees around edges
- Subway entrance:
  - at avenue + square corner
  - stair box, canopy, sign pylon
- Apartment compound:
  - 4 to 8 placeholder towers
  - 12 to 30 floors implied by height
  - perimeter wall or gate
- Shopping street:
  - 1 to 3 floor boxes
  - high sign density
  - awnings and storefront colors

## Wide Avenue

Purpose:

Make the city feel metropolitan.

Prototype dimensions:

```text
Road width: 2400uu
Sidewalk width: 500uu each side
Lane markings: optional in v0.1
Tree spacing: 1000uu to 1200uu
Street light spacing: 1800uu to 2400uu
```

Visual recipe:

- asphalt strip
- concrete sidewalks
- tall buildings pulled back from the sidewalk
- median optional
- repeated trees create depth
- larger signs or road boards at intersections

## Hutong-Style Alleys

Purpose:

Add contrast against the wide avenue.

Prototype dimensions:

```text
Alley width: 600uu to 800uu
Building height: 400uu to 1200uu
Wall material: gray brick
Prop density: medium
```

Visual recipe:

- low gray brick walls
- small doors and gates
- occasional red lantern or red sign accent
- small shop windows
- AC units, pipes, cables, boxes later
- uneven rhythm, not a perfect grid

Do not make alleys too narrow for the player capsule. Test turning, camera collision, and visibility.

## Apartment Compounds

Purpose:

Suggest Beijing residential density.

Prototype dimensions:

```text
Tower footprint: 1800uu x 2400uu to 3000uu x 4000uu
Tower height: 6000uu to 12000uu
Spacing between towers: 2500uu to 5000uu
```

Visual recipe:

- repeated tall slab buildings
- beige, gray, off-white concrete
- darker window grid material
- perimeter wall or low fence
- gate facing avenue
- small courtyard space between towers

v0.1 towers can be simple boxes. v0.2 can add window-grid materials.

## Subway Entrance

Purpose:

Give the block an instantly recognizable urban landmark.

Core pieces:

- stair opening descending below grade
- canopy or rectangular roof
- sign pylon
- red/blue/white line sign styling
- railings
- small map board or ad board

Placement:

- near the avenue
- beside the square
- visible from PlayerStart

Prototype dimensions:

```text
Entrance footprint: 1000uu x 1800uu
Canopy height: 250uu to 400uu
Sign height: 300uu to 600uu
```

## Shopping Street

Purpose:

Make walking feel rewarding at human scale.

Visual recipe:

- 1 to 3 floor buildings
- dense signboards
- storefront awnings
- red, yellow, green, white, and black accents
- shop shutters and glass planes
- small tables, crates, vending props later

Signboard guidance:

- Use simple fictional text or abstract shapes at first.
- Avoid real trademarks.
- Use vertical and horizontal signs.
- Put signs at eye level and above first floor.

## Public Square

Purpose:

Provide orientation, breathing room, and a save/load test landmark.

Prototype dimensions:

```text
Square size: 6000uu x 6000uu
Paving material: stone/concrete tiles
Tree edge: optional
Benches: around perimeter
```

Visual recipe:

- open paved area
- benches at edges
- subway entrance at one corner
- low planter boxes
- simple sculpture or monument placeholder optional

## Initial PlayerStart

Recommended location:

```text
Near square edge, facing the avenue.
```

Reason:

The player immediately sees:

- open space
- subway entrance
- wide road
- buildings
- a route into alleys

## v0.1 Asset Philosophy

Use boxes first.

Minimum materials:

```text
M_Road_Asphalt
M_Sidewalk_Concrete
M_Plaza_Stone
M_Building_Concrete
M_Building_GrayBrick
M_Sign_Red
M_Subway_White
```

Minimum meshes:

```text
Cube
Plane
Cylinder optional
Stairs placeholder
```

Make the block readable before making it beautiful.
