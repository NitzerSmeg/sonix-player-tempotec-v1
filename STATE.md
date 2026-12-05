# Project State

- **Last updated:** 2026-12-04
- **Repository / branch:** NitzerSmeg/sonix-player-tempotec-v1 / `cra-integration`
- **Planning baseline:** `201c3aed2435b4556d6c195363be23339cedd9d6`
- **Current milestone:** M1 — Safe playback foundation
- **Milestone status:** In progress

## Current position

- **Most recently implemented:** CRA-local crossfade exclusion and pending-handoff race prevention at `d9458596f2af96ab122295fa3028d80ffcaef29a`. Independent Checkpoint returned FIX on 2026-12-04: storage-removal releases the CRA exclusion before the audio stop command is established. No acceptance is claimed.
- **Active TASK.md:** FIX — bounded storage-removal gate-release correction required.
- **Latest implementation verification:** [CRA host-test workflow #47459092468](https://github.com/NitzerSmeg/sonix-player-tempotec-v1/actions/runs/47459092468) passed allocation, session and focused crossfade-exclusion tests plus shipped-language translation checks. [WASM/Web Emulator workflow #47459092305](https://github.com/NitzerSmeg/sonix-player-tempotec-v1/actions/runs/47459092305) passed Emscripten compilation, browser/network checks, bundle packaging and Chrome firmware-loader boot. Emulator tooling was skipped. No physical TempoTec V1 button/playback test or target-device validation was performed.

## Current task

Prevent CRA-owned playback from using crossfade and prevent already-pending or in-flight crossfade handoffs from mutating the ordinary queue after CRA takes ownership. The implementation uses an internal CRA-scoped audio-engine gate synchronized by `audio_mutex`, without changing saved preferences or global runtime audio settings.

The gate is enabled before CRA session activation and remains active through Side A, flip wait and Side B. Checkpoint found that the storage-removal path releases it before `audio_stop()` establishes `AUDIO_CMD_STOP`, leaving a narrow in-flight commit race. The focused host test exercises the production audio gate and final handoff commit boundary, staged/pending invalidation, delayed consumption, gate persistence across the cassette flip, and ordinary-mode restoration; it does not cover the production storage-removal ordering.

## Next action

Return to Work for the bounded storage-removal correction recorded in TASK.md. Keep the gate active until the audio stop command/barrier makes a late handoff commit impossible, then rerun focused CRA host tests and relevant workflows. Do not start a successor task.

## Near-term sequence

1. Complete the bounded storage-removal gate-release FIX and return for independent Checkpoint.
2. After ACCEPT, start a fresh Plan for the next bounded M1 task.
3. Keep gapless deferred; schedule target firmware and physical TempoTec V1 validation in the appropriate verification milestone.

## Known unknowns / risks

- Storage-removal gate-release race found during independent Checkpoint; see TASK.md. The pending-handoff race was source-derived and has not been reproduced on physical hardware; the host test deterministically exercises the production final-commit boundary.
- Emulator tooling was skipped in the successful WASM workflow; Chrome loader boot is not playback-behavior validation.
- Physical TempoTec V1 button behavior, audio playback and target-device validation remain outstanding.
- Bluetooth, DLNA and SonixLink are not supported CRA control paths in V1; their behavior during CRA is not guaranteed.
