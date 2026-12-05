# Project State

- **Last updated:** 2026-12-04
- **Repository / branch:** NitzerSmeg/sonix-player-tempotec-v1 / `cra-integration`
- **Planning baseline:** `201c3aed2435b4556d6c195363be23339cedd9d6`
- **Current milestone:** M1 — Safe playback foundation
- **Milestone status:** In progress

## Current position

- **Most recently accepted:** Preserve active cassette side on Next/Previous abort, including the held-button scrub path. Independent Checkpoint: ACCEPT. Implementation: `a850e9347f1a144caf3c2e7942a66746ad5a2a63`; scrub-path fix: `1ec1247a19feedeed3c7221a858336d0d888ffa5`. See [PROJECT_CHECKLIST.md](PROJECT_CHECKLIST.md).
- **Active TASK.md:** Proposed — CRA-local crossfade exclusion and pending-handoff race prevention. Plan complete; awaiting explicit project-owner approval before Work.
- **Latest accepted implementation verification:** CRA host-test workflow #47452136635 passed. WASM/Web Emulator workflow #47452136766 passed Emscripten compilation, browser checks, bundle packaging and Chrome loader boot. Emulator tooling was skipped. No physical TempoTec V1 button/playback test or target-device validation was performed.

## Current plan

Prevent CRA-owned playback from using crossfade and prevent an already-pending or in-flight crossfade handoff from mutating the ordinary queue after CRA takes ownership. Use an internal CRA-scoped audio-engine exclusion, not changes to saved preferences or global runtime audio settings.

The plan explicitly covers the audio-thread staging/mix/commit boundaries, delayed GUI handoff consumption, and every CRA exit path. A deterministic focused host test is required. If that test or the necessary synchronization cannot be implemented within the authorised files without a broad audio-engine refactor, return to Plan.

## Next action

Await explicit approval of the proposed TASK.md. Do not implement before approval.

## Near-term sequence

1. Implement and independently checkpoint the CRA-local crossfade exclusion / pending-handoff race fix.
2. Keep gapless deferred; then complete remaining M1 playback safeguards before moving to Fast Scan and preparation core.
3. Schedule target firmware and physical TempoTec V1 validation in the appropriate verification milestone.

## Known unknowns / risks

- The pending-handoff race is source-derived and has not been reproduced dynamically.
- The exact audio-thread synchronization needed to cancel an already-open incoming crossfade must be verified in Work; a simple staged-path clear or one-time mutex check is insufficient.
- Emulator tooling was skipped in the successful WASM workflow; Chrome loader boot is not playback-behavior validation.
- Physical TempoTec V1 button behavior, audio playback, and target-device validation remain outstanding.
- Bluetooth, DLNA and SonixLink are not supported CRA control paths in V1; their behavior during CRA is not guaranteed.
