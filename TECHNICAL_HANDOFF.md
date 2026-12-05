# CRA Current Technical Handoff

> This is the methodology-era record of verified implementation facts and technical continuation notes. It must distinguish source inspection from tested behavior. The approved V1 scope remains in [CRA_TECHNICAL_HANDOFF_V1.md](CRA_TECHNICAL_HANDOFF_V1.md); this file does not amend that scope.

- **Repository:** NitzerSmeg/sonix-player-tempotec-v1
- **Branch:** `cra-integration`
- **Baseline inspected:** `660776bf5f5d776e2e7f418cc9e03abf9b58d6c9`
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

## Current audit — crossfade, gapless and transport boundaries

**Audit scope:** source inspection at branch tip `e9a8c5bf49cf67bb783478973fe5d7d90d1a9f7e`. Inspected the approved V1 handoff, active task and agent rules; the playback/audio files named by TASK.md; and the relevant physical-input, Bluetooth, Now Playing, DLNA and SonixLink callers. This is source inspection only, not a runtime or device test.

### Audio settings and persistence

1. **Gapless setting contract.** `main.c` initializes the runtime value from `config_get_int("audio", "gapless", 1)`, so an unset key defaults to enabled and a saved zero remains disabled. `audio_set_gapless()` and `audio_get_gapless()` in `audio.c` only read/write the runtime boolean; they do not persist configuration. `musicsettings_set_gapless_enabled()` is the persistent UI wrapper: it writes `audio.gapless`, calls `config_save()`, then applies the runtime value. CRA must not use that wrapper for temporary behavior.

2. **Fade/crossfade setting contract.** Startup loads `audio.fade` (default false), `audio.fade_mode` (default `AUDIO_FADE_CROSSFADE`) and `audio.fade_seconds` (default 3) in `main.c`. `musicsettings_fade_enabled()` reads the enabled preference; `musicsettings_crossfade_mode()` reads the configured mode; `audio_get_fade_mode()` and `audio_fade_seconds()` expose runtime mode and duration. `audio_crossfade_active()` reports enabled-and-crossfade-mode together, not the enabled bit independently. The Music Settings wrappers persist via `config_set*` and `config_save()`, then call the runtime setters.

3. **Non-persistent runtime path.** `audio_set_fade()`, `audio_set_fade_mode()` and `audio_set_gapless()` only update runtime state in `audio.c`; they do not call configuration persistence. Their Music Settings wrappers do persist. A future CRA implementation can snapshot the enabled preference, mode, duration and gapless runtime value, apply temporary changes through the direct audio APIs only, and restore through those same APIs without changing saved preferences. The current source does not provide a dedicated scoped-settings helper. Do not add a CRA-specific gapless toggle: the V1 handoff explicitly excludes it, and the inspected boundary flow does not need one.

### Crossfade staging and handoff

1. `device_state_sync_crossfade()` in `device_state.c` checks `cra_is_active()` first; while CRA is active it invalidates the staged plan and returns. The function is called by the Now Playing progress poll. `device_state_cra_start()` also calls `device_state_invalidate_crossfade()` before starting the first managed CRA track. Invalidation resets the device-state plan and calls `audio_clear_crossfade_next()`.

2. The audio engine's crossfade mixer (`audio.c`) opens an incoming track only when a staged path exists. Its handoff commit sets `xfade_handoff_pending`, records the handed-off path and changes the audio command/status to the incoming track. Thus ordinary staging is suppressed during CRA, and clearing the staged path prevents a not-yet-opened incoming track from being staged for the CRA session.

3. **Unresolved handoff race.** `audio_clear_crossfade_next()` clears the staged path; it does not clear `xfade_handoff_pending`. `device_state_take_crossfade_handoff()` consumes a pending handoff and commits ordinary queue advancement, metadata and queue persistence, but it has no CRA-active guard. If the playback thread has already committed a crossfade at the instant CRA starts, the later UI consumer can still process that pending handoff. This is a source-derived concurrency risk; it was not reproduced dynamically. The current source therefore does not prove that a crossfade already in progress cannot race CRA start or a side boundary.

4. **Recommendation.** Before claiming the boundary safe, coordinate CRA start with the audio-thread handoff so a pre-existing pending/in-flight handoff is either completed before CRA takes ownership or reliably cancelled/ignored. Add a test for the interleaving; do not rely solely on clearing the staged path or hiding GUI controls.

