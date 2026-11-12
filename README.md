# Raytracer

A ray tracer in C++17, built by a team of four as an Epitech project (2nd-year, April–May 2025). It reads a scene description in libconfig format, traces rays through it and writes a PPM image (optionally previewed with SFML). Primitives and lights are loaded at run time as shared-library plugins.

![Render gallery](docs/screenshots/render-gallery.png)

*Renders produced by this code from the scene files in `configs/` (phong reflection, refraction, a fractal, Perlin-noise walls). They are the team's own committed outputs; I re-rendered the phong scene with the current code and the image is identical.*

## Team

| Member | GitHub | Main contributions (from the commit history) |
|---|---|---|
| Carlos So Buaro (me) | [@CarlosSB2028](https://github.com/CarlosSB2028) | Core architecture (Math, Scene, Libdl), Sphere/Plane/Cylinder/Cone primitives and their plugins, composite `PrimitiveGroup`, `Matrix4x4` and transformations, flat-colour and mirror materials, parser parts. 40 non-merge commits. |
| Paul Chaillaud | [@nobodouille](https://github.com/nobodouille) | Plugin/factory system, scene building, OBJ loading, PPM output, parser, many fixes and refactors. 54 non-merge commits. |
| Quentin Gerard | [@quent1111](https://github.com/quent1111) | Lights, materials, textures, scene configurations. 36 non-merge commits. |
| Samuel Giret | [@SamGave07](https://github.com/SamGave07) | SFML display (`-sfml`), scene/camera refinements and fixes. 31 non-merge commits. |

Commit counts are non-merge commits on `main` by author name or e-mail (a person may appear under several identities and the two committer lines of mine are combined); the split of work is my reading of the history, not an official statement.

## What it does

- **Primitives**: sphere, plane, cylinder, cone, triangle, mesh (Wavefront OBJ), fractal (Mandelbulb), grouped through a composite.
- **Lights**: ambient, directional, point, with shadows and Phong reflection.
- **Materials**: flat colour, chessboard, mirror, transparent, refractive, Perlin noise, texture from file.
- **Transformations**: translation, rotation, scaling through 4x4 matrices.
- **Plugins**: each primitive and light is a `.so` loaded with `dlopen`.
- **Output**: PPM file, or a window with `-sfml`.

## Assignment (summary)

Write a ray tracer in C++ (or Rust) that reads a scene description file and produces an image (`./raytracer <SCENE_FILE>`, `--help` prints the usage, errors go to stderr with exit 84, no GUI, PPM output). Must: sphere and plane primitives, translation, directional and ambient light, flat-colour material, and scene configuration (primitives, lights, camera). Should: cylinder, cone, rotation, drop shadows. Could (scored by difficulty): more primitives (torus, triangles, OBJ files, fractals), scale/shear/matrices/scene graph, point and coloured lights, Phong, ambient occlusion, transparency, refraction, reflection, textures, normal mapping, scenes within scenes. The architecture section also requires a clean object design (plugins, factories, interfaces).

Compared with the code: all Must and Should items are covered and many Could items (OBJ, fractal, Phong, refraction, reflection, textures, Perlin noise, matrices, multiple light kinds) as listed above; `--help`/`-help` print a usage that also mentions options (`-o`, `-sfml`) beyond the single scene file argument.

## Build and run

Needs a C++17 compiler, SFML (`libsfml-dev`) and **libconfig++ 1.8 or newer**.

```bash
make                                   # builds ./raytracer and plugins/*.so
./raytracer configs/lights/phong_reflection.cfg -o out.ppm
./raytracer configs/primitives/fractal5.cfg -sfml
./scripts/render_demo.sh               # renders six scenes into demo_out/ (PNG if ImageMagick is installed)
```

## Testing status

Checked on Ubuntu with GCC 13, in a scratch copy:

- `render_demo.sh`: **6/6 scenes render** (phong reflection, refraction, fractal, Perlin noise, ambient and directional light), each in a few seconds.
- The committed render of the phong scene and a fresh one are pixel-identical.
- There is no automated test suite in the repository.

**libconfig version.** Ubuntu 24.04 ships libconfig++ 1.7.3, with which the project does not work as submitted: the sources call `setting[std::string]` (15 places) and the scene files contain trailing commas, both accepted from 1.8 only. To run it here I used a throw-away copy with `.c_str()` added at those 15 places and the trailing commas removed from the `.cfg` files; **nothing of this is in the repository**, which is as submitted. With libconfig 1.8+ (what the school's Fedora image provides) it should build as is, but I could not verify that.

## Assets removed from this copy

The original repository contained image textures (`textures/`) and 3D models (`models/`: tank, tiger, car, sofa, …) whose origin is not recorded anywhere in the history, so I cannot say they are redistributable. They are removed from the whole history, as are the large pre-rendered PPM outputs (about 170 MB). Consequences:

- Scenes using them (`materials/texture_file`, `materials/material_demo`, `primitives/sphere|cone|cylinder`, `transformations/transformation_showcase`, `objfile/*`) fail or render without textures unless you supply your own files at the paths named in the `.cfg`.
- The 12 scenes that need no external file (`lights/*`, `materials/{flat_color,mirror,perlin_noise,refraction,transparent}`, `primitives/fractal*`) work as is.

## Known limitations (kept as submitted)

- Hard dependency on libconfig 1.8 (see above).
- `mirror.cfg` prints "Could not read direction values" while rendering; the image is still produced.
- The renderer prints "Unhandled error: Invalid argument" after saving some images; the output file is complete.
- `configs/outdated/` keeps old scene files that no longer match the current format.
- No unit tests, no CI.

The original French README is kept in `docs/PROJECT_README_FR.md`.

## Integrity note

This repository is a portfolio copy of coursework. If you are an Epitech student, do not copy it: it would be detected, and the point of the exercise is to build it yourself.
