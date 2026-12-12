#include "camera.h"

#include <math.h>

#include "config.h"

static float clampf(float v, float lo, float hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

void camera_apply_zoom(Game *game) {
    if (!game) return;

    /* Keyboard zoom (+/-). Mouse wheel is used for weapon switching in Stage 5. */
    if (IsKeyDown(KEY_EQUAL) || IsKeyDown(KEY_KP_ADD)) {
        game->camera.zoom += 0.01f;
    }
    if (IsKeyDown(KEY_MINUS) || IsKeyDown(KEY_KP_SUBTRACT)) {
        game->camera.zoom -= 0.01f;
    }

    game->camera.zoom = clampf(game->camera.zoom, CAMERA_ZOOM_MIN, CAMERA_ZOOM_MAX);
}

void camera_update(Game *game) {
    if (!game) return;

    /* Keep camera offset centered on screen (handles window resize). */
    game->camera.offset = (Vector2){(float)GetScreenWidth() * 0.5f, (float)GetScreenHeight() * 0.5f};

    /* Follow player with lerp. */
    Vector2 target = game->player.pos;

    /* Apply hit shake offset (small camera shake). */
    if (game->player.shake_timer > 0.0f && game->player.shake_magnitude > 0.0f) {
        /* Deterministic-ish shake based on timer (no extra RNG state). */
        float t = game->player.shake_timer * 60.0f;
        float s = game->player.shake_magnitude;
        target.x += sinf(t * 2.3f) * s;
        target.y += cosf(t * 2.7f) * s;
    }

    game->camera.target.x += (target.x - game->camera.target.x) * CAMERA_LERP;
    game->camera.target.y += (target.y - game->camera.target.y) * CAMERA_LERP;

    /* Clamp to map bounds so view stays inside the world when possible. */
    float map_w = (float)CAMPUS_W_PX;
    float map_h = (float)CAMPUS_H_PX;
    if (game->current_map) {
        map_w = (float)game->current_map->width_px;
        map_h = (float)game->current_map->height_px;
    }

    float zoom = game->camera.zoom;
    if (zoom < 0.01f) zoom = 0.01f;

    float half_view_w = ((float)GetScreenWidth() * 0.5f) / zoom;
    float half_view_h = ((float)GetScreenHeight() * 0.5f) / zoom;

    if (map_w <= half_view_w * 2.0f) {
        game->camera.target.x = map_w * 0.5f;
    } else {
        game->camera.target.x = clampf(game->camera.target.x, half_view_w, map_w - half_view_w);
    }

    if (map_h <= half_view_h * 2.0f) {
        game->camera.target.y = map_h * 0.5f;
    } else {
        game->camera.target.y = clampf(game->camera.target.y, half_view_h, map_h - half_view_h);
    }
}
