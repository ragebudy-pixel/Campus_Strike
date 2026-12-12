#include "audio.h"

#include <stddef.h>

static const char *SFX_PATHS[SFX_COUNT] = {
    [SFX_SHOT_PISTOL] = "assets/sounds/pistol.wav",
    [SFX_SHOT_RIFLE]  = "assets/sounds/rifle.wav",
    [SFX_SHOT_SHOTGUN]= "assets/sounds/shotgun.wav",
    [SFX_SHOT_SNIPER] = "assets/sounds/sniper.wav",
    [SFX_RELOAD]      = "assets/sounds/reload.wav",
    [SFX_HIT_WALL]    = "assets/sounds/hit_wall.wav",
    [SFX_HIT_DUMMY]   = "assets/sounds/hit_dummy.wav",
    [SFX_EMPTY]       = "assets/sounds/empty.wav",
    [SFX_FOOTSTEP_A]  = "assets/sounds/footstep_a.wav",
    [SFX_FOOTSTEP_B]  = "assets/sounds/footstep_b.wav",
    [SFX_ENEMY_SHOT]  = "assets/sounds/enemy_shot.wav",
    [SFX_EXPLOSION]   = "assets/sounds/explosion.wav",
    [SFX_PICKUP]      = "assets/sounds/pickup.wav"
};

void audio_system_init(AudioSystem *audio) {
    if (!audio) return;
    audio->audio_ready = false;
    for (int i = 0; i < SFX_COUNT; i++) {
        audio->sounds_loaded[i] = false;
        audio->sounds[i] = (Sound){0};
    }
}

void audio_system_load(AudioSystem *audio) {
    if (!audio) return;

    InitAudioDevice();
    audio->audio_ready = IsAudioDeviceReady();
    if (!audio->audio_ready) {
        /* Continue silently; game runs without audio. */
        return;
    }

    for (int i = 0; i < SFX_COUNT; i++) {
        const char *path = SFX_PATHS[i];
        if (!path) continue;
        if (FileExists(path)) {
            Sound s = LoadSound(path);
            if (IsSoundValid(s)) {
                audio->sounds[i] = s;
                audio->sounds_loaded[i] = true;
            } else {
                /* Invalid sound; unload if needed and continue silently. */
                UnloadSound(s);
                audio->sounds_loaded[i] = false;
            }
        }
        /* Missing file: continue silently. */
    }
}

void audio_system_unload(AudioSystem *audio) {
    if (!audio) return;

    if (audio->audio_ready) {
        for (int i = 0; i < SFX_COUNT; i++) {
            if (audio->sounds_loaded[i]) {
                UnloadSound(audio->sounds[i]);
                audio->sounds_loaded[i] = false;
            }
        }
        CloseAudioDevice();
    }
    audio->audio_ready = false;
}

void audio_play_sfx(AudioSystem *audio, SfxId id, float volume) {
    if (!audio || !audio->audio_ready) return;
    if (id < 0 || id >= SFX_COUNT) return;
    if (!audio->sounds_loaded[id]) return;

    if (volume < 0.0f) volume = 0.0f;
    if (volume > 1.0f) volume = 1.0f;
    SetSoundVolume(audio->sounds[id], volume);
    PlaySound(audio->sounds[id]);
}
