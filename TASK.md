# TASK.md — Exclude Crossfade and Pending Handoff During CRA

**Status:** ACCEPTED — independent Checkpoint completed 2026-12-04  
**Stage:** M1 — Safe playback foundation  
**Repository:** NitzerSmeg/sonix-player-tempotec-v1  
**Branch:** `cra-integration`  
**Planning baseline:** `201c3aed2435b4556d6c195363be23339cedd9d6`

## Objective

Enforce the approved V1 rule that crossfade is never used by CRA, and close the race in which an already-committed or in-flight audio-thread crossfade handoff can later be consumed as an ordinary queue transition after CRA takes playback ownership.

The change must be CRA-scoped. It must not modify saved fade preferences, fade mode/duration, or any global runtime audio setting.

## Approved behavior and constraints

1. While CRA owns playback—including Side A, flip wait and Side B—no CRA track may be staged for or transitioned by crossfade.
2. CRA start must establish the exclusion before its first managed track is started.
3. A staged path and any already-pending ordinary handoff must be invalidated atomically with enabling the exclusion.
4. An audio-thread crossfade that was opened or is progressing but has not yet committed must not commit a handoff after CRA exclusion takes effect.
5. A delayed GUI handoff callback after CRA takes ownership must not advance the ordinary queue, replace current metadata, persist a queue change, or otherwise mutate playback ownership.
6. Attempts to stage crossfade while CRA exclusion is active must be ignored.
7. Keep exclusion active through `WAITING_FOR_FLIP`; only dedicated Continue starts Side B, and Continue does not release exclusion.
8. Release exclusion on every CRA exit path, including normal completion, explicit abort, Stop, storage removal, and failed CRA start. Release it only after the CRA-owned session and playback cleanup/restoration are complete.
9. Preserve ordinary non-CRA crossfade staging, mixing, handoff, queue advancement and persistence behavior.
10. Do not change saved preferences or global runtime audio settings. Do not call fade-setting APIs to implement the exclusion.
11. Gapless remains deferred. Do not add remote-control restrictions, alter Bluetooth/DLNA/SonixLink behavior, modify the audio-input recorder, or expand into unrelated playback cleanup.

## Source-derived problem statement

- `device_state_sync_crossfade()` suppresses staging while CRA is active, and CRA start/track transitions invalidate the staged path.
- `audio_clear_crossfade_next()` currently clears only the staged path; it does not clear `xfade_handoff_pending`.
- `xfade_commit_handoff()` sets the pending handoff under `audio_mutex`, while `device_state_take_crossfade_handoff()` consumes it and commits queue/metadata/persistence changes without checking CRA ownership.
- The mixer can have an incoming crossfade open before its final handoff commit. Clearing the staged path alone is not sufficient to prevent that in-flight path from committing.
- The player consumes handoffs from both a posted GUI callback and its regular progress poll. A callback may therefore run after CRA start even if it was posted before CRA start.

This is a bounded follow-up to the accepted crossfade/transport audit, not a repeat of that audit.

## Proposed implementation approach

- Add a dedicated CRA crossfade-exclusion control in the audio engine, protected by the same synchronization used for staged paths and handoff commits. It is an internal ownership guard, not an audio preference or user setting.
- Enabling it must atomically reject future staging and clear both staged and pending handoff state.
- Check the guard when taking a staged path, while an incoming crossfade is open/progressing, and again at the final handoff commit under the same lock. An in-flight incoming transition must be abandoned safely rather than committed.
- Make CRA start enable the guard before activating/starting the CRA playback session; if session start fails, roll the guard back.
- Keep the guard set across all CRA states. Release it only after every terminal cleanup/restoration path has completed.
- Retain a defensive CRA ownership check at the device-state handoff consumer so a stale or unexpectedly surviving callback cannot commit ordinary queue changes during CRA.
- Establish and document the lock/order and audio-thread synchronization protocol. Do not assume that clearing the staged path or taking `audio_mutex` once is sufficient to cancel work already in progress.

If source inspection shows that a correct audio-thread barrier or deterministic test requires files outside the authorised list below, stop and return to Plan rather than broadening scope.

## Authorised files

- `sonix-player/src/system/audio/audio.c`
- `sonix-player/src/system/audio/audio.h`
- `sonix-player/src/system/playback/device_state.c`
- `sonix-player/src/system/playback/device_state.h`
- `sonix-player/tests/test_cra_crossfade.c` (new focused host test)
- `sonix-player/tests/Makefile`
- `.github/workflows/cra-host-tests.yml` (include relevant audio paths in workflow filters and run the focused test through `make cra`)

No other files are authorised without returning to Plan.

## Done check

