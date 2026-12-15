# sdl_rpg

Building a JRPG Game in C; based on native C17 [starter-boilerplate](https://github.com/steelx/simple-c-boilerplate) using Clang, CMake, Ninja and CTest.

 - If you found this code useful or you love it, you can follow me on [x.com/ajinkyax](https://x.com/ajinkyax) or Subscribe on [Youtube.com/@gridshiftdev](https://www.youtube.com/@GridShiftDev)


## License

- **Source Code (`src/`, `include/`, `tests/`):** Licensed under the [GNU General Public License v3.0](LICENSE).
- **Game Assets (`assets/`, `maps/`):** Licensed under [Creative Commons Attribution-NonCommercial 4.0 International (CC BY-NC 4.0)](assets/LICENSE.txt).
- **Non-commercial use only:** You may not use or sell these assets in commercial projects.
- **Attribution required:** If you use these assets/code in a public non-profit project, you must credit **Ajinkya Borade (`youtube.com/@GridShiftDev`)** and link to [github.com/steelx/sdl3-tutorial](https://github.com/steelx/sdl3-tutorial). And respective owners below

  - https://opengameart.org/content/rpg-indoor-tileset-expansion-1
  - https://opengameart.org/content/cave-tileset-0
  - https://tilation.itch.io/16x16-small-indoor-tileset
  - https://opengameart.org/content/interior-tileset-16x16
  - https://arslaneren-dev.itch.io/free-top-down-rpg-characters


## Build, run and test

```sh
cd ~/Projects/sdl_rpg
cmake --preset debug
cmake --build --preset debug
./build/debug/sdl_rpg
ctest --preset debug
```

Configure generates build files and the compilation database. Build compiles the program. Run the build command after editing source; rerun configure after changing CMake settings or adding source files to the build. Generated files stay in `build/debug/`.

Expected program output: `Hello from C! 20 + 22 = 42`.

## Release (shipping build)

Use the Release preset to compile an optimized native executable:

```sh
cd ~/Projects/sdl_rpg
cmake --preset release
cmake --build --preset release
ctest --preset release
./build/release/sdl_rpg
```


If you found this code useful or enjoyed the tutorial series, follow on [X (@ajinkyax)](https://x.com/ajinkyax) or subscribe on [YouTube (@gridshiftdev)](https://youtube.com/c/gridshiftdev).
