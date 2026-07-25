# Minecraft Fortress Analyzer

Werkzeuge zum Finden von Netherfestungen in einem Seelensandtal und zum
Pruefen, ob ihre grossen Kreuzungen im echten Terrain frei oder eingebaut sind.

Das Projekt entstand fuer Minecraft Java 26.1.2 und den Seed
`6822605343894134207`. Der Hotfix 26.1.2 aendert die Weltgenerierung gegenueber
26.1 nicht. Die schnelle Vorauswahl verwendet deshalb Cubiomes mit der
1.21-Nethergeneration; die finalen Kandidaten wurden mit dem offiziellen
26.1.2-Server generiert und anhand der gespeicherten Chunkdaten geprueft.

## Verifiziertes Ergebnis

Die beste gepruefte Festung im Radius von 25.000 Netherbloecken liegt bei:

```text
Festung: 9760, -13584
Entfernung von 0,0: 16727 Bloecke
128-Block-Umgebung: 100 % Soul Sand Valley
256-Block-Umgebung: 94,9 % Soul Sand Valley
Festungsteile: 162
Blaze-Spawner: 2
Netherwarzenraeume: 2
```

Alle fuenf grossen Kreuzungen haben ueber ihrem gesamten Grundriss mindestens
20 Bloecke freien Raum:

```text
9771, 73, -13573: 100 % offen
9797, 73, -13573: 100 % offen
9797, 73, -13554: 100 % offen
9816, 73, -13554: 100 % offen
9784, 73, -13465: 100 % offen
```

## Installation

```bash
git clone --recurse-submodules https://github.com/Xclipsen/minecraft-fortress-analyzer.git
cd minecraft-fortress-analyzer
make
npm install
```

Falls das Repository ohne Submodules geklont wurde:

```bash
git submodule update --init --recursive
```

## Biom- und Struktursuche

```bash
./build/find-soul-fortress \
  6822605343894134207 0 0 25000 128
```

Argumente:

```text
seed center-x center-z search-radius sample-radius [min-y] [max-y] [y-step]
```

Die Ergebnisse werden zuerst nach Soul-Sand-Valley-Anteil und danach nach
Entfernung sortiert. Standardmaessig wird zwischen Y 48 und Y 96 in
16-Block-Schritten gemessen.

## Echtes Terrain erzeugen

1. Lade den offiziellen Minecraft-26.1.2-Server herunter.
2. Uebernimm `examples/server.properties` und akzeptiere die EULA.
3. Passe den `forceload`-Bereich in `examples/fortress-commands.txt` an.
4. Starte den Server und sende die Befehle ueber die Serverkonsole.
5. Installiere danach die Node-Abhaengigkeiten mit `npm install`.

Der Bereich darf pro `forceload`-Befehl hoechstens 256 Chunks umfassen. Ein
16x16-Chunk-Bereich um den Strukturstart deckt die relevanten Kreuzungen in
der Regel ab.

## Kreuzungen analysieren

```bash
npm run analyze -- \
  worlds/fortress-analysis/dimensions/minecraft/the_nether/region \
  9760,-13584
```

Mehrere Kandidaten koennen in einem Aufruf angegeben werden. Das Skript liest
den offiziellen Strukturstart, zaehlt Festungsteile, Blaze-Spawner und
Netherwarzenraeume und misst den Luftanteil ueber jeder grossen Kreuzung.

Generierte Welten, Server-JARs und Regiondateien werden absichtlich nicht ins
Repository aufgenommen.
