

#include "camera.h"
#include "tiled_map.h"
#include <character.h>
#include <game.h>
#include <stdbool.h>


static Direction key_direction(SDL_Keycode key);

bool try_move(Game *g, Character *c, Direction d)
{
  if (d == DIR_NONE) return false;
  int dx, dy; direction_offset(d, &dx, &dy);

  int tx = c->tx+dx, ty = c->ty+dy;
  if (tx < 0 || ty < 0 || tx >= g->map.width || ty >= g->map.height) return false;
  if (map_blocked(&g->map, tx, ty)) return false;

  // character move start
  character_start_move(c, d);
  return true;
}

void world_input(Game *g, SDL_Keycode key, bool down)
{
  Direction d = key_direction(key);
  if (d != DIR_NONE && down) g->held = d;
  else g->held = DIR_NONE;
}

void world_update(Game *g, float dt) {
  character_update(&g->hero, dt);
  if (!g->hero.moving && g->held != DIR_NONE) {
    try_move(g, &g->hero, g->held);
  }
  camera_follow(g);
}


static Direction key_direction(SDL_Keycode key)
{
  switch (key) {
    case SDLK_UP: return DIR_UP;
    case SDLK_RIGHT: return DIR_RIGHT;
    case SDLK_DOWN: return DIR_DOWN;
    case SDLK_LEFT: return DIR_LEFT;
    default: return DIR_NONE;
  }
}