### Gapless and the Side A boundary

1. `audio.c` holds the PCM after natural EOF when `gapless_enabled` is true (subject to its existing format/output-route and Bluetooth conditions). The playback thread waits up to `GAPLESS_HOLD_MS` (600 ms) for a next track, then releases the held PCM if none arrives. A matching next track can reuse the held PCM; gapless does not independently choose or start a track.

2. `player.c`'s `handle_track_finished()` calls `device_state_cra_track_finished()` before ordinary queue advancement. At the Side A boundary, `device_state_cra_track_finished()` transitions the session to `WAITING_FOR_FLIP`, invalidates crossfade staging and deliberately does not start another track. Therefore the gapless hold has no Side B track to hand over to and expires; Side B remains dependent on `device_state_cra_continue()`. Within a side, CRA's own next-track starts can use the normal audio engine and its existing gapless behavior.

3. This is source-path reasoning, not a hardware measurement. It supports retaining the user's saved gapless preference; it does not prove all audio-thread races or output-device combinations on the TempoTec V1.

### Ordinary transport and remote entry points

1. **Physical buttons and cable remote.** `system/device/system.c` maps the device's physical Prev/Play/Next buttons through the configurable keymap and posts transport actions with `gui_notify_key()`. Defaults are Previous, Play/Pause and Next; users can remap them. Cable/headset media keys and hook-button gestures also post GUI transport keys. A long-held mapped Next/Previous takes a separate scrub path (`device_state_scrub_by()` then `device_state_scrub_commit()`), which ends in `device_state_seek()`.

2. **Common GUI dispatcher and Bluetooth AVRCP/MPRIS.** `gui/shell/gui.c` routes Play/Pause, Next and Previous to `player_key_play_pause()`, `player_key_next()` and `player_key_prev()`. `system/bluetooth/btplayer.c` maps MPRIS Next/Previous/PlayPause/Play/Pause/Stop commands to those same GUI keys. Neither the Bluetooth command mapper nor the common GUI dispatcher checks CRA flip-wait state. Receiver mode forwards those keys to the connected phone instead of local playback when the receiver handles them.

3. **Play/Pause.** `device_state_toggle_play_pause()` explicitly returns stopped without resuming when the session is `CRA_SESSION_WAITING_FOR_FLIP`. This protects the ordinary Play/Pause route at the flip boundary. During other active CRA states it remains an ordinary pause/resume toggle.

4. **Next/Previous.** `device_state_next()` and `device_state_prev()` call `device_state_cra_abort()` whenever CRA is active, then perform ordinary queue navigation. They do not reject commands during `WAITING_FOR_FLIP`. The player Previous handler also seeks to zero rather than calling `device_state_prev()` when the reported position is greater than three seconds. `device_state_seek()` has no CRA wait guard; when audio is stopped it reloads the current metadata file before seeking. At flip wait this can restart the last Side A track. These are confirmed source-level bypasses of the intended indefinite wait, not merely hidden-button concerns.

5. **Now Playing touch paths.** `update_cra_controls()` hides the visible Previous/Next buttons while CRA is active and hides ordinary Play/Pause while waiting, but it is a presentation rule rather than a transport guard. Album Art Max's double-tap sleeve gesture still calls `player_screen_prev()`/`player_screen_next()`; the progress slider remains wired to `device_state_seek()`. Those handlers do not establish a common CRA wait guard.
   - **Approved follow-up:** During `WAITING_FOR_FLIP`, hide the progress/seek slider and display the dedicated Continue control in its place. Restore the slider after Side B starts. Ensure the hidden slider cannot receive touchscreen input. Do not add a global `device_state_seek()` rejection: DLNA and SonixLink also call it, and their behavior is explicitly to remain unchanged by this local UI task.

6. **DLNA.** `gui/wireless/dlna.c` pumps network commands into playback. PLAY calls `device_state_play_list()` (which aborts active CRA); STOP calls `device_state_stop()` (which aborts CRA); SEEK calls the unguarded `device_state_seek()`. PAUSE/RESUME call the ordinary player Play/Pause handler. CRA start rejects playback already owned by DLNA, but that does not guard a DLNA command arriving after CRA has started.

