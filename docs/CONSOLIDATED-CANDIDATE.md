# v0.2.11 — Consolidated development candidate

Base candidate: 4ee17213a226e9029ce55746b97afc9bf96c2ff4 (v0.2.10.10.6.1). All three workflows green: Foundation 48591292214, native capture 48591292270, DSP QA 48591292204. The old main 99b6ee850771779bef8526114ece7c7905a74bfc is an ancestor (87 commits ahead, zero behind). No unrelated branch merged, no branch deleted, no forced update. This consolidation changes version metadata, documentation and main workflow triggers only; DSP and parameter IDs unchanged.

## Functional evidence

- 80 model profiles, 400 factory preset entries, 8 slots, 10 pages, 80 catalog renderer tests.
- 1600 exact cached/direct transition cases passed.
- 40 all-factor native full-rack cases at 32/64 samples passed; fixed nominal PDC and block partition equivalence.
- 105 audio-seconds endurance: finite output, exact aligned host bypass, fixed latency, and final model settlement passed.

## Open real-time qualification (not approved)

| Scenario | Blocks | v0.2.10.10.5 misses | v0.2.10.10.6.1 misses |
|---|---:|---:|---:|
| 48 kHz / 64 / 2x | 45000 | 6 | 256 |
| 192 kHz / 32 / 1x | 180000 | 507 | 1579 |
| 192 kHz / 64 / 2x | 45000 | 933 | 5339 |
| Total | 270000 | 1446 | 7174 |

Hosted CI timings fluctuate; this is not evidence of a guaranteed improvement or a hard realtime pass. Do not silently relax deadline requirements. Physical-host AU/VST3 validation, acoustic listening, actual DAW PDC verification, real wall-clock endurance and packaging/signing remain open. High factors may be suitable for offline use rather than realtime. No commercial installer or notarization is supplied by this candidate.

## Workflow

Use main as the single continuing development line. Foundation, native capture and DSP research QA run on main. Existing historical branch triggers remain for historical reproducibility. Future commits should correct failures before adding features. No autopilot is introduced.
