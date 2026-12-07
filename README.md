# Liberty MAGNETO LEGENDS
Liberty Music Software — Vintage Soul. Modern Power.

Native audio effect in development. Target: 80 magnetic recording models, 400 presets, eight rack slots, ten pages, animated transports and French/English UI.

## Current milestone: 0.1.1 — PROJECT FOUNDATION
Initial C++17/JUCE 8/CMake project. Functional smoothed input/output gain, dry/wet blend, parameter automation and state serialization. No tape emulation, real meters, animated machines or finished UI yet. The initial editor is a foundation, not a visual release.

## Build
CMake 3.22+, Git and a native C++ toolchain. On macOS use Xcode; Windows uses Visual Studio 2022.
```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel 2
ctest --test-dir build -C Release --output-on-failure --no-tests=error
```
For dependency-free core tests add -DMAGNETO_BUILD_PLUGIN=OFF during configuration.
Formats targeted: macOS AU/VST3/Standalone and Windows VST3/Standalone. CI is not commercial certification.

See [UI specification](docs/UI-SPEC.md). Public repository visibility does not grant a software license. Third-party dependencies retain their respective licenses; commercial distribution requires appropriate JUCE licensing. No signing credentials or commercial keys belong in this repository.
