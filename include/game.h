#ifndef SDL_RPG_GAME_H
#define SDL_RPG_GAME_H

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "character.h"
#include "tiled_map.h"

typedef struct {
  float depth; /* bottom edge of the tile in pixels, the sort_y float value */
  const MapProp* prop;
  const Character* actor;
} Drawable;

typedef struct {
  SDL_Window *window;
  SDL_Renderer *renderer;
  bool running;
  Map map;
  Character hero;
  Direction held;
  Drawable *drawables;/* depth_draw's buffer */
  float camera_x, camera_y;
  SDL_Texture *walk;
  SDL_Texture *atlas;
  bool debug;
} Game;

bool try_move(Game *g, Character *c, Direction d);
void world_input(Game *g, SDL_Keycode key, bool down);
void world_update(Game *g, float dt);


#endif /* SDL_RPG_GAME_H */
