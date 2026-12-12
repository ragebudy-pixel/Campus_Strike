#ifndef SPAWN_H
#define SPAWN_H

#include <stdbool.h>

#include "raylib.h"

#include "enemy.h"

typedef struct SpawnSlot {
    EnemyType type;
    Vector2 pos;
    bool in_interior;
    char building_id; /* '\0' for campus */
    bool used;
} SpawnSlot;

typedef struct SpawnManager {
    SpawnSlot slots[MAX_ENEMIES];
    int slot_count;
    int queue[MAX_ENEMIES];
    int queue_head;
    int queue_tail;
    int queue_count;
} SpawnManager;

struct Game;

void spawn_manager_init(struct Game *game);
void spawn_manager_reset(struct Game *game);
int  spawn_manager_active_count(const struct Game *game);
void spawn_manager_update(struct Game *game);

/* Exposed for debug/testing */
bool spawn_point_valid(const struct Game *game, Vector2 pos, float radius, bool in_interior);

#endif /* SPAWN_H */
