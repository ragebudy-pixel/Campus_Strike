#ifndef SCENE_H
#define SCENE_H

#include <stdbool.h>

typedef struct Game Game;

typedef enum SceneId {
    SCENE_MAIN_MENU = 0,
    SCENE_CAMPUS,
    SCENE_INTERIOR,
    SCENE_PAUSE,
    SCENE_UPGRADE,
    SCENE_MISSION_STATUS,
    SCENE_WEAPON_SELECT,
    SCENE_LEADERBOARD,
    SCENE_GAME_OVER,
    SCENE_VICTORY,
    SCENE_SETTINGS,
    SCENE_RELAY_NETWORK,   /* Stage 11 */
    SCENE_MISSION_STATS,   /* Stage 11 */
    SCENE_COUNT
} SceneId;

typedef struct Scene {
    SceneId id;
    const char *name;
    void (*enter)(Game *game);
    void (*update)(Game *game, float dt);
    void (*draw)(Game *game);
    void (*exit)(Game *game);
} Scene;

void scene_registry_init(void);
const Scene *scene_get(SceneId id);
const char *scene_id_name(SceneId id);
/* Campus/Interior run on the fixed-step loop; menu scenes update once per frame. */
bool scene_is_gameplay(SceneId id);

#endif /* SCENE_H */