1. CRA exclusion is active before the first CRA-managed track starts.
2. A staged crossfade is cleared when exclusion begins and cannot be restaged while CRA is active.
3. A pending handoff that exists before CRA start is discarded; a queued/delayed handoff callback cannot mutate the ordinary queue, current metadata, or queue persistence after CRA owns playback.
4. An in-flight incoming crossfade that has not committed when exclusion begins is abandoned and cannot later publish a handoff.
5. The exclusion remains active through Side A, `WAITING_FOR_FLIP`, Continue and Side B.
6. Normal completion, abort, Stop, storage removal and failed start all release the exclusion after cleanup; no exit path leaves ordinary crossfade permanently disabled.
7. Ordinary non-CRA crossfade still stages, mixes, commits and advances the queue as before.
8. No saved fade preference, fade mode/duration, or global runtime audio setting is changed.
9. A deterministic focused host test covers pre-existing staged state, pending handoff, the in-flight-before-commit interleaving, delayed consumption, CRA lifecycle release and ordinary-mode behavior. If the test cannot exercise the relevant interleaving without a broad audio-engine refactor, stop and return to Plan.
10. `make cra` and the CRA host-test workflow pass.
11. The WASM firmware build/loader workflow passes for the changed source. Report whether emulator tooling itself ran; do not equate loader boot with playback-behavior validation.
12. No physical-device validation is claimed unless actually performed.

## Work result

Implementation tip: `d9458596f2af96ab122295fa3028d80ffcaef29a`.

- Added a CRA-only audio-engine exclusion guarded by `audio_mutex`. Enabling it atomically sets the gate and clears both the staged path and pending handoff; staging and handoff consumption reject while gated.
- The audio thread checks exclusion before staging is consumed, on each mix step, immediately after opening an incoming decoder, and again under `audio_mutex` at the final handoff commit. A rejected in-flight transition is closed without publishing a handoff.
- CRA start enables exclusion before session activation and rolls it back on failed start. The gate remains set through Side A, flip wait and Side B; normal completion, abort, Stop and storage removal release it after their cleanup/restoration paths.
- The GUI handoff consumer defensively discards stale handoffs while CRA owns playback.
- No fade-setting API, saved preference, fade mode/duration, gapless behavior, remote-control path or recorder code was changed.

## Verification and reporting

Report exact files changed, the synchronization/lock protocol, tests actually run, workflow run links and their limitations. Do not change V1 scope, user preferences, global runtime audio settings, gapless behavior, or unsupported remote-control paths.

