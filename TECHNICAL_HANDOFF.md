# CRA Current Technical Handoff

> This is the methodology-era record of verified implementation facts and technical continuation notes. It must distinguish source inspection from tested behavior. The approved V1 scope remains in [CRA_TECHNICAL_HANDOFF_V1.md](CRA_TECHNICAL_HANDOFF_V1.md); this file does not amend that scope.

- **Repository:** NitzerSmeg/sonix-player-tempotec-v1
- **Branch:** `cra-integration`
- **Baseline inspected:** `5ec420fd2b8b8bea689ddbc0791c375727418856`
- **Last updated:** 2026-12-04

## Verified implementation map at baseline

| Area | Current source evidence | Verification level |
|---|---|---|
| Cassette allocation | `sonix-player/src/system/playback/cra.c/.h` | Source present; host test previously passed on an earlier commit |
| Manual-flip session | `cra_session.c/.h`; states IDLE, PLAYING_SIDE_A, WAITING_FOR_FLIP, PLAYING_SIDE_B, COMPLETE | Source and dedicated host tests present |
| Playback controller | CRA start/continue/track-finished/abort APIs in `device_state.c/.h` | Source present; lifecycle safety still to be audited |
| Now Playing | Flip prompt and dedicated Continue control in `gui/nowplaying/player.c` | Source present; physical layout/device behavior unverified |
| Fast Scan and preparation UI | No completed implementation verified in the current authoritative V1 handoff | Not verified / reported outstanding |

## CI evidence

GitHub Actions run [47294849054](https://github.com/NitzerSmeg/sonix-player-tempotec-v1/actions/runs/47294849054) completed successfully at commit `825cb26cfb4481b3e69ffe7359722926320267a2`. Its job ran the CRA allocation/session host tests and checked flip-prompt translation keys. It predates the current baseline and does not prove full firmware compilation or device behavior.

## Current audit — playback-context preservation

**Audit scope:** source inspection of `device_state.c/.h`, `playlist.c/.h`, `cra_session.c/.h`, `test_cra_session.c`, and the authoritative V1 handoff. This is not an end-to-end runtime test.

### Findings

1. **CRA owns a private track sequence.** `cra_session_start()` validates and duplicates each supplied path with `strdup()`; transitions and Continue read from that private array. `cra_session_abort()` and `cra_session_destroy()` free it. See `cra_session.c` and the `cra_session_t` contract in `cra_session.h`.

2. **Starting CRA does not replace or clear the active playlist queue.** `device_state_cra_start()` snapshots only the current playback file, position and audio status, starts the private session, invalidates crossfade staging, and calls `device_state_play_managed_file_at()`. It does not call `playlist_clear()`, `playlist_load_paths()`, `playlist_load_paths_ordered()`, `playlist_load_index()`, or any queue-edit API. The managed-file function calls `load_and_play_at_internal(..., false)`; the false flag suppresses `queue_persist()`. See `device_state.c` and `device_state.h`.

3. **CRA track changes and Continue also leave the queue alone.** `device_state_cra_track_finished()` either starts the next private CRA path through the managed-file function, leaves audio stopped while waiting for the flip, or restores the previous playback context at completion. `device_state_cra_continue()` starts the first Side B path through the same managed-file function. Neither function edits the playlist queue.

4. **Abort and normal completion restore playback, not a queue snapshot.** `cra_restore_previous_playback()` reloads the previously current file at its captured position and restores the captured playing/paused state. A previously stopped track is loaded paused at position zero (the source comment says this preserves the normal Play-from-beginning behavior). If there was no restorable current file, it calls `audio_stop()`. The ordinary queue does not need reconstruction in this implementation because the inspected CRA path does not replace it.

5. **The current queue's in-memory structure is therefore left intact by the inspected CRA controller path.** Since CRA does not call playlist mutation APIs, its type/source handle, entry set, order, current queue index and playback mode are not changed by CRA start, internal track transitions, Continue, completion or abort. This is source-level reasoning from the call paths, not a dedicated integration test. The controller snapshots no queue metadata; it relies on the queue remaining untouched.

6. **Queue persistence and remembered playback state are protected during CRA.** Managed CRA loads suppress `queue_persist()`. `device_state_remember_note()` returns while CRA is active, and `device_state_remember_flush()` likewise skips writing the temporary CRA track/bookmark during an active session. Thus the inspected paths do not persist CRA tracks as the user's queue position or remembered track. See `device_state.c`.

7. **Saved manual playlists are distinct from the active playback queue.** The inspected `playlist.c` queue APIs build or mutate the current playback queue; the CRA controller does not call those APIs, and no saved-manual-playlist mutation is present in the inspected CRA path. Existing manually created playlist definitions are not modified by the CRA controller path. Do not clear, rewrite, reorder or delete saved manual playlists as part of CRA cleanup.

8. **User clarification recorded:** It is acceptable for CRA to clear the active playback queue after a session, but it is not required by the current implementation and must never affect existing manually created playlists. The current inspected implementation leaves the active queue intact. If a later design chooses to clear it, that must be an explicit active-queue-only operation; saved playlist definitions must remain untouched.

### Context limits and open verification

- `device_state_cra_start()` rejects an already-active CRA session, active radio playback and DLNA-owned playback. The captured playback context is only current file, position and status; there is no general snapshot of every possible playback source or UI state.
- When there is no restorable local current file, completion/abort calls `audio_stop()`. The exact UX for starting CRA from an otherwise empty/stopped context should be checked in the eventual launch flow.
- The pure `test_cra_session.c` tests private path sequencing, manual flip gating, validation and abort/reuse. It does not exercise `device_state_cra_start()`, the real playlist module, queue persistence, saved manual playlist storage, or audio restoration.
- The authorised audit did not inspect the GUI caller of `device_state_cra_track_finished()`; caller ordering and integration with all ordinary completion cases remain to be verified before claiming end-to-end queue safety.
- This inspection does not establish crossfade/gapless correctness, full firmware compilation, or physical-device behavior.

**Audit conclusion:** At the inspected controller level, CRA does not replace or clear the active playback queue and does not modify saved manual playlists. It temporarily changes the playing file while preserving the previous current-file/position/status tuple for restoration. The user's acceptance of optional active-queue clearing does not weaken the invariant that saved manual playlists remain unchanged.

## Known validation limits

- No successful target firmware build has been verified for the current baseline in this handoff.
- No physical TempoTec V1 validation has been verified.
- Host tests cover pure allocation/session behavior, not the full device-state/audio integration.
