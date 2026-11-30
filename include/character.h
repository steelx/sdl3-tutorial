#ifndef SDL_RPG_CHARACTER_H
#define SDL_RPG_CHARACTER_H

#include <stdbool.h>

typedef enum { DIR_UP, DIR_RIGHT, DIR_DOWN, DIR_LEFT, DIR_NONE } Direction;

typedef struct {
  const char *name;
  int sheet_row;
  int frames_per_dir, frame_w, frame_h;
  float frames_per_sec, step_seconds;
} CharacterDef;


typedef struct {
  const CharacterDef *def;
  int tx, ty; /* MapSpawn tile x,y */
  Direction facing;

  int from_tx, from_ty;
  bool moving;
  float elapsed_step_seconds;/* seconds into current step */
  float walk_time; /* animation clock; keeps runnings btw steps */

} Character;

/** functions */

const CharacterDef* character_def(const char *name);

/** replaces the character *c with given Definations and tile xy, facing */
void character_place(Character *c, const CharacterDef *def, int tx, int ty, Direction facing);


void direction_offset(Direction d, int *dx, int *dy);

/* start the current step movement */
void character_start_move(Character *c, Direction d);

/* advance the current step; true if on the frame the character arives */
bool character_update(Character *c, float dt);

/* Interpolated position in tiles, for drawing! */
void character_position(const Character *c, float *tx, float *ty);

#endif /* SDL_RPG_CHARACTER_H */






