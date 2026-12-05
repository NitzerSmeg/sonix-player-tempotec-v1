# TASK.md — Hide Progress Seek Control During CRA Flip Wait

**Status:** APPROVED — ready for Work  
**Stage:** M1 — Safe playback foundation  
**Repository:** NitzerSmeg/sonix-player-tempotec-v1  
**Branch:** `cra-integration`  
**Planning baseline:** `660776bf5f5d776e2e7f418cc9e03abf9b58d6c9`

## Objective

During CRA `WAITING_FOR_FLIP`, hide the ordinary progress/seek indicator and show the dedicated Continue control in its place. The progress indicator must not be touch-accessible during the wait. Restore it when Side B playback begins.

This enforces the approved V1 rule that only dedicated Continue starts Side B, without changing remote seek behavior.

## Approved behavior and constraints

1. During ordinary playback, retain the existing progress indicator and normal seeking behavior.
2. During `WAITING_FOR_FLIP`, hide the progress/seek indicator and present the dedicated Continue control in its place.
3. The hidden slider must not receive touchscreen input; do not rely on visual occlusion alone if the LVGL event target remains active.
4. Continue remains the only supported action that starts Side B and must start it exactly once.
5. Restore the progress indicator when Side B starts; retain normal seek behavior thereafter.
6. Preserve existing CRA Next/Previous abort behavior and Play/Pause flip-wait protection.
7. Do not change Bluetooth, DLNA or SonixLink seek behavior. In particular, do not add a global seek rejection in `device_state_seek()` that would affect those callers.
8. Keep the existing audio-input recorder and unrelated Now Playing behavior untouched.

## Source-derived reason

At the inspected branch state, the Now Playing progress slider is wired to `device_state_seek()`. While CRA waits for the flip, audio is stopped; the stopped-track recovery path in `device_state_seek()` can reload the current metadata file and restart Side A. A global guard at that function would also affect remote callers, including DLNA and SonixLink. The approved fix is therefore local to the Now Playing UI: remove the slider from the active touch/layout path while Continue is displayed. Add a narrow local safeguard only if source inspection demonstrates that visibility changes alone do not prevent the callback.

## Authorised files

- `sonix-player/src/gui/nowplaying/player.c`
- `sonix-player/src/system/playback/device_state.c` — only for a narrowly scoped CRA/local-UI safeguard if required; no global restriction of remote seek callers.
- `sonix-player/tests/test_cra_flip_wait_seek.c` — focused regression coverage; create or adapt as source/test structure requires.
- `sonix-player/tests/Makefile`

No other files are authorised without returning to Plan. Documentation changes for this task are already recorded in the approved V1 handoff and current technical handoff.

## Done check

1. Normal playback shows the progress indicator and supports ordinary seeking.
2. In `WAITING_FOR_FLIP`, the progress indicator is hidden and cannot be activated by touchscreen input; Continue is visible and accessible in its place.
3. Continue starts Side B exactly once; the progress indicator returns after Side B begins.
4. A regression test covers the flip-wait seek/touch path and proves it cannot restart Side A or bypass the wait.
5. Existing Play/Pause and Next/Previous CRA behavior remains intact.
6. The change does not introduce a global seek restriction or alter DLNA/SonixLink/Bluetooth behavior.
7. `make cra` and the CRA host-test workflow pass.
8. The WASM firmware build/loader workflow and target firmware build are run where the repository's available CI supports them; report exact results and limitations. Do not equate loader boot with playback-behavior validation.
9. No physical-device validation is claimed unless actually performed.

## Work reporting

Report exact files changed, implementation approach, tests actually run and results, workflow links, and remaining device-validation limits. Work remains checkpoint-pending until an independent Checkpoint session reviews the diff and evidence. Do not self-accept.
