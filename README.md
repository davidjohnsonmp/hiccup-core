# hiccup-core

The code that every Hiccup Audio plug-in shares, kept in one place so a fix reaches all of them. Noise Suppression, Pitchy and Colgate build from it.

| What | Where | Used by |
| --- | --- | --- |
| `SplitFft`, a split-format radix-4 FFT | `include/hiccup/Fft.h` | the engines |
| WAV reading and writing for the command-line tools and tests | `include/hiccup/WavFile.h` | tools and tests |
| The Face typeface (based on Josefin Sans), as JUCE binary data | `fonts/`, `hiccup_add_fonts()` | Noise Suppression, Pitchy |
| The macOS installer: signing, notarizing, packaging | `packaging/macos/` | all three |

Each plug-in keeps what is its own: its engine, its window, its welcome and conclusion pages for the installer, and its build workflow.

## Using it in a plug-in

In the plug-in's top `CMakeLists.txt`, before the engine:

```cmake
include(FetchContent)
FetchContent_Declare(hiccup_core
    GIT_REPOSITORY https://github.com/davidjohnsonmp/hiccup-core.git
    GIT_TAG <full commit hash>)   # the hiccup-core commit this plug-in is built against
FetchContent_MakeAvailable(hiccup_core)

target_link_libraries(my_engine PUBLIC hiccup::core)
```

In C++, `#include <hiccup/Fft.h>` and use `hiccup::SplitFft`, and `#include <hiccup/WavFile.h>` for `hiccup::wav::readWav` and `hiccup::wav::writeWav`.

For the typeface, after JUCE is available: `hiccup_add_fonts(MyAssets NAMESPACE MyData)`, which gives `MyData::FaceRegular_ttf` and `MyData::FaceBold_ttf`.

For the installer, the plug-in's `packaging/macos/build_pkg.sh` calls the shared script, which CMake has put in the build folder:

```bash
core_dir="$(cat "${build_dir}/hiccup-core-path.txt")"
bash "${core_dir}/packaging/macos/build_pkg.sh" --project NoiseSuppression \
    --name "Noise Suppression" --id noisesuppression --project-dir "${repo_dir}" "${build_dir}" "${out_dir}"
```

The plug-in's own `packaging/macos/resources` holds `welcome.html` and `conclusion.html`.

## Changing it

Each plug-in is pinned to one hiccup-core commit, so a change here can't alter a released plug-in until that plug-in moves to the new commit.

1. Change hiccup-core and run its tests: `cmake -S . -B build && cmake --build build && ctest --test-dir build`.
2. Try it in a plug-in before committing: configure the plug-in with `-DFETCHCONTENT_SOURCE_DIR_HICCUP_CORE=/path/to/hiccup-core`.
3. Push the change, then set `GIT_TAG` in each plug-in that should have it to the new commit's full hash. A tag such as `v1.1.0` works there too, if you add one on GitHub.

The code is under the GNU AGPL v3, like the plug-ins. The typeface is under the SIL Open Font License (`fonts/OFL.txt`).
