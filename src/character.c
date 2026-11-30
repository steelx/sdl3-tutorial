
#include "tiled_map.h"
#include <character.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>

static const CharacterDef DEFS[] = {
  {.name="hero", .sheet_row=0, .frames_per_dir=4, .frame_w=16,.frame_h=24, .frames_per_sec=6, .step_seconds=0.25f},
};

const CharacterDef* character_def(const char *name) {
  for (size_t i = 0; i < sizeof(DEFS)/sizeof(DEFS[0]); ++i)
  {
    if (strcmp(DEFS[i].name, name) == 0) return &DEFS[i];
  }
  return NULL;
}

void character_place(Character *c, const CharacterDef *def, int tx, int ty, Direction facing)
{
  *c = (Character){.def=def, .tx=tx, .ty=ty, .from_tx=tx, .from_ty=ty, .facing=facing};
}

void direction_offset(Direction d, int *tx, int *ty)
{
  static const int DX[] = { 0, 1, 0, -1, 0 };
  static const int DY[] = { -1, 0, 1, 0, 0 };

  *tx = DX[d];
  *ty = DY[d];
}

void character_start_move(Character *c, Direction d)
{
  c->facing = d;
  int dx, dy; direction_offset(d, &dx, &dy);

  c->from_tx = c->tx;
  c->from_ty = c->ty;

  c->tx += dx;
  c->ty += dy;
  c->moving = true;
  c->elapsed_step_seconds = 0;
}

bool character_update(Character *c, float dt)
{
  if (!c->moving) return false;

  c->elapsed_step_seconds += dt;
  c->walk_time += dt;

  if (c->elapsed_step_seconds < c->def->step_seconds) return false;

  c->moving = false;
  c->from_tx = c->tx;
  c->from_ty = c->ty;
  return true;
}

void character_position(const Character *c, float *tx, float *ty)
{
  float t = c->moving ? c->elapsed_step_seconds / c->def->step_seconds: 1.0f;
  *tx = (float)c->from_tx + (float)(c->tx - c->from_tx)*t;
  *ty = (float)c->from_ty + (float)(c->ty - c->from_ty)*t;
}




