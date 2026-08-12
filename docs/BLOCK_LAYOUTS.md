# Block Layouts

All block layouts assume a 300m x 300m playable area.

Scale:

```text
1m = 100uu
300m = 30000uu
Block extents: X -15000..15000, Y -15000..15000
```

The first MVP map can contain one mixed block, but these four layout types define reusable district styles for expansion.

## Shared Measurements

| Element | Width/Size | Notes |
| --- | ---: | --- |
| Wide avenue road | 2200-2800uu | 22-28m road surface |
| Avenue sidewalk | 400-700uu each side | enough for props and player |
| Hutong alley | 600-900uu | camera must remain comfortable |
| Commercial side street | 1000-1600uu | room for shopfronts |
| Plaza | 5000-8000uu | open landmark area |
| Apartment tower footprint | 1800x2400uu to 3500x4500uu | box prototype |
| Hutong building height | 400-1200uu | 1-2 floors implied |
| Commercial building height | 800-2400uu | 1-4 floors implied |
| Apartment tower height | 6000-12000uu | 15-30 floors implied |

## Type 1: Hutong Block

Purpose:

Create a low, dense, older-feeling area with narrow passages and gray-brick edges.

Road layout:

- one main alley crossing the block
- one secondary alley offset from the center
- optional small pocket opening

Dimensions:

```text
Main alley width: 800uu
Secondary alley width: 600uu
Building setback: 0-150uu
Low building depth: 800-1800uu
```

Building rules:

- height: 400-1200uu
- density: high street edge coverage
- footprints: irregular boxes
- material: gray brick, muted concrete

Small props:

- sparse trees
- wall signs
- small shop signs
- bicycles near entrances
- utility boxes
- benches only in small pocket spaces

Player experience:

- tighter camera
- strong contrast after leaving the wide avenue
- frequent turns and short sightlines

Avoid:

- alleys below 600uu wide
- long identical wall corridors
- ornate historic palace look

## Type 2: Avenue Block

Purpose:

Create the metropolitan Beijing-like scale: wide road, tall buildings, repeated trees, and strong sightlines.

Road layout:

- one straight road through the block
- optional crosswalks at edges
- sidewalk on both sides

Dimensions:

```text
Road width: 2400uu
Sidewalk width: 600uu
Building setback: 500-1500uu
Tree offset from curb: 250-400uu
```

Building rules:

- height: 6000-12000uu
- density: medium
- footprints: large slabs or towers
- group towers into apartment compound clusters

Small props:

- regular street trees
- street lights
- bus stop placeholder optional
- benches near building setbacks
- subway entrance if adjacent to plaza

Player experience:

- open visibility
- easy navigation
- strong landmark silhouettes

Avoid:

- no sidewalks
- every tower identical height
- props blocking the main walking path

## Type 3: Plaza Block

Purpose:

Provide a landmark, orientation space, and comfortable save/load test area.

Road layout:

- plaza attached to avenue or commercial street
- pedestrian-first open surface
- subway entrance at one corner

Dimensions:

```text
Plaza size: 6000x6000uu
Edge walkway: 600-1000uu
Subway entrance footprint: 1000x1800uu
Bench spacing: 1800-3000uu
```

Building rules:

- height around plaza: 1200-6000uu
- density: medium
- keep plaza center mostly open

Small props:

- benches around edges
- trees or planters around edges
- subway sign pylon
- railings near subway stairs
- information board placeholder

Player experience:

- immediate orientation
- visible landmark
- room to test camera and rotation restore

Avoid:

- filling center with props
- making the plaza too large and empty
- hiding the subway entrance behind buildings

## Type 4: Commercial Block

Purpose:

Create human-scale street detail with signs, storefronts, and prop density.

Road layout:

- medium-width street or edge of avenue
- shopfronts face pedestrian path
- can connect avenue to hutong alley

Dimensions:

```text
Street width: 1200-1600uu
Sidewalk width: 400-700uu
Shop depth: 1200-2500uu
Sign height zone: 250-1200uu above ground
```

Building rules:

- height: 800-2400uu
- density: high along street
- footprints: narrow repeated shop modules
- material: concrete, tile, glass, colored sign rectangles

Small props:

- dense signboards
- benches sparse
- bicycles near shop edges
- trash bins
- awnings
- planter boxes

Player experience:

- more visual detail at eye level
- slower wandering
- good place for landmark signs

Avoid:

- real brand names
- neon-only visual language
- signs so dense that routes become unreadable

## Recommended v0.1 Mixed Block

Use one map that borrows from all four types.

Coordinate plan:

```text
Wide avenue:
  X axis, Y = 0
  road from X -15000 to +15000
  road width 2400uu

Hutong alley A:
  vertical route at X = -6500
  from Y -15000 to +15000
  width 800uu

Hutong alley B:
  vertical route at X = +4500
  from Y -7000 to +15000
  width 700uu

Plaza:
  center at X = +8500, Y = -7500
  size 6000x6000uu

Subway entrance:
  X = +6000, Y = -4200
  facing avenue/plaza

Commercial street:
  south side of avenue, X -15000..-1000
  storefronts facing sidewalk

Apartment compound:
  north-west quadrant
  4-6 tall boxes

Hutong zone:
  north-east and alley edges
  low gray boxes
```

Default PlayerStart:

```text
Location: X = +7000, Y = -9000, Z = safe floor height
Facing: toward avenue/subway entrance
```

## Density Targets

v0.1:

- 10-20 building boxes
- 1 subway entrance
- 1 plaza
- 20-40 trees if PCG is enabled
- 10-20 street lights
- 6-12 benches
- 10-25 sign rectangles

v0.2:

- 30-60 building modules
- 40-80 signs
- 40-80 trees
- more facade variation
- more alley details

