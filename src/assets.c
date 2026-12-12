#include "assets.h"

#include <string.h>

static const char *const ENEMY_SPRITES[ENEMY_TYPE_COUNT] = {
    [ENEMY_TYPE_GRUNT] = "assets/sprites/enemies/grunt.png",
    [ENEMY_TYPE_RIFLEMAN] = "assets/sprites/enemies/rifleman.png",
    [ENEMY_TYPE_SHOTGUNNER] = "assets/sprites/enemies/shotgunner.png",
    [ENEMY_TYPE_SNIPER] = "assets/sprites/enemies/sniper.png",
    [ENEMY_TYPE_GUARD] = "assets/sprites/enemies/guard.png",
    [ENEMY_TYPE_ELITE] = "assets/sprites/enemies/elite.png",
};

static bool load_tex(const char *path, Texture2D *out) {
    if (!path || !FileExists(path)) return false;
    Texture2D t = LoadTexture(path);
    if (!IsTextureValid(t)) return false;
    SetTextureFilter(t, TEXTURE_FILTER_BILINEAR);
    *out = t;
    return true;
}

void assets_init(Assets *assets) {
    if (!assets) return;
    memset(assets, 0, sizeof(*assets));
}

void assets_load(Assets *assets) {
    if (!assets) return;
    assets->has_player = load_tex("assets/sprites/player/player.png", &assets->player);
    for (int i = 0; i < ENEMY_TYPE_COUNT; i++) assets->has_enemy[i] = load_tex(ENEMY_SPRITES[i], &assets->enemies[i]);
    assets->has_ammo_crate = load_tex("assets/sprites/environment/ammo_crate.png", &assets->ammo_crate);
    assets->has_medkit = load_tex("assets/sprites/environment/medkit.png", &assets->medkit);
    assets->loaded = true;
}

void assets_unload(Assets *assets) {
    if (!assets) return;
    if (assets->has_player) UnloadTexture(assets->player);
    for (int i = 0; i < ENEMY_TYPE_COUNT; i++) {
        if (assets->has_enemy[i]) UnloadTexture(assets->enemies[i]);
    }
    if (assets->has_ammo_crate) UnloadTexture(assets->ammo_crate);
    if (assets->has_medkit) UnloadTexture(assets->medkit);
    memset(assets, 0, sizeof(*assets));
}

void assets_draw_actor(Texture2D tex, Vector2 pos, float radius, float facing, Color tint) {
    float size = (float)tex.width * (radius / ASSET_SPRITE_BODY_R);
    Rectangle src = {0.0f, 0.0f, (float)tex.width, (float)tex.height};
    Rectangle dst = {pos.x, pos.y, size, size};
    DrawTexturePro(tex, src, dst, (Vector2){size * 0.5f, size * 0.5f}, facing * RAD2DEG, tint);
}

void assets_draw_centered(Texture2D tex, Vector2 pos, float size, Color tint) {
    Rectangle src = {0.0f, 0.0f, (float)tex.width, (float)tex.height};
    Rectangle dst = {pos.x - size * 0.5f, pos.y - size * 0.5f, size, size};
    DrawTexturePro(tex, src, dst, (Vector2){0.0f, 0.0f}, 0.0f, tint);
}
