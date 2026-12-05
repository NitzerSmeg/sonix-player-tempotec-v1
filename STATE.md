# Project State

- **Last updated:** 2026-12-04
- **Repository / branch:** NitzerSmeg/sonix-player-tempotec-v1 / `cra-integration`
- **Planning baseline:** `201c3aed2435b4556d6c195363be23339cedd9d6`
- **Current milestone:** M1 — Safe playback foundation
- **Milestone status:** In progress

## Current position

- **Most recently accepted:** CRA-local crossfade exclusion and pending-handoff race prevention, including the storage-removal ordering correction at `f08a1bc797473fabcbc6648e907d049c3a82a25e` and regression test at `c2dd953b6cd30884f92959ec5dc7ed039a98107c`. Independent Checkpoint ACCEPT recorded 2026-12-04.
- **TASK.md:** Accepted — Exclude Crossfade and Pending Handoff During CRA. No active implementation task remains.
- **Latest implementation verification:** [CRA host-test workflow #47461154956](https://github.com/NitzerSmeg/sonix-player-tempotec-v1/actions/runs/47461154956) passed allocation, session and focused crossfade-exclusion tests plus shipped-language translation checks. [WASM/Web Emulator workflow #47461155090](https://github.com/NitzerSmeg/sonix-player-tempotec-v1/actions/runs/47461155090) passed Emscripten compilation, browser/network checks, bundle packaging and Chrome firmware-loader boot for the final production-source change; subsequent change was test-only. Emulator tooling was skipped. No physical TempoTec V1 button/playback test or target-device validation was performed.

## Current task

Prevent CRA-owned playback from using crossfade and prevent already-pending or in-flight crossfade handoffs from mutating the ordinary queue after CRA takes ownership. The implementation uses an internal CRA-scoped audio-engine gate synchronized by `audio_mutex`, without changing saved preferences or global runtime audio settings.

The gate is enabled before CRA session activation and remains active through Side A, flip wait and Side B. The storage-removal path now calls `audio_stop()` while the gate remains active, then releases the gate only after `AUDIO_CMD_STOP` is published under `audio_mutex`. A focused host regression models this stop-before-release ordering and rejects a late in-flight commit. Final CRA host tests and the WASM build/loader workflow passed; emulator tooling was skipped.

## Next action

Independent Checkpoint ACCEPT completed 2026-12-04. The source review confirmed the storage-removal path publishes `AUDIO_CMD_STOP` through `audio_stop()` under `audio_mutex` before releasing the CRA gate; final handoff commit rejects STOP. Verification is recorded in TASK.md and PROJECT_CHECKLIST.md. No active task remains; start a fresh Plan.

## Near-term sequence

1. Start a fresh Plan for the next bounded M1 task.
2. Keep gapless deferred; schedule target firmware and physical TempoTec V1 validation in the appropriate verification milestone.

## Known unknowns / risks

- The storage-removal ordering correction and its regression passed host CI; the WASM workflow built the final commit. See TASK.md for evidence and limitations. The pending-handoff race was source-derived and has not been reproduced on physical hardware; host tests exercise the production final-commit boundary.
- Emulator tooling was skipped in the successful WASM workflow; Chrome loader boot is not playback-behavior validation.
- Physical TempoTec V1 button behavior, audio playback and target-device validation remain outstanding.
- Bluetooth, DLNA and SonixLink are not supported CRA control paths in V1; their behavior during CRA is not guaranteed.
