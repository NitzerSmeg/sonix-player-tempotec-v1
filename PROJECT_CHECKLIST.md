# CRA Project Checklist and Verification Record

This is the current methodology-era progress record. It records tasks accepted through the Plan / Work / human verification / Checkpoint workflow. It does not replace or rewrite the retained [legacy CRA_V1_CHECKLIST.md](CRA_V1_CHECKLIST.md).

## Status definitions

- **Not started**
- **In progress**
- **Blocked**
- **Implemented — verification pending**
- **Verified / accepted**
- **Deferred**
- **Superseded**

## Accepted task history

| Date | Task | Milestone | Checkpoint | Commit |
|---|---|---|---|---|
| 2026-12-04 | Audit CRA playback-context preservation | M1 | ACCEPT | `da69727db3c69ff77a6d9a735351ab441b86507e` |
| 2026-12-04 | Audit CRA crossfade, gapless and transport boundaries; record clarified V1 decisions | M1 | ACCEPT | `bbf5900520eeb473d839d7e4a3ea2177c92342ef` |
| 2026-12-04 | Preserve active cassette side on Next/Previous abort, including held-button scrub path | M1 | ACCEPT | `1ec1247a19feedeed3c7221a858336d0d888ffa5` |
| 2026-12-04 | Exclude crossfade and pending handoff during CRA, including storage-removal stop ordering | M1 | ACCEPT | `c2dd953b6cd30884f92959ec5dc7ed039a98107c` |

## Verification evidence

| Date | Commit SHA | Check / workflow | Actual result and limitations |
|---|---|---|---|
| 2026-12-04 | `bbf5900520eeb473d839d7e4a3ea2177c92342ef` | Independent documentary checkpoint | ACCEPT. Reviewed the completed audit against the inspection-only TASK.md done check and the approved V1 handoff; verified that the audit commit's clarification diff changes only `TECHNICAL_HANDOFF.md` (21 additions, 7 deletions). Source paths/symbols, conclusions, user decisions and verification limits are recorded. Software build/runtime tests were not applicable because this task made no executable changes; no runtime behavior is thereby verified. |
| 2026-12-04 | `1ec1247a19feedeed3c7221a858336d0d888ffa5` | Independent implementation checkpoint; [CRA host tests run #47452136635](https://github.com/NitzerSmeg/sonix-player-tempotec-v1/actions/runs/47452136635); [WASM/Web Emulator run #47452136766](https://github.com/NitzerSmeg/sonix-player-tempotec-v1/actions/runs/47452136766) | ACCEPT. Source review covered side capture before abort cleanup, retained restart intent, explicit Side A/Side B session starts, player/device navigation guards, and the physical long-hold scrub/commit suppression path. CRA host tests passed, including allocation/session tests and shipped-language flip-prompt translation checks. WASM workflow passed Emscripten compilation, streaming-navigation/browser-network checks, bundle packaging and Chrome firmware-loader boot test. Emulator tooling was skipped; this was not a playback-behavior emulator test. No physical TempoTec V1/button test or target-device validation was performed. |

| 2026-12-04 | `c2dd953b6cd30884f92959ec5dc7ed039a98107c` | Independent implementation Checkpoint; [CRA host tests run #47461154956](https://github.com/NitzerSmeg/sonix-player-tempotec-v1/actions/runs/47461154956); [WASM/Web Emulator run #47461155090](https://github.com/NitzerSmeg/sonix-player-tempotec-v1/actions/runs/47461155090) | ACCEPT. Independently verified that storage removal calls production `audio_stop()` while the CRA gate is still active, then releases the gate; `audio_stop()` publishes STOP and clears pending handoff state under `audio_mutex`, and the final handoff commit rejects STOP under that same mutex. Rechecked CRA lifecycle release paths, delayed handoff defense, ordinary-mode crossfade restoration and scope. The focused host regression exercised production `audio_stop()` and the production final-commit boundary while modelling the storage-removal order. Host tests and translations passed. Final WASM build, browser/network checks, bundle packaging and Chrome loader boot passed; emulator tooling was skipped. No physical-device playback or target-device validation was performed. |


## Deferred items and risks

- Gapless is optional and deferred; it must not delay V1.
- Bluetooth, DLNA and SonixLink are not supported CRA control paths in V1; leave their behavior unchanged unless a later approved task requires otherwise.
- The accepted Next/Previous implementation has CI build/host-test evidence and source review, but no physical-device button test; emulator tooling was skipped.
- No successful target TempoTec V1 firmware/device validation or physical playback test has been recorded.

## Architecture review log

| Date / milestone or accepted-task count | Findings | Approved follow-up |
|---|---|---|
| 2026-12-04 / M1 | Next/Previous abort now preserves the active cassette side and restarts at that side's first allocated track after manual re-setup; held physical-button scrub path is guarded by a suppression latch until release. | Crossfade exclusion and pending-handoff race task was subsequently implemented and accepted; plan the next bounded M1 task. |
| 2026-12-04 / M1 | CRA-local crossfade exclusion now invalidates staged/pending handoffs, rejects in-flight commits, and keeps the storage-removal gate active until STOP is published under `audio_mutex`. | Continue with a fresh Plan; physical-device validation remains outstanding. |
| 2026-12-04 / M1 | Approved follow-up: hide the Now Playing progress/seek indicator and display dedicated Continue during `WAITING_FOR_FLIP`, preventing local touchscreen seek access without changing remote seek paths. | Implement the scoped UI change and regression test; checkpoint independently. |
