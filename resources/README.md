# Recursos de CampusRoute

Qt incorpora la hoja de estilos, los SVG y los PNG mediante `resources.qrc`. Las coordenadas normalizadas y los tramos de la vista ilustrada se definen en `src/ui/GraphView.cpp`.

- `images/aside-background.png` contiene la fotografía decorativa del lateral.
- `images/campus-map.png` contiene la ilustración panorámica del campus (1909 × 824 px).
- `icons/` contiene la iconografía SVG.
- `styles/campusroute.qss` define los estilos de la aplicación.

## Prompts de ImageGen

**Fondo lateral**

> Use case photorealistic-natural. Generate a standalone vertical 2:3 photo for a slim desktop app sidebar. Photo only, no UI. A contemporary Colombian university campus at late blue hour, seen from below at a three-quarter angle. Main subject is a modern rectangular academic pavilion with a deep overhanging roof, clean concrete and glass, amber-lit tall windows, concentrated in the bottom right half of the frame, with a silhouetted leafy tree framing the left. Violet twilight on the lower horizon, very dark navy gradient towards the top, with the upper half near empty dark midnight navy sky. Ground is at the very bottom, architectural editorial photography, polished restrained cinema, realistic materials and lights, rich shadows. No text, signs, branding, symbols, interface or watermarks.

**Mapa ilustrado**

> Use case stylized-concept. Generate a wide panoramic 2560 x 1080 or wider standalone background at 2.37:1 for an interactive fictional campus. High-end architectural visualization, 3D city-builder render, near-orthographic elevated overhead camera aligned to the page horizontally (no rotated diamond layout), authentic material textures and natural soft sunlight shadows, slate-roofed warm stone and glass academic blocks, green lawns and mature trees, gardens. Precise site plan, normalized page positions of building entrances / pedestrian junctions: x=.15 y=.41 main gate at mid left; x=.28 y=.24 academic pavilion A; x=.28 y=.58 circular central courtyard; x=.46 y=.58 pavilion B; x=.46 y=.24 glass library; x=.63 y=.24 cafe with outdoor terrace; x=.28 y=.83 long laboratories; x=.46 y=.83 auditorium; x=.65 y=.83 fenced athletics court; x=.82 y=.54 small car park; x=.82 y=.24 administration; x=.10 y=.22 isolated small warehouse separated by continuous trees and entirely disconnected from the walkable paths. Connect the entrances with visible light stone paving only along these segments overall: gate to pavilion A, gate to courtyard, pavilion A to library, courtyard to pavilion B, courtyard south to labs, pavilion B north to library, library east to cafe, cafe southeast to parking, laboratories east to auditorium, auditorium east to sports court, sports northeast to parking, parking north to administration. Yard greenery everywhere else. Main landmarks readily identifiable, scene covers entire canvas. No lettering, names, icons, graphics, pin markers, distance labels, arrows, highlighted paths, symbols, frame, UI or decorative overlays. Footpaths are neutral, natural concrete only.

**Ajuste del mapa**

> Use case precise-object-edit. Preserve this exact panoramic architectural visualization and camera, positions, all other paths, trees and landmarks. Make just one small site edit: remove the vertical pale stone walkway at about x=27.4% of the image that currently connects the front of the top left academic pavilion directly south to the north rim of the circular garden courtyard (roughly y=29% to y=40%). Replace that single straight walkway with realistic continuation of the neighboring green grass and a narrow line of low shrubs, with no passable connection. Retain the diagonal pale path into the left side of that same pavilion from the main gate, and retain the circular garden and all other paving exactly. No other edits, text or interface. Maintain panoramic aspect ratio 2.32:1 and all other geometry.
