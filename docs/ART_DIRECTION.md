# Art Direction

## Visual Goal

The MVP should feel like a walkable Beijing-inspired city block without claiming to be a faithful reconstruction. The look should combine broad civic scale with dense human-scale details: a wide avenue, gray-brick hutong alleys, apartment compounds, a subway entrance, storefronts, trees, benches, and signs.

Beijing is the first target style, not the only target style. Treat this document as the first city's art profile. Later cities should add their own color, signage, architecture, vegetation, audio, and street-layout profiles without replacing the shared Chinese city exploration principles.

The first playable version can use prototype geometry, but the silhouette and layout should already read clearly.

## Tone

Target mood:

- grounded
- urban
- walkable
- slightly busy but not chaotic
- familiar modern city with older alley texture

Avoid:

- fantasy city styling
- cyberpunk neon dominance
- theme-park Chinatown styling
- overly clean corporate plaza only
- dense combat-arena composition

## Color Palette

Base colors:

- asphalt dark gray
- concrete light gray
- gray brick
- off-white apartment concrete
- muted beige
- faded red accents
- subway sign blue/red/white
- shop sign red, yellow, green, black, and white
- tree canopy green

Use red as an accent, not the whole palette.

Recommended proportions:

- 45% gray/concrete/asphalt
- 20% off-white/beige building surfaces
- 15% green vegetation
- 10% signage colors
- 10% metal, glass, shadow, and detail colors

Avoid:

- all-red streets
- all-gray blocks with no sign or vegetation contrast
- saturated neon everywhere
- single-hue beige city
- overly blue sci-fi lighting

## Materials

v0.1 minimum:

- asphalt road material
- concrete sidewalk material
- gray brick wall material
- plain concrete building material
- plaza paving material
- simple glass/window dark material
- signboard flat colors

v0.2 improvements:

- window grid material for apartment towers
- tileable gray-brick material with roughness variation
- curb material
- painted road markings
- storefront glass
- metal railing material
- subway canopy material

Material principles:

- Use rough, matte surfaces for most city elements.
- Keep glass simple and dark in the prototype.
- Put texture detail near eye level first: storefronts, walls, doors, signs, railings.
- High towers can be simple in v0.1 if their massing is clear.

## Buildings

### Apartment Towers

Look:

- tall slab blocks
- repetitive window rhythm
- off-white, beige, or gray concrete
- balconies optional
- grouped as compounds

Prototype:

- box mesh with window grid material
- 60m to 120m height implied by box scale
- simple perimeter wall or gate

Avoid:

- glass-only luxury skyline for every block
- extreme skyscraper density in the first 300m block

### Hutong-Style Buildings

Look:

- low gray-brick walls
- 1 to 2 floors
- small gates and doorways
- narrow street edge
- occasional red sign or lantern-like accent

Prototype:

- low boxes
- gray brick material
- repeated door planes
- simple wall segments

Avoid:

- ornate palace architecture as the main alley language
- too many curved roofs
- alleys narrower than player/camera can handle

### Commercial Buildings

Look:

- 1 to 4 floors
- storefronts facing street
- many signs at different heights
- awnings and shutters later

Prototype:

- box building
- colored sign rectangles
- dark glass planes

Avoid:

- real brand logos
- unreadable visual clutter at every surface

## Roads and Sidewalks

Wide avenue:

- broad asphalt strip
- visible sidewalks
- strong curb lines
- street trees and street lights in rhythm
- optional median later

Hutong alleys:

- narrow paved path
- no strong lane markings
- tighter building walls
- more irregular object placement

Plaza:

- open hardscape
- stone or concrete paving
- benches and trees around edges
- subway entrance as an anchor

Avoid:

- roads without sidewalks
- sidewalks too narrow for exploration
- every road having identical width and prop spacing

## Small Props

High-priority props:

- benches
- street lights
- trees
- subway sign pylon
- railings
- shop signs
- bollards
- trash bins
- bicycle clusters

v0.1 can use simple primitives:

- bench: boxes
- street light: cylinder pole + box lamp
- tree: cylinder trunk + sphere canopy
- sign: flat box
- bicycle cluster: placeholder low boxes or deferred

Principle:

Place small props where the player walks, turns, and saves. Props should help orientation.

## Signage

Sign types:

- subway entrance sign
- shop signboards
- street name signs
- apartment compound gate sign
- plaza information board

Design:

- use fictional names
- mix horizontal and vertical signboards
- use red and white sparingly but clearly
- keep signs readable as shapes even before final text

Avoid:

- real trademarks
- politically sensitive real-world slogans
- filling every surface with text
- making all signs bright red

## Vegetation

Recommended vegetation:

- street trees along avenue
- smaller trees around square
- planter boxes near subway entrance
- sparse alley greenery

Prototype:

- trunk cylinder
- canopy sphere or simple low-poly tree mesh

Spacing:

- avenue: regular rhythm
- hutong: irregular and sparse
- plaza: edge clusters

Avoid:

- dense forest feel
- tropical palms as the primary tree
- blocking key pedestrian routes

## Lighting

Default MVP lighting:

- late afternoon or clear daytime
- soft shadows
- readable streets and alleys

v0.2 optional:

- evening preset
- lit storefront signs
- street light glow

Avoid:

- night-only MVP
- heavy fog hiding prototype readability
- cinematic contrast that makes navigation hard

## Beijing-Like Signals

Use these:

- wide avenue next to dense residential blocks
- gray-brick low alleys
- subway entrance near a square or intersection
- apartment compound gates and perimeter walls
- rows of street trees
- shopfront signs and small storefronts
- public hardscape square
- concrete, brick, asphalt, muted signage palette

Avoid these:

- palace roofs everywhere
- tourist postcard landmarks as the whole identity
- cyberpunk neon overload
- Japanese or Hong Kong street language as the dominant look
- European old-town street proportions
- American suburb zoning
- real brands or sensitive real-world signage
