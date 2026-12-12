
#include "atlas.h"
#include "character_render.h"
#include "tiled_map.h"
#include <map_render.h>
#include <config.h>
#include <stddef.h>

static void cell_draw(Game *g, const int *cells);
static void props_draw(Game *g);
static void debug_draw(Game *g);


void map_render(Game *g)
{
  cell_draw(g, g->map.ground);
  character_draw(g, &g->hero);

  // draw the layers
  for (size_t i = 0; i < g->map.layer_count; ++i)
  {
    const MapLayer *l = &g->map.layers[i];
    if (!l->visible) continue;

    SDL_SetTextureAlphaModFloat(g->atlas, l->opacity);
    cell_draw(g, l->cells);
  }

  props_draw(g);
  SDL_SetTextureAlphaModFloat(g->atlas, 1);
  if (g->debug) debug_draw(g);
}


static void cell_draw(Game *g, const int *cells)
{
  int tx = (int)g->camera_x/CELL, ty = (int)g->camera_y/CELL;
  for(int y = ty; y < g->map.height; ++y)
  {
    for(int x = tx; x < g->map.width; ++x)
    {
      int gid = get_map_gid(&g->map, cells, x, y);
      tile_draw(g, gid, x*CELL, y*CELL);
    }
  }
}


static void props_draw(Game *g)
{
  for (size_t i = 0; i < g->map.prop_count; ++i)
  {
    const MapProp *prop = &g->map.props[i];
    tile_draw(g, prop->gid, prop->x*SCALE, (prop->y - prop->height)*SCALE);
  }
}

static void debug_draw(Game *g)
{
  // draw debug spawn markers
  for (size_t i = 0; i < g->map.spawn_count; ++i)
  {
    const MapSpawn *s = &g->map.spawns[i];

    const float inset = s->point ? 10 : 2;
    SDL_FRect mark = {
      (s->tx*CELL)+inset-g->camera_x, (s->ty*CELL)+inset-g->camera_y,
      CELL-inset, CELL-inset
    };
    SDL_Color c = s->point ? (SDL_Color){255,0,0,255} : (SDL_Color){0,255,0,255};
    SDL_SetRenderDrawColor(g->renderer, c.r, c.g, c.b, c.a);

    SDL_RenderRect(g->renderer, &mark);
  }

  // Draw Collisions cells
  SDL_SetRenderDrawBlendMode(g->renderer, SDL_BLENDMODE_BLEND);
  SDL_SetRenderDrawColor(g->renderer, 200, 0, 200, 90);
  for (int ty = 0; ty < g->map.height; ++ty) {
    for (int tx = 0; tx < g->map.width; ++tx) {
      if (map_blocked(&g->map, tx, ty)) {
        SDL_FRect box = {(tx*CELL)-g->camera_x, (ty*CELL)-g->camera_y, CELL, CELL};
        SDL_RenderFillRect(g->renderer, &box);
      }
    }
  }
}