- CRA host tests: [run #47459092468](https://github.com/NitzerSmeg/sonix-player-tempotec-v1/actions/runs/47459092468) passed allocation, session and focused crossfade-exclusion tests, plus shipped-language translation checks.
- WASM/Web Emulator: [run #47459092305](https://github.com/NitzerSmeg/sonix-player-tempotec-v1/actions/runs/47459092305) passed Emscripten compilation, browser/network checks, bundle packaging and Chrome firmware-loader boot. Emulator tooling was skipped; loader boot is not playback-behavior validation.
- No physical TempoTec V1 validation or audio playback test was performed.

## Independent Checkpoint — FIX (2026-12-04)

**Outcome:** FIX. No acceptance is granted.

**Finding:** `device_state_note_storage_gone()` aborts the CRA session, invalidates crossfade staging, and releases `cra_crossfade_excluded` before issuing an audio stop. The function's own contract says it is called just before stopping playback. `audio_stop()` is the operation that sets `AUDIO_CMD_STOP` under `audio_mutex`. Between the early gate release and that stop command, an already-open in-flight crossfade can pass its final commit check and publish a handoff after CRA ownership has been dropped. This violates approved behavior item 8 and Done check 6.

**Required bounded correction:** Keep CRA crossfade exclusion active until the storage-removal path has synchronously established the audio stop command (or an equivalent barrier that makes a later crossfade commit impossible). Preserve the existing storage-removal semantics and do not broaden the task. Add or adjust a focused regression test that covers this ordering if it can be done within the authorised files.

**Evidence reviewed:** Source at implementation tip `d9458596f2af96ab122295fa3028d80ffcaef29a`; `device_state_note_storage_gone()` in `device_state.c`; `audio_stop()` in `audio.c`. CRA host workflow [#47459092468](https://github.com/NitzerSmeg/sonix-player-tempotec-v1/actions/runs/47459092468) succeeded. WASM workflow [#47459092305](https://github.com/NitzerSmeg/sonix-player-tempotec-v1/actions/runs/47459092305) succeeded; emulator tooling was skipped and Chrome loader boot is not playback validation. No physical-device validation was performed.

**Scope of this Checkpoint:** Source review and CI evidence only. No source code changed in this Checkpoint.

## Approval gate

Project-owner approval received on 2026-12-04. Work was authorised and implemented, but independent Checkpoint returned FIX. Return to Work for the bounded correction; do not start a successor task.


## Work follow-up — storage-removal ordering correction

Implementation commits:
- `f08a1bc797473fabcbc6648e907d049c3a82a25e` — issue the audio stop before releasing the CRA crossfade gate on storage removal.
- `ffaa37cfd2b736547857a87e4b3ceefda23d8947` — add a focused regression for stop-before-release ordering.

The CRA branch of `device_state_note_storage_gone()` now calls `audio_stop()` while the CRA exclusion is still active. `audio_stop()` publishes `AUDIO_CMD_STOP` and clears staged/pending handoff state under `audio_mutex`; only after it returns is the exclusion released. Thus an already-open incoming crossfade either sees the gate before the stop or sees the STOP command at its final commit boundary after release. The external storage-removal caller may still issue its existing stop; that duplicate stop is idempotent and preserves the existing caller contract.

The focused host test mirrors the production ordering, verifies the stop command is established before gate release, and verifies an in-flight handoff cannot commit afterwards. The test stubs the unrelated Subsonic cancellation hook needed when linking the production `audio_stop()` function.

**Files changed in this follow-up:** `sonix-player/src/system/playback/device_state.c`; `sonix-player/tests/test_cra_crossfade.c`. No other source or settings changed.

**Verification after correction:**
- CRA host tests [run #47461154956](https://github.com/NitzerSmeg/sonix-player-tempotec-v1/actions/runs/47461154956) passed on final test commit `c2dd953b6cd30884f92959ec5dc7ed039a98107c`: `make cra` (allocation, session and crossfade-exclusion tests) and shipped-language translation checks.
- WASM/Web Emulator [run #47460860098](https://github.com/NitzerSmeg/sonix-player-tempotec-v1/actions/runs/47460860098) passed on production-source commit `f08a1bc797473fabcbc6648e907d049c3a82a25e`. The only subsequent change before the final host-test commit was test-harness isolation; no production source changed after the WASM build. Emscripten compilation, browser checks, packaging and Chrome loader boot passed. Emulator tooling was skipped.
- No local build, physical-device test or audio playback test is claimed.
- Earlier host attempts exposed harness-only issues; the final host run above passed after correction.


## Independent Checkpoint — ACCEPT (2026-12-04)

**Outcome:** ACCEPT. The storage-removal ordering defect identified by the prior Checkpoint is corrected.

**Source review:** At the current `cra-integration` branch, `device_state_note_storage_gone()` aborts the CRA session and invalidates crossfade state, then calls `audio_stop()` while the CRA exclusion gate remains enabled, and only then releases the gate. `audio_stop()` publishes `AUDIO_CMD_STOP`, clears staged and pending handoff state, and broadcasts the audio condition while holding `audio_mutex`. The final `xfade_commit_handoff()` checks `audio_command == AUDIO_CMD_STOP` under that same mutex and closes/rejects the incoming transition. Therefore, an in-flight commit either loses to the still-active CRA gate or observes STOP after gate release. Storage-removal semantics remain intact; the caller's subsequent stop is harmlessly redundant.

The review also rechecked CRA start/failure rollback, Side A / flip-wait / Continue / Side B gate lifetime, normal completion and abort restoration ordering, explicit Stop ordering, defensive handoff consumption during CRA, and ordinary crossfade behavior after gate release. The approved scope and preference invariants remain intact.

**Regression and CI evidence:**
- The focused storage-removal host test calls production `audio_stop()`, verifies STOP is published before releasing the gate, and verifies the production final-commit boundary rejects the in-flight handoff after release. It models the production call ordering; the production call site was independently source-reviewed.
- CRA host workflow [#47461154956](https://github.com/NitzerSmeg/sonix-player-tempotec-v1/actions/runs/47461154956) succeeded: `make cra` and shipped-language translation checks passed.
- WASM/Web Emulator workflow [#47461155090](https://github.com/NitzerSmeg/sonix-player-tempotec-v1/actions/runs/47461155090) succeeded on the final test commit: Emscripten compilation, browser/network checks, bundle packaging and Chrome firmware-loader boot passed. Emulator tooling was skipped; loader boot is not playback-behavior validation.
- No physical TempoTec V1 test, target-device validation or audio playback test was performed.

**Scope check:** Comparing implementation baseline `d9458596f2af96ab122295fa3028d80ffcaef29a` with `cra-integration` showed 12 commits ahead, 0 behind. The follow-up diff is limited to `STATE.md`, `TASK.md`, `sonix-player/src/system/playback/device_state.c`, and `sonix-player/tests/test_cra_crossfade.c`; no unauthorised source file was changed.

**Checkpoint conclusion:** The required correction and acceptance checks are satisfied. This task is accepted. No successor Plan or implementation has been started.
