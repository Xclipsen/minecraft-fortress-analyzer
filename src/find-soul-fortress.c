#include "finders.h"
#include "generator.h"
#include "biomes.h"

#include <inttypes.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int x;
    int z;
    int soul_samples;
    int samples;
    double distance;
} Result;

static int floor_div(int value, int divisor)
{
    int quotient = value / divisor;
    int remainder = value % divisor;
    return remainder < 0 ? quotient - 1 : quotient;
}

static int compare_results(const void *left, const void *right)
{
    const Result *a = left;
    const Result *b = right;
    double a_ratio = (double) a->soul_samples / a->samples;
    double b_ratio = (double) b->soul_samples / b->samples;
    if (a_ratio != b_ratio) {
        return a_ratio < b_ratio ? 1 : -1;
    }
    return a->distance > b->distance ? 1 : -1;
}

int main(int argc, char **argv)
{
    if (argc < 6 || argc > 9) {
        fprintf(stderr,
            "usage: %s seed center-x center-z search-radius sample-radius "
            "[min-y=48] [max-y=96] [y-step=16]\n",
            argv[0]);
        return 2;
    }

    uint64_t seed = strtoull(argv[1], NULL, 10);
    int center_x = atoi(argv[2]);
    int center_z = atoi(argv[3]);
    int radius = atoi(argv[4]);
    int sample_radius = atoi(argv[5]);
    int min_y = argc >= 7 ? atoi(argv[6]) : 48;
    int max_y = argc >= 8 ? atoi(argv[7]) : 96;
    int y_step = argc >= 9 ? atoi(argv[8]) : 16;
    const int mc = MC_1_21;

    if (radius < 0 || sample_radius < 0 || min_y > max_y || y_step <= 0) {
        fprintf(stderr, "invalid radius or Y range\n");
        return 2;
    }

    Generator generator;
    setupGenerator(&generator, mc, 0);
    applySeed(&generator, DIM_NETHER, seed);

    StructureConfig config;
    if (!getStructureConfig(Fortress, mc, &config)) {
        fprintf(stderr, "failed to load fortress structure config\n");
        return 1;
    }

    int region_blocks = config.regionSize * 16;
    int min_region_x = floor_div(center_x - radius, region_blocks);
    int max_region_x = floor_div(center_x + radius, region_blocks);
    int min_region_z = floor_div(center_z - radius, region_blocks);
    int max_region_z = floor_div(center_z + radius, region_blocks);
    size_t capacity = (size_t) (max_region_x - min_region_x + 1)
        * (size_t) (max_region_z - min_region_z + 1);
    Result *results = calloc(capacity, sizeof(*results));
    if (!results) {
        fprintf(stderr, "failed to allocate results\n");
        return 1;
    }

    size_t result_count = 0;
    for (int region_x = min_region_x; region_x <= max_region_x; region_x++) {
        for (int region_z = min_region_z; region_z <= max_region_z; region_z++) {
            Pos position;
            if (!getStructurePos(Fortress, mc, seed, region_x, region_z, &position)
                || !isViableStructurePos(Fortress, &generator, position.x, position.z, 0)) {
                continue;
            }

            double dx = position.x - center_x;
            double dz = position.z - center_z;
            double distance = sqrt(dx * dx + dz * dz);
            if (distance > radius) {
                continue;
            }

            Result result = {position.x, position.z, 0, 0, distance};
            for (int y = min_y; y <= max_y; y += y_step) {
                for (int x = position.x - sample_radius;
                     x <= position.x + sample_radius; x += 16) {
                    for (int z = position.z - sample_radius;
                         z <= position.z + sample_radius; z += 16) {
                        int biome = getBiomeAt(&generator, 4, x >> 2, y >> 2, z >> 2);
                        result.samples++;
                        result.soul_samples += biome == soul_sand_valley;
                    }
                }
            }
            results[result_count++] = result;
        }
    }

    qsort(results, result_count, sizeof(*results), compare_results);
    size_t printed = result_count < 20 ? result_count : 20;
    for (size_t i = 0; i < printed; i++) {
        Result result = results[i];
        printf("x=%d z=%d distance=%.0f soul=%.1f%% (%d/%d)\n",
            result.x,
            result.z,
            result.distance,
            100.0 * result.soul_samples / result.samples,
            result.soul_samples,
            result.samples);
    }

    free(results);
    return 0;
}
