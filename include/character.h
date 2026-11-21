#ifndef SDL_RPG_CHARACTER_H
#define SDL_RPG_CHARACTER_H

typedef enum { DIR_UP, DIR_RIGHT, DIR_DOWN, DIR_LEFT } Direction;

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
} Character;

/** functions */

const CharacterDef* character_def(const char *name);

/** replaces the character *c with given Definations and tile xy, facing */
void character_place(Character *c, const CharacterDef *def, int tx, int ty, Direction facing);

/** Returns us the column/current frame in the spritesheet */
int character_frame_col(const Character *c);

#endif /* SDL_RPG_CHARACTER_H */
