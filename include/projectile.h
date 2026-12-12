#ifndef PROJECTILE_H
#define PROJECTILE_H

#include <stdbool.h>

#include "raylib.h"

#include "config.h"
#include "weapon.h"

typedef struct Bullet {
    bool active;
    Vector2 pos;
    Vector2 prev_pos;
    Vector2 vel;
    float damage;           /* base damage per hit (before falloff) */
    float distance_traveled;
    float max_range;
    float falloff_start;
    float falloff_end;
    float falloff_min_mult;
    bool from_player;
    int owner_weapon;
    int last_tile_x;
    int last_tile_y;
} Bullet;

struct Game;

void projectiles_init(struct Game *game);
void projectile_spawn(struct Game *game, Vector2 origin, float angle_rad, const WeaponDef *def, bool from_player);
void projectiles_update(struct Game *game, float dt);
void projectiles_draw(const struct Game *game);

float projectile_damage_at_distance(const Bullet *b);

#endif /* PROJECTILE_H */
