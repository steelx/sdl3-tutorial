
#include "tiled_map.h"
#include <character.h>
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
  *c = (Character){.def=def, .tx=tx, .ty=ty, .facing=facing};
}

int character_frame_col(const Character *c)
{
  return (int)c->facing * c->def->frames_per_dir;
}




