# Installation

You need a C++17 compiler, CMake (3.16+) and git. CMake downloads raylib 5.5
and nlohmann/json for you the first time (needs internet).

## 1. Install the tools

**Arch Linux**

```bash
sudo pacman -S --needed base-devel cmake git raylib nlohmann-json
```

**Ubuntu / Debian**. Run `sudo apt update` first. A stale index gives `404`
errors, and apt then installs nothing from that command.

```bash
sudo apt update
sudo apt install build-essential cmake git libasound2-dev libx11-dev \
  libxrandr-dev libxi-dev libgl1-mesa-dev libglu1-mesa-dev \
  libxcursor-dev libxinerama-dev
```

On WSL, build in your Linux home folder, not under `/mnt/c` (it is very slow).

**macOS**

```bash
xcode-select --install
brew install cmake
```

**Windows**. Install git and CMake (`winget install --id Kitware.CMake -e`),
then **one** compiler:

- **Visual Studio** (or Build Tools) with "Desktop development with C++". Use
  "Developer PowerShell for VS" for all commands.
- **MSYS2**. In the UCRT64 shell run:
  `pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja git`

Do not use the old MinGW.org compiler (`C:\MinGW`, GCC 6). It fails on raylib.

## 2. Build

```bash
git clone https://github.com/opencodeiiita/TheLastHand.git the-last-hand
cd the-last-hand
cmake -B build
cmake --build build
```

The first `cmake -B build` can take a few minutes with no output.

- **Visual Studio:** use `cmake --build build --config Release`.
- **MinGW on Windows:** add a generator: `cmake -B build -G Ninja` (delete
  `build/` first if you already tried without it).

## 3. Run

Run from the **project folder**:

```bash
./build/the_last_hand
```

On Windows with Visual Studio it is `build\Release\the_last_hand.exe`.

On Windows with MinGW, put the compiler's `bin` folder first on `PATH`, or the
program will not start (`0xc0000135` / `0xc0000139`). Running from the MSYS2
UCRT64 shell does this for you.

## 4. Check that everything is fine

```bash
./build/the_last_hand --validate
ctest --test-dir build --output-on-failure
```

With Visual Studio, use `.\build\Release\the_last_hand.exe --validate` and add
`-C Release` to `ctest`.

## 5. Run the tests

After building the project, run the test suite from the repository root:

    ctest --test-dir build --output-on-failure

For Visual Studio builds, specify the configuration:

    ctest --test-dir build -C Release --output-on-failure

CTest automatically discovers test programs registered during CMake configuration.

## Troubleshooting

| Problem                                             | Fix                                                                                                                                                                                                                                       |
| --------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `cmake: command not found`                          | install CMake and make sure it is on your `PATH`                                                                                                                                                                                          |
| `404 Not Found` from `apt`                          | `sudo apt update`, then run the install again                                                                                                                                                                                             |
| Fails while fetching raylib or nlohmann/json        | no internet or a proxy: install raylib with your package manager, or download raylib 5.5 and nlohmann/json 3.11.3 and add `-DFETCHCONTENT_SOURCE_DIR_RAYLIB=<path> -DFETCHCONTENT_SOURCE_DIR_JSON=<path>` to the `cmake -B build` command |
| `nmake` not found (Windows, MinGW)                  | add `-G Ninja`, delete `build/` first                                                                                                                                                                                                     |
| Program will not start, `0xc0000135` / `0xc0000139` | put the MinGW `bin` folder first on `PATH`                                                                                                                                                                                                |
| `Test not available without configuration`          | add `-C Release` to `ctest`                                                                                                                                                                                                               |
| Link errors about X11, GL or `Xrandr` (Linux)       | install the packages listed above                                                                                                                                                                                                         |
| Black screen / `GLSL` errors                        | update your graphics driver (OpenGL 3.3 needed)                                                                                                                                                                                           |
| `Failed to load data`                               | run from the project folder, not from `build/`                                                                                                                                                                                            |
| CMake change ignored                                | delete `build/` and configure again                                                                                                                                                                                                       |
| Wayland issues                                      | try `GDK_BACKEND=x11`                                                                                                                                                                                                                     |

Still stuck? Check the discord (or ask the maintainers)
with your OS, the command you ran and the full error text.

## Credits

Thanks to the guild members who tested these steps on their machines and
reported what was wrong or missing:

[@epsilon-rbtcs](https://github.com/epsilon-rbtcs),
[@GhostisLive](https://github.com/GhostisLive),
[@Headhunte-121](https://github.com/Headhunte-121),
[@SHASHWAT2208](https://github.com/SHASHWAT2208),
[@Code-One](https://github.com/Code-One),
[@UtkarshCodecom](https://github.com/UtkarshCodecom),
[@aman13-oss](https://github.com/aman13-oss),
[@iaffaan](https://github.com/iaffaan),
[@Pranjalish-code](https://github.com/Pranjalish-code),
[@sauravkrsingh19](https://github.com/sauravkrsingh19) and
[@Pranay207](https://github.com/Pranay207).
