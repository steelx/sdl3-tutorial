
#include "character.h"
#include "config.h"
#include <camera.h>

static float camera_axis(float center, int world, int view)
{
  if (world <= view) return (float)(world-view)/2;
  return SDL_clamp(center - (float)view/2, 0, (float)(world-view));
}

void camera_follow(Game *g)
{
  float tx, ty; character_position(&g->hero, &tx, &ty);
  g->camera_x = SDL_roundf(camera_axis((tx+0.5f)*CELL, g->map.width*CELL, VIEW_W));
  g->camera_y = SDL_roundf(camera_axis((ty+0.5f)*CELL, g->map.height*CELL, VIEW_H));
}