7. **SonixLink.** `gui/wireless/sonixlink.c` applies remote app commands. Next/Previous and Play/Pause use the same player handlers; Stop calls `device_state_stop()`; Seek calls `device_state_seek()`; Play Path and queue-index commands use normal track-selection APIs that abort active CRA. These remote commands are not covered by the Now Playing button visibility changes.

### Findings and implementation recommendations

- The natural Side A completion interception and the gapless hold timeout are consistent with a hard stop at the boundary when no other command intervenes.
- The dedicated Continue control remains the only permitted mechanism for crossing from Side A to Side B. Ordinary Play/Pause must not start Side B.
- A CRA Next or Previous key press is an intentional **abort**, not ordinary queue navigation. On detection, stop CRA playback immediately and retain which cassette side was active at that instant. Require the cassette to be manually set up again, then restart playback on that same side. Do not advance the ordinary queue or automatically switch sides. The exact restart track/position within that side is not specified by this decision and must not be assumed.
- The current implementation does not yet meet that Next/Previous contract: `device_state_next()` and `device_state_prev()` call `device_state_cra_abort()`, whose current restoration path returns to the pre-CRA playback context. The player Previous-to-seek path can bypass those functions. The CRA side identity must be captured before destroying the session; a follow-on implementation must route both button detections to the same abort-and-preserve-side behavior before any ordinary seek/queue handling.
- **Crossfade is prohibited during CRA.** It must never be used to transition between CRA tracks or across a side boundary. Treat the already-committed handoff race above as a correctness issue to eliminate, not as a feature to accommodate. Do not solve this by writing user preferences or by temporarily changing global audio settings. Use a CRA-local exclusion at the relevant staging/mixing/handoff boundary, and ensure any already-pending handoff cannot be consumed as an ordinary queue transition during CRA. The existing CRA staging invalidation is useful but is not sufficient evidence on its own.
- **Gapless is optional and deferred.** It is not a V1 acceptance requirement and must not delay a functioning V1. Leave the saved gapless preference untouched; do not add a CRA-specific gapless toggle or temporary global override for V1. The existing no-next-track hold timeout is acceptable for the V1 hard-stop path based on the inspected source flow. Revisit gapless only as a separately scoped enhancement after V1.
- **Do not use Bluetooth, DLNA or SonixLink as CRA controls.** They are unsupported/out of scope during CRA V1. Leave their current behavior unchanged if restricting them would delay a functioning V1; do not expand this milestone to add remote-control filtering. Document that their behavior during CRA is not guaranteed.
- Do not change persisted or runtime global audio settings as temporary CRA overrides. The direct audio setters avoid persistence, but they still mutate global runtime state; they are not the preferred CRA mechanism under this clarified requirement. Enforce CRA's no-crossfade rule within CRA-specific playback control instead.
- Preserve normal non-CRA playback behavior and the saved audio preferences. Keep the existing audio-input recorder untouched.

### User-confirmed V1 decisions

These decisions supersede the earlier provisional recommendations in this audit:

1. Next/Previous detection during CRA aborts playback. Preserve the active cassette side as it was when the key was detected; require manual cassette re-setup; restart on that same side. Do not treat the key press as a normal queue skip.
2. Crossfade is never permitted in CRA.
3. Gapless is a possible later option, not a V1 requirement; it must not delay V1.
4. CRA must not temporarily change persisted or global runtime audio settings.
5. Bluetooth, DLNA and SonixLink are not supported CRA control paths in V1. Leave them unchanged if adding restrictions would delay a working V1.
6. Dedicated Continue remains the only Side A-to-Side B transition.
7. No source changes, UI changes, new settings, launch-flow work or Fast Scan are authorized by the inspection task.
### Verification limits

- No source files or legacy CRA reference documents were changed for this task.
- No host tests, target firmware build, emulator run or physical-device test was run as part of this inspection.
- The pending crossfade-handoff interleaving and the behavior of all these routes on the physical TempoTec V1 remain unverified.
- The audit does not establish compatibility with excluded remote-streaming sources or the separate audio-input recorder; neither was modified.

## Known validation limits

- No successful target firmware build has been verified for the current baseline in this handoff.
- No physical TempoTec V1 validation has been verified.
- Host tests cover pure allocation/session behavior, not the full device-state/audio integration.
