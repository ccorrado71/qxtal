# qxtal
Reusable Qt6/OpenGL 3.3 widget for 3D visualization of molecules and crystal structures

## Requirements
- Qt 6.5+ (Widgets, OpenGL, OpenGLWidgets)
- CMake 3.20+
- OpenBabel 3.x (optional, needed by the I/O layer and the test viewer)

## Building from the command line
Debug and Release builds must go in separate build directories.

```bash
# Release
cmake -S . -B build/release \
      -DCMAKE_BUILD_TYPE=Release \
      -DCMAKE_PREFIX_PATH=$HOME/Qt/6.8.3/gcc_64 \
      -DWITH_OPENBABEL=ON
cmake --build build/release -j

# Debug
cmake -S . -B build/debug \
      -DCMAKE_BUILD_TYPE=Debug \
      -DCMAKE_PREFIX_PATH=$HOME/Qt/6.8.3/gcc_64 \
      -DWITH_OPENBABEL=ON
cmake --build build/debug -j
```

- `CMAKE_PREFIX_PATH`: the Qt installation to use (omit it to use the system Qt).
- `WITH_OPENBABEL=ON`: builds `src/io` (OpenBabel file loader) and the
  `qxtal_viewer` test application. With `OFF` (default) only the widget
  library `qxtal_core` and the `qxtal_standalone` example are built.

After changing sources, only the build step needs to be repeated:

```bash
cmake --build build/release -j
```

### With CMake presets
If a local `CMakeUserPresets.json` defines the presets `qt683-debug` and
`qt683-release` (the file is git-ignored, each developer keeps their own):

```bash
cmake --preset qt683-release
cmake --build --preset qt683-release -j
```

## Running the standalone example
Needs only Qt (no OpenBabel): shows `QXtalWidget` as a top-level window with
a water molecule built in code.

```bash
./build/release/examples/standalone/qxtal_standalone
```

## Running the test viewer
```bash
./build/release/examples/mainwindow/qxtal_viewer data/caffeine.mol
```

The structure file is optional: it can also be opened from *File → Open*
(Ctrl+O); *File → Reload* (F5) re-reads the current file. Any format supported
by OpenBabel can be loaded (`.mol`, `.sdf`, `.mol2`, `.pdb`, `.xyz`, `.cif`,
`.res`, ...). Test structures are in `data/`.
