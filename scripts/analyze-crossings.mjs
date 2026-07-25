import { createRequire } from "node:module";
import nbt from "prismarine-nbt";

const require = createRequire(import.meta.url);
const Anvil = require("prismarine-provider-anvil").Anvil("1.21.1");

if (process.argv.length < 4) {
  console.error("usage: node scripts/analyze-crossings.mjs <region-dir> <x,z> [x,z ...]");
  process.exit(2);
}

const world = new Anvil(process.argv[2]);
const candidates = process.argv.slice(3).map((value) => {
  const parts = value.split(",").map(Number);
  if (parts.length !== 2 || parts.some((part) => !Number.isFinite(part))) {
    throw new Error(`invalid candidate: ${value}`);
  }
  return parts;
});
const chunkCache = new Map();

async function chunkAt(chunkX, chunkZ) {
  const key = `${chunkX},${chunkZ}`;
  if (!chunkCache.has(key)) {
    const raw = await world.loadRaw(chunkX, chunkZ);
    if (!raw) throw new Error(`chunk ${key} is not generated`);
    chunkCache.set(key, nbt.simplify(raw));
  }
  return chunkCache.get(key);
}

async function blockName(x, y, z) {
  const chunkX = Math.floor(x / 16);
  const chunkZ = Math.floor(z / 16);
  const chunk = await chunkAt(chunkX, chunkZ);
  const section = chunk.sections.find((entry) => entry.Y === Math.floor(y / 16));
  if (!section?.block_states?.palette?.length) return "air";

  const palette = section.block_states.palette;
  if (palette.length === 1) return palette[0].Name;

  const bits = Math.max(4, Math.ceil(Math.log2(palette.length)));
  const valuesPerLong = Math.floor(64 / bits);
  const localX = ((x % 16) + 16) % 16;
  const localY = ((y % 16) + 16) % 16;
  const localZ = ((z % 16) + 16) % 16;
  const index = (localY * 16 + localZ) * 16 + localX;
  const packed = section.block_states.data[Math.floor(index / valuesPerLong)];
  const value = Array.isArray(packed)
    ? BigInt.asUintN(64, (BigInt(packed[0]) << 32n) | BigInt(packed[1] >>> 0))
    : BigInt.asUintN(64, BigInt(packed));
  const mask = (1n << BigInt(bits)) - 1n;
  const paletteIndex = Number((value >> BigInt((index % valuesPerLong) * bits)) & mask);
  return palette[paletteIndex]?.Name;
}

for (const [candidateX, candidateZ] of candidates) {
  const startChunk = await chunkAt(Math.floor(candidateX / 16), Math.floor(candidateZ / 16));
  const fortress = startChunk.structures?.starts?.["minecraft:fortress"];
  if (!fortress || fortress.id === "INVALID") {
    console.log(`fortress ${candidateX},${candidateZ}: no valid structure start`);
    continue;
  }

  const pieces = fortress.Children ?? [];
  const crossings = pieces.filter((piece) => piece.id === "minecraft:nebcr");
  const spawners = pieces.filter((piece) => piece.id === "minecraft:nemt").length;
  const wartRooms = pieces.filter((piece) => piece.id === "minecraft:necsr").length;
  console.log(`fortress ${candidateX},${candidateZ}: pieces=${pieces.length} crossings=${crossings.length} spawners=${spawners} wart=${wartRooms}`);

  for (const piece of crossings) {
    const [x1, y1, z1, x2, y2, z2] = piece.BB;
    let air = 0;
    let total = 0;
    for (let y = y2 + 1; y <= Math.min(126, y2 + 20); y += 2) {
      for (let x = x1; x <= x2; x += 2) {
        for (let z = z1; z <= z2; z += 2) {
          air += (await blockName(x, y, z)) === "minecraft:air";
          total++;
        }
      }
    }
    const centerX = Math.floor((x1 + x2) / 2);
    const centerY = Math.floor((y1 + y2) / 2);
    const centerZ = Math.floor((z1 + z2) / 2);
    console.log(`  crossing ${centerX},${centerY},${centerZ}: open_above=${(100 * air / total).toFixed(1)}% (${air}/${total})`);
  }
}

await world.close();
