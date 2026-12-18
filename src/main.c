#include "camera.h"
#include "character.h"
#include "map_render.h"
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <tiled_map.h>
#include <game.h>
#include <config.h>

bool map_texture(Game *g, const Map *m);


bool start(Game *g)
{
  if (!SDL_Init(SDL_INIT_VIDEO)) return false;

  if (!SDL_CreateWindowAndRenderer("First tilemap", WINDOW_W, WINDOW_H, SDL_WINDOW_RESIZABLE, &g->window, &g->renderer))
    return false;

  if (!SDL_SetRenderLogicalPresentation(g->renderer, VIEW_W, VIEW_H, SDL_LOGICAL_PRESENTATION_LETTERBOX))
    return false;


  if (!map_read(&g->map, "maps/small_room.json")) return false;
  if (!map_texture(g, &g->map)) return false;

  g->walk = IMG_LoadTexture(g->renderer, "assets/walk_cycle.png");
  if (!g->walk) return false;
  SDL_SetTextureScaleMode(g->walk, SDL_SCALEMODE_PIXELART);

  const MapSpawn *hero_spawn = map_find_spawn(&g->map, "hero"); // tx, ty
  if (!hero_spawn) {
    SDL_SetError("start: hero spawn not found!");
    return false;
  }

  character_place(
    &g->hero, character_def("hero"),
    hero_spawn->tx, hero_spawn->ty, DIR_DOWN
  );

  g->drawables = calloc(g->map.prop_count+1, sizeof(*g->drawables));
  if (!g->drawables) {
    SDL_SetError("drawables out of memory!");
    return false;
  }

  camera_follow(g);
  g->held = DIR_NONE;
  g->running = true;
  return true;
}

void update(Game *g, float dt)
{
  world_update(g, dt);
}

void draw(Game *g)
{
  SDL_SetRenderDrawColor(g->renderer, 0, 43, 58, 255);
  SDL_RenderClear(g->renderer);
  // map rendering
  map_render(g);
}

void stop(Game *g)
{
  SDL_DestroyTexture(g->walk);
  SDL_DestroyTexture(g->atlas);
  free(g->drawables);
  map_free(&g->map);
  SDL_DestroyRenderer(g->renderer);
  SDL_DestroyWindow(g->window);
  SDL_Quit();
}

void input(Game *g, SDL_Keycode key, bool down)
{
  if (key == SDLK_ESCAPE) g->running = false;
  if (key == SDLK_F1) g->debug = !g->debug;
  world_input(g, key, down);
}


bool map_texture(Game *g, const Map *m)
{
  SDL_Texture *next = IMG_LoadTexture(g->renderer, m->image);
  if (!next) return false;

  float w, h = 0;
  if (!SDL_GetTextureSize(next, &w, &h) || w != m->image_width || h != m->image_height)
  {
    SDL_DestroyTexture(next);
    return false;
  }

  SDL_SetTextureScaleMode(next, SDL_SCALEMODE_PIXELART);
  SDL_DestroyTexture(g->atlas);
  g->atlas = next;
  return true;
}

int main(void) {
  Game g = {0};
  if (!start(&g)) {
    fprintf(stderr, "Startup error: %s \n", SDL_GetError());
    return EXIT_FAILURE;
  }

  Uint64 previous = SDL_GetTicksNS();
  while (g.running)
  {
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
      if (event.type == SDL_EVENT_QUIT) g.running = false;
      if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat)
        input(&g, event.key.key, true);
      else if (event.type == SDL_EVENT_KEY_UP)
        input(&g, event.key.key, false);
    }

    Uint64 now = SDL_GetTicksNS();
    float dt = (float)(now-previous) / NS_PER_SECOND;
    previous = now;
    if (dt > MAX_DT) dt = MAX_DT;

    update(&g, dt);
    draw(&g);

    SDL_RenderPresent(g.renderer);
    SDL_Delay(16);
  }

  stop(&g);

  return EXIT_SUCCESS;
}
