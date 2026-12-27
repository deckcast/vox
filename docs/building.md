# Building Vox

## 1 Get the source

Vox uses DeckCast core as a git submodule in `external/core`. Clone with the submodule:

```sh
git clone --recurse-submodules https://github.com/deckcast/vox.git
```

If you cloned without the submodule, run `git submodule update --init --recursive`.

## 2 Build

Vox builds with CMake 3.25 or later and a C++20 compiler. The presets are in `CMakePresets.json`.

| Preset | Use |
| --- | --- |
| `dev` | A local build without vcpkg. CMake downloads the libraries that it cannot find. |
| `linux-gcc`, `linux-clang`, `macos-clang` | CI builds with vcpkg. Set `VCPKG_ROOT` first. |
| `windows-msvc-ninja`, `windows-msvc-x86-ninja`, `windows-clang-ninja` | CI builds on Windows with Ninja, so ccache can cache the object files. |
| `asan`, `tsan` | Builds with the address or the thread sanitizer. |

```sh
cmake --preset dev
cmake --build --preset dev
```

The `dev` preset needs a Drogon package with TLS, because the screens use an encrypted connection. The package of Debian and Ubuntu has no TLS: Vox then starts, but no screen can connect. Use a vcpkg preset there.

The option `VOX_BUILD_TESTS` (default `ON`) builds the tests.

## 3 Test

```sh
ctest --preset dev
```

The frame and the page have their tests and benchmarks in core (`dc_venue_ui`, `dc_venue_screens`).

## 4 Checks

CI does these checks on each pull request. Do them before you push:

```sh
find app \( -name '*.cpp' -o -name '*.hpp' \) -print0 | xargs -0 clang-format --dry-run --Werror
python3 -I external/core/tools/check_doc_summaries.py app
```

## 5 Continuous integration

The workflow `.github/workflows/ci.yml` builds and tests Vox on Windows, Linux and macOS with the shared program CI of `deckcast/.github`. A change to documentation only does not start the build.
