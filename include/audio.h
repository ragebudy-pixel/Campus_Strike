#ifndef AUDIO_H
#define AUDIO_H

#include <stdbool.h>

#include "raylib.h"

#include "config.h"

typedef enum SfxId {
    SFX_SHOT_PISTOL = 0,
    SFX_SHOT_RIFLE,
    SFX_SHOT_SHOTGUN,
    SFX_SHOT_SNIPER,
    SFX_RELOAD,
    SFX_HIT_WALL,
    SFX_HIT_DUMMY,
    SFX_EMPTY,
    /* Stage 13 polish */
    SFX_FOOTSTEP_A,
    SFX_FOOTSTEP_B,
    SFX_ENEMY_SHOT,
    SFX_EXPLOSION,
    SFX_PICKUP,
    SFX_COUNT
} SfxId;

typedef struct AudioSystem {
    bool audio_ready;
    bool sounds_loaded[SFX_COUNT];
    Sound sounds[SFX_COUNT];
} AudioSystem;

void audio_system_init(AudioSystem *audio);
void audio_system_load(AudioSystem *audio);
void audio_system_unload(AudioSystem *audio);
void audio_play_sfx(AudioSystem *audio, SfxId id, float volume);

#endif /* AUDIO_H */
