# MAGNETO LEGENDS 0.3.2 — internal release candidate

Liberty Music Software. This is a private evaluation build, not a commercial release. No Developer ID or Authenticode signature or Apple notarization is asserted. Do not distribute to customers before the remaining release gates are satisfied.

## Contents
macOS: universal AU (.component), VST3 and Standalone application. Windows: x64 VST3 bundle and Standalone executable. Preserve the complete bundle directories. The ZIP is not an installer. A separate unsigned macOS .pkg installs AU and VST3 only into /Library/Audio/Plug-Ins/Components and /Library/Audio/Plug-Ins/VST3; the Standalone remains in the ZIP. CI tests the actual package on its disposable runner. A separate Windows x64 Inno Setup .exe installs the complete VST3 bundle into the standard Common Files VST3 location; the Standalone remains in the ZIP. CI tests silent installation, hashes every installed bundle file and tests uninstallation. BUILD.txt records source commit and platform. SHA256SUMS.txt verifies archive integrity, not authenticity.

## Manual evaluation
Close your DAW before replacing a previous test build. Back up the prior plugin and sessions. For macOS, the standard user AU and VST3 directories are ~/Library/Audio/Plug-Ins/Components and ~/Library/Audio/Plug-Ins/VST3. On Windows, the standard shared VST3 directory is C:\Program Files\Common Files\VST3. Copy the full bundle, rescan, and check version and existing session recall. Do not override platform security warnings without checking provenance.

## Release gates
- Native CI and DSP regression pass; 80 model profiles, 400 factory entries, 10 pages, 60 UI captures, 103 acoustic WAV renders.
- Validate AU registration in CI, inspect macOS architecture slices and Windows PE architecture.
- Test actual DAW AU/VST3 discovery, GUI, automation, save/reopen, offline bounce, bypass and PDC.
- Listen to licensed real-world music material and assess the original coloration profiles.
- Verify callback timing on physical hosts, especially 192 kHz and 32/64 samples. CI deadline overruns remain unresolved. The magnetic engine is opt-in. High oversampling factors are not guaranteed real time.
- Confirm appropriate JUCE licensing and third-party rights before sale.
- Qualify both the macOS .pkg and Windows .exe installer, sign, notarize on Apple, verify installation on clean machines, then authorize publication.

No audio DSP or parameter identifiers are changed by this candidate packaging step. All previous qualification tests remain in CI.
