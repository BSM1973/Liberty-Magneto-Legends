# Liberty MAGNETO LEGENDS
Liberty Music Software — Vintage Soul. Modern Power.

Native audio effect in development: 80 model profiles, 400 factory preset entries, eight rack slots, ten pages, animated transports, modulation, routing, spectrum and master processing.

## Current milestone: 0.3.3 — PRESET BROWSER AND LANGUAGE CANDIDATE (INTERNAL TEST)
Consolidates the CI-validated 0.2.10.10.6.1 candidate into main. The experimental magnetic engine is opt-in, with 1x–16x oversampling, model crossfades, profile hiss, mechanical personality and latency-aligned transport. The model recipes are creative approximations, not measured hardware emulations. High factors are not certified for real-time operation. The default legacy path is retained.

**Not a commercial release or a real-time master approval.** The functional endurance suite passed, but callback deadline overruns remain in hosted CI. Native DAW listening, real hardware timing, host PDC verification, and commercial signing are still required. CI now generates checksummed test distribution archives and macOS AU/VST3 and Windows x64 VST3 installer candidates. They are not commercially signed or notarized. See [release readiness](docs/RELEASE-CANDIDATE.md). See [consolidation status](docs/CONSOLIDATED-CANDIDATE.md) and [listening protocol](docs/ACOUSTIC-EVALUATION.md).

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
