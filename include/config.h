#ifndef CONFIG_H
#define CONFIG_H

/* -------------------------------------------------------------------------- */
/* Window / timing                                                            */
/* -------------------------------------------------------------------------- */
#define SCREEN_W 1280
#define SCREEN_H 720
#define TARGET_FPS 60
#define FIXED_DT (1.0f / 60.0f)
#define MAX_FRAME_TIME 0.25f

/* -------------------------------------------------------------------------- */
/* World / map (A1)                                                           */
/* -------------------------------------------------------------------------- */
#define TILE 32
#define CAMPUS_W_TILES 120
#define CAMPUS_H_TILES 72
#define CAMPUS_W_PX (CAMPUS_W_TILES * TILE)
#define CAMPUS_H_PX (CAMPUS_H_TILES * TILE)

/* -------------------------------------------------------------------------- */
/* Camera (A1)                                                                */
/* -------------------------------------------------------------------------- */
#define CAMERA_ZOOM_DEFAULT 1.0f
#define CAMERA_ZOOM_MIN 0.75f
#define CAMERA_ZOOM_MAX 1.5f
#define CAMERA_LERP 0.15f

/* -------------------------------------------------------------------------- */
/* Actors / pools (A1, A6.3)                                                   */
/* -------------------------------------------------------------------------- */
#define PLAYER_RADIUS 12.0f
#define ENEMY_RADIUS 12.0f
#define ELITE_RADIUS 16.0f

#define MAX_ACTIVE_ENEMIES 24

/* After this many kills in a run, every building door opens and every weapon
 * unlocks (missions still run in order). */
#define OPEN_CAMPUS_KILLS 5
#define MAX_ENEMIES 96
#define MAX_BULLETS 512

/* -------------------------------------------------------------------------- */
/* Player (A4)                                                                */
/* -------------------------------------------------------------------------- */
#define PLAYER_MAX_HEALTH 100.0f
#define PLAYER_MAX_ARMOR 100.0f
#define PLAYER_WALK_SPEED 180.0f
#define PLAYER_SPRINT_SPEED 270.0f
#define PLAYER_STAMINA_MAX 3.0f
#define PLAYER_STAMINA_DRAIN 1.0f      /* stamina-seconds consumed per second while sprinting */
#define PLAYER_STAMINA_REGEN (1.0f / 1.5f) /* stamina-seconds recovered per second */

/* -------------------------------------------------------------------------- */
/* Weapons / combat (A5)                                                      */
/* -------------------------------------------------------------------------- */
#define WEAPON_SLOT_COUNT 4
#define WEAPON_SWAP_TIME 0.3f
#define MAX_DUMMIES 6
#define MAX_DAMAGE_NUMBERS 64
#define MAX_SPARKS 128
#define MAX_MUZZLE_FLASHES 16
#define BULLET_SUBSTEP_PX 4.0f

/* -------------------------------------------------------------------------- */
/* UI / debug                                                                 */
/* -------------------------------------------------------------------------- */
/* Menu item counts live in menus.c (STAGE 10). */

#endif /* CONFIG_H */
