#ifndef EFFECTS_H
#define EFFECTS_H

#include <stdbool.h>

#include "raylib.h"

#include "config.h"

typedef struct MuzzleFlash {
    bool active;
    Vector2 pos;
    float angle;
    float life;
    float max_life;
} MuzzleFlash;

typedef struct Spark {
    bool active;
    Vector2 pos;
    Vector2 vel;
    float life;
    float max_life;
} Spark;

typedef struct DamageNumber {
    bool active;
    Vector2 pos;
    float value;
    float life;
    float max_life;
} DamageNumber;

/* Stage 13 polish: soft smoke/dust puffs (muzzle smoke, footstep dust,
 * enemy down, grenade smoke). Purely visual. */
#define MAX_PUFFS 96
typedef struct Puff {
    bool active;
    Vector2 pos;
    Vector2 vel;
    float life;
    float max_life;
    float size;
    Color color;
} Puff;

typedef struct DummyTarget {
    bool active;
    Vector2 pos;
    float radius;
    float health;
    float max_health;
    int hits;
} DummyTarget;

typedef struct Effects {
    MuzzleFlash muzzle_flashes[MAX_MUZZLE_FLASHES];
    Spark sparks[MAX_SPARKS];
    DamageNumber damage_numbers[MAX_DAMAGE_NUMBERS];
    DummyTarget dummies[MAX_DUMMIES];
    Puff puffs[MAX_PUFFS];
    unsigned int puff_seq; /* varies puff directions without an RNG */
} Effects;

struct Game;

void effects_init(Effects *fx);
void effects_spawn_muzzle_flash(Effects *fx, Vector2 pos, float angle);
void effects_spawn_hit_sparks(Effects *fx, Vector2 pos, int count);
void effects_spawn_damage_number(Effects *fx, Vector2 pos, float value);
/* count puffs at pos drifting outward at ~speed px/s, starting radius size. */
void effects_spawn_puff(Effects *fx, Vector2 pos, int count, Color color, float speed, float size);
void effects_update(Effects *fx, float dt);
void effects_draw(const Effects *fx);

void dummies_init_plaza(struct Game *game);
void dummies_draw(const struct Game *game);
DummyTarget *dummies_hit_test(struct Game *game, Vector2 pos, float radius);

#endif /* EFFECTS_H */
