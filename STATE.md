# Project State

- **Last updated:** 2026-12-04
- **Repository / branch:** NitzerSmeg/sonix-player-tempotec-v1 / `cra-integration`
- **Planning baseline:** `660776bf5f5d776e2e7f418cc9e03abf9b58d6c9`
- **Current milestone:** M1 — Safe playback foundation
- **Milestone status:** In progress

## Current position

- **Most recently accepted:** CRA-local crossfade exclusion and pending-handoff race prevention, including the storage-removal ordering correction at `f08a1bc797473fabcbc6648e907d049c3a82a25e` and regression test at `c2dd953b6cd30884f92959ec5dc7ed039a98107c`. Independent Checkpoint ACCEPT recorded 2026-12-04.
- **TASK.md:** Approved active task — Hide Progress Seek Control During CRA Flip Wait.
- **Latest implementation verification:** [CRA host-test workflow #47461154956](https://github.com/NitzerSmeg/sonix-player-tempotec-v1/actions/runs/47461154956) passed allocation, session and focused crossfade-exclusion tests plus shipped-language translation checks. [WASM/Web Emulator workflow #47461155090](https://github.com/NitzerSmeg/sonix-player-tempotec-v1/actions/runs/47461155090) passed Emscripten compilation, browser/network checks, bundle packaging and Chrome firmware-loader boot for the final production-source change; subsequent change was test-only. Emulator tooling was skipped. No physical TempoTec V1 button/playback test or target-device validation was performed.

## Current task

Hide the ordinary progress/seek indicator and display the dedicated Continue control in its place during CRA `WAITING_FOR_FLIP`. The hidden slider must not remain touch-accessible. Restore the progress indicator when Side B begins.

The approved task is limited to the Now Playing UI and a narrowly scoped local safeguard if needed. Do not add a global `device_state_seek()` restriction or alter Bluetooth, DLNA or SonixLink behavior. See TASK.md for authorised files and the done check.

## Next action

Implement the approved flip-wait progress-control visibility change, add focused regression coverage, and run the scoped CRA verification. Work must be independently checkpointed; no self-acceptance.

## Known unknowns / risks

- The storage-removal ordering correction and its regression passed host CI; the WASM workflow built the final commit. See TASK.md for evidence and limitations. The pending-handoff race was source-derived and has not been reproduced on physical hardware; host tests exercise the production final-commit boundary.
- Emulator tooling was skipped in the successful WASM workflow; Chrome loader boot is not playback-behavior validation.
- Physical TempoTec V1 button behavior, audio playback and target-device validation remain outstanding.
- Bluetooth, DLNA and SonixLink are not supported CRA control paths in V1; their behavior during CRA is not guaranteed.
