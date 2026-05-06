#include <float.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Drone {
    int id;
    float x;
    float y;
    float z;
} Drone;

static float distance3d(const Drone *a, const Drone *b) {
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

static void fill_random_drones(Drone *base, int count) {
    Drone *p = base;
    int id = 1;
    while (id <= count) {
        p->id = id;
        p->x = (float)(rand() % 1000) / 10.0f;
        p->y = (float)(rand() % 1000) / 10.0f;
        p->z = (float)(rand() % 1000) / 10.0f;
        p = p + 1;
        id = id + 1;
    }
}

static void find_closest_pair(
    const Drone *base,
    int count,
    const Drone **best_a,
    const Drone **best_b,
    float *best_distance
) {
    const Drone *i = base;
    const Drone *end = base + count;

    *best_a = NULL;
    *best_b = NULL;
    *best_distance = FLT_MAX;

    while (i < end) {
        const Drone *j = i + 1;
        while (j < end) {
            float d = distance3d(i, j);
            if (d < *best_distance) {
                *best_distance = d;
                *best_a = i;
                *best_b = j;
            }
            j = j + 1;
        }
        i = i + 1;
    }
}

int main(int argc, char **argv) {
    int count = 100;
    Drone *drones = NULL;
    const Drone *a = NULL;
    const Drone *b = NULL;
    float best = 0.0f;

    if (argc > 1) {
        char *endptr = NULL;
        long parsed = strtol(*(argv + 1), &endptr, 10);
        if (endptr == *(argv + 1) || *endptr != '\0') {
            printf("Invalid input. Please provide a whole number >= 2.\n");
            return 1;
        }
        if (parsed > INT_MAX || parsed < INT_MIN) {
            printf("Number out of range for this program.\n");
            return 1;
        }
        count = (int)parsed;
    }
    if (count < 2) {
        printf("Please use a number >= 2.\n");
        return 1;
    }

    srand((unsigned int)time(NULL));

    if ((size_t)count > ((size_t)-1) / sizeof(Drone)) {
        printf("Requested number is too large.\n");
        return 1;
    }
    drones = (Drone *)malloc((size_t)count * sizeof(Drone));
    if (drones == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    fill_random_drones(drones, count);
    find_closest_pair(drones, count, &a, &b, &best);

    if (a != NULL && b != NULL) {
        printf("Closest pair:\n");
        printf("Drone %d: (%.2f, %.2f, %.2f)\n", a->id, a->x, a->y, a->z);
        printf("Drone %d: (%.2f, %.2f, %.2f)\n", b->id, b->x, b->y, b->z);
        printf("Distance: %.4f\n", best);
    }

    free(drones);
    return 0;
}
