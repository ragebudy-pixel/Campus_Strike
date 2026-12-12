#ifndef CAMERA_H
#define CAMERA_H

#include "game.h"

/* Applies mouse-wheel zoom once per frame. */
void camera_apply_zoom(Game *game);

/* Updates camera follow + clamp. Call after player movement (fixed step). */
void camera_update(Game *game);

#endif /* CAMERA_H */
