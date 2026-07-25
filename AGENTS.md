# AGENTS.md

## Zweck

Dieses Repository dokumentiert und reproduziert die Suche nach einer offenen
Netherfestung in einem Soul Sand Valley fuer Minecraft Java 26.1.2.

## Urspruengliche Aufgabe

- Seed: `6822605343894134207`
- Version: Minecraft Java 26.1.2
- Gesucht: Netherfestung in einem Soul Sand Valley
- Spaetere harte Bedingungen:
  - maximal 25.000 Netherbloecke vom Ursprung
  - Umgebung soll ebenfalls Soul Sand Valley sein
  - fuer direktes manuelles Wither-Skelett-Farmen geeignet
  - alle fuenf grossen Brueckenkreuzungen sollen natuerlich offen sein
  - keine eigens gebaute Mobfarm als Voraussetzung

## Durchgefuehrtes Verfahren

1. Chunkbase, Cubiomes, Cubiomes Viewer, FeatureUtils und Minemap wurden als
   moegliche Werkzeuge geprueft.
2. Cubiomes wurde fuer die schnelle Struktur- und Biomsuche gewaehlt. Das
   Programm `src/find-soul-fortress.c` durchsucht alle Fortress-Regionen und
   misst Soul-Sand-Valley-Anteile in einem dreidimensionalen Raster.
3. Ein Radius von 128 Bloecken wurde als farmrelevante Kernumgebung verwendet.
   Zusaetzlich wurde ein 256-Block-Puffer verglichen.
4. Kandidaten wurden mit dem offiziellen Mojang-Server 26.1.2 generiert. Das
   verhindert falsche Aussagen durch veraltete Drittanbieter-Terrainmodelle.
5. Die NBT-Strukturstarts in den `.mca`-Dateien wurden ausgelesen. Relevante
   Piece-IDs sind:
   - `minecraft:nebcr`: grosse Brueckenkreuzung
   - `minecraft:nemt`: Blaze-Spawner-/Monster-Throne-Piece
   - `minecraft:necsr`: Netherwarzenraum
6. Fuer jede Kreuzung wurde ihr kompletter 19x19-Grundriss in Zwei-Block-
   Schritten bis 20 Bloecke oberhalb der Bounding Box geprueft. Nur Luft zaehlt
   als offen.

## Wichtigste verworfene Kandidaten

- `-3328, 4480`: 128er-Umgebung zu 100 % Soul Sand Valley, aber im Terrain
  stark eingebaut.
- `-6832, 6336`: sehr gute Biomabdeckung, aber nur zwei der fuenf Kreuzungen
  weitgehend offen.
- `-6336, -6048`: alle Kreuzungen teilweise exponiert, aber nicht vollstaendig
  offen.
- `14256, -9472`: fast ideal; vier Kreuzungen 100 % und eine 98,3 % offen.
- `11232, -2464`: alle Kreuzungen sichtbar, die schlechteste aber nur 57,4 %
  offen.

## Finaler Kandidat

`9760, -13584` ist der beste verifizierte Kandidat:

- Entfernung: 16.727 Bloecke von `0,0`
- 128er-Raster: 100 % Soul Sand Valley (`1156/1156` Stichproben)
- 256er-Raster: 94,9 % Soul Sand Valley (`4136/4356` Stichproben)
- 162 Festungsteile
- 5 grosse Kreuzungen, alle `1000/1000` Luftstichproben
- 2 Blaze-Spawner-Pieces
- 2 Netherwarzenraeume

## Reproduktionsbefehle

```bash
make
./build/find-soul-fortress 6822605343894134207 0 0 25000 128
./build/find-soul-fortress 6822605343894134207 0 0 25000 256
npm install
npm run analyze -- <nether-region-dir> 9760,-13584
```

## Regeln fuer weitere Arbeit

- Keine generierten Welten, Regiondateien, Server-JARs oder `node_modules`
  committen.
- Neue finale Aussagen zur Offenheit immer mit offiziellen Chunks verifizieren.
- Ein Biomtreffer am Strukturmarker allein ist nicht ausreichend.
- Netherbiome dreidimensional pruefen; eine reine Draufsicht kann irrefuehren.
- Bei neuen Minecraft-Versionen zuerst feststellen, ob sich Struktur-, Biom-
  oder Terrain-Generation geaendert hat.
- Die Bezeichnungen und NBT-Piece-IDs koennen sich in kuenftigen Versionen
  aendern.
