
#include "atlas.h"
#include "character.h"
#include "character_render.h"
#include "game.h"
#include "tiled_map.h"
#include <map_render.h>
#include <config.h>
#include <stddef.h>

static void cell_draw(Game *g, const int *cells);
static void depth_draw(Game *g);
static void debug_draw(Game *g);
static void layers_draw(Game *g, bool above);

void map_render(Game *g)
{
  cell_draw(g, g->map.ground);

  layers_draw(g, false);
  depth_draw(g);
  layers_draw(g, true);

  SDL_SetTextureAlphaModFloat(g->atlas, 1);
  if (g->debug) debug_draw(g);
}

static void layers_draw(Game *g, bool above)
{
  for (size_t i = 0; i<g->map.layer_count; ++i)
  {
    const MapLayer *l = &g->map.layers[i];
    if (!l->visible || l->above != above) continue;
    SDL_SetTextureAlphaModFloat(g->atlas, l->opacity);
    cell_draw(g, l->cells);
  }
  SDL_SetTextureAlphaModFloat(g->atlas, 1);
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

static Drawable actor_drawable(const Character *c)
{
  float tx, ty; character_position(c, &tx, &ty);
  return (Drawable){(ty+1)*TILE, NULL, c};
}

static void depth_draw(Game *g)
{
  Drawable* items = g->drawables;
  size_t n = 0;

  for (size_t i = 0; i < g->map.prop_count; ++i)
  {
    const MapProp* p = &g->map.props[i];
    items[n++] = (Drawable){p->sort_y, p, NULL};
  }

  items[n++] = actor_drawable(&g->hero);

  // insertion sort
  for (size_t i = 1; i<n; ++i)
  {
    Drawable copy_i = items[i];
    size_t j = i;
    for (; j > 0 && items[j-1].depth > copy_i.depth; --j)
    {
      items[j] = items[j-1];
    }

    items[j] = copy_i;
  }

  for (size_t i = 0; i < n; ++i)
  {
    const MapProp *prop = items[i].prop;
    if (prop)
      tile_draw(g, prop->gid, prop->x*SCALE, (prop->y - prop->height)*SCALE);
    else
      character_draw(g, items[i].actor);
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












