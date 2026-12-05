# TASK.md — Preserve Cassette Side on Next/Previous Abort

**Status:** Completed — Checkpoint ACCEPT (2026-12-04)  
**Stage:** M1 — Safe playback foundation  
**Repository:** NitzerSmeg/sonix-player-tempotec-v1  
**Branch:** `cra-integration`  
**Approved baseline:** `87f1f8aebc2692c1cffa5ea00df53612ea4dbcba`

## Objective

Make Next and Previous during active CRA abort the CRA session without ordinary queue navigation or seeking, while preserving the cassette side active when the command is detected. After manual cassette re-setup, the next explicit CRA start begins at the first allocated track of that preserved side.

## Approved behavior

1. Next and Previous during active CRA are abort commands, not track-navigation or seek commands.
2. Capture the active side before destroying the CRA session. `WAITING_FOR_FLIP` is Side A.
3. Run the common CRA abort cleanup and restore the pre-CRA ordinary playback context.
4. Retain the side as restart intent independently of the destroyed session.
5. Require manual cassette re-setup and a new explicit CRA start.
6. The next successful explicit CRA start consumes the pending intent and starts at the first allocated track of that side: index 0 for Side A, or `side_a_count` for Side B.
7. Do not automatically restart CRA, advance the ordinary queue, seek, or switch sides.
8. If a new CRA start fails, retain the pending side intent for a later successful explicit start.

## Authorised files

- `sonix-player/src/system/playback/device_state.c`
- `sonix-player/src/system/playback/device_state.h`
- `sonix-player/src/system/playback/cra_session.c`
- `sonix-player/src/system/playback/cra_session.h`
- `sonix-player/src/gui/nowplaying/player.c`
- `sonix-player/tests/test_cra_session.c`

Additional files require returning to Plan.

## Implementation requirements

- Provide one navigation-abort entry point that captures side before common abort cleanup.
- Route device-state Next/Previous and player Next/Previous input paths through it before seek, audiobook skip, or queue handling.
- Add a CRA-session start operation that can explicitly start at Side A or the first allocated Side B track while retaining normal EOF and completion behavior.
- Keep non-CRA Next, Previous, Previous-to-seek, and seek behavior unchanged.
- Preserve playback-context restoration, saved preferences and global runtime audio settings.
- Leave the audio-input recorder untouched.

## Exclusions

- Crossfade pending-handoff race fix (separate M1 task).
- Gapless changes.
- Bluetooth, DLNA and SonixLink restrictions.
- CRA launch/source-selection/preparation UI, Fast Scan or allocation changes.
- Repeating the accepted playback-context or crossfade/transport audits.

## Done check

1. Next during active Side A aborts without queue advance.
2. Previous during active Side A aborts without queue advance or seek, including when playback position exceeds three seconds.
2a. A physical Next/Previous held into the seek/scrub path aborts CRA on its first seek step and suppresses subsequent repeat steps until release; release must not seek the restored ordinary track.
3. Equivalent behavior during Side B.
4. A command during `WAITING_FOR_FLIP` preserves Side A.
5. Active side is captured before session cleanup.
6. Restart intent survives cleanup and is consumed only by the next successful explicit CRA start.
7. Side A restart begins at its first allocated track; Side B restart begins at index `side_a_count`.
8. No automatic CRA restart or side transition occurs.
9. Ordinary playback-context restoration remains intact.
10. Non-CRA navigation and Previous-to-seek behavior remain unchanged.
11. Focused session tests cover Side A and Side B starts, natural completion, abort and reuse.
12. No saved preferences or global runtime audio setting changes.

## Verification

- Run `make cra` in `sonix-player/tests` (or the repository CRA host-test workflow).
- Verify the physical long-hold route through `device_state_scrub_by()` and `device_state_scrub_commit()` by source review and the full firmware/host build; do not claim a physical-button test unless performed.
- Report exact files and checks actually run.
- Do not claim target firmware, emulator or physical-device validation unless performed.

## Completion

**Checkpoint: ACCEPT — 2026-12-04**

Independent review accepted the implementation against the approved behavior and done check.

- Initial implementation: `a850e9347f1a144caf3c2e7942a66746ad5a2a63`.
- Held-button scrub-path fix: `1ec1247a19feedeed3c7221a858336d0d888ffa5`.
- Reviewed the side capture before common abort cleanup, retained restart intent, successful explicit-start consumption, Side A/Side B start indices, navigation guards, and scrub suppression through release.
- CRA host-test workflow #47452136635: passed.
- WASM/Web Emulator workflow #47452136766: passed, including Emscripten compile, streaming-navigation/browser-network checks, bundle packaging and Chrome loader boot test.
- Emulator tooling step: skipped. No physical TempoTec V1 button/playback test or target-device validation was performed.
- Non-CRA behavior and unchanged global/saved audio settings were reviewed in the authorised source scope; this does not substitute for physical-device regression testing.

The task is closed. No successor implementation task is authorised; create one only through a fresh Plan session.
