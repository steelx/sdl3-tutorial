
#include <animation.h>

int character_frame_col(const Character *c)
{
  int frame = c->moving ? (int)(c->walk_time * c->def->frames_per_sec) % c->def->frames_per_dir : 0;
  return (int)c->facing * c->def->frames_per_dir + frame;
}
