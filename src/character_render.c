
#include "character.h"
#include <character_render.h>
#include <config.h>

static void rectangle(Game *g, int x, int y, int w, int h, SDL_Color c)
{
  SDL_SetRenderDrawColor(g->renderer, c.r, c.g, c.b, c.a);

  SDL_FRect box = {x, y, w, h};
  SDL_RenderFillRect(g->renderer, &box);
}

void character_draw(Game *g, const Character *c)
{
  const CharacterDef *def = c->def;
  float fw = def->frame_w, fh = def->frame_h;

  SDL_FRect src = {
    character_frame_col(c)*fw, def->sheet_row*fh, fw, fh
  };

  float w = fw*SCALE, h = fh*SCALE;
  float x = c->tx*CELL, y = (c->ty+1)*CELL;
  SDL_FRect dest = {
    x+(CELL-w)/2, y-h, w, h
  };

  SDL_RenderTexture(g->renderer, g->walk, &src, &dest);

  if (g->debug) rectangle(g, x+(CELL-w)/2, y-h, 3, 3, (SDL_Color){255, 0,0,255});
}









