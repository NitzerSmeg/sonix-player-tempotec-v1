# CRA_TECHNICAL_HANDOFF.md

# Cassette Recording Assistant — Technical Handoff

**Project:** Cassette Recording Assistant (CRA)  
**Target device:** TempoTec Variations V1  
**Base project:** Sonix Player for TempoTec V1  
**Repository:** https://github.com/mr-f0xx/sonix-player-tempotec-v1  
**User fork:** https://github.com/NitzerSmeg/sonix-player-tempotec-v1  
**Development branch:** `cra-integration`  
**Target display:** 240 × 320 LVGL  
**Handoff status:** Repository investigation underway; CRA implementation not yet integrated

> **Authoritative V1 scope update:** The revised manual-flip workflow supersedes all older transition notes below. Side A plays through its final track, then playback stops and CRA waits indefinitely for the user to physically flip the cassette and press a dedicated Continue command. Side B starts at its first track only after Continue. There is no automatic reverse, countdown, timed allowance, or automatic resume. A dedicated gapless toggle/mode is deferred; existing gapless/crossfade behavior must not cross a side boundary. Preserve the original queue and saved settings.

---

# 1. Project objective

Develop a Cassette Recording Assistant (CRA) plugin for the TempoTec Variations V1.

CRA will manage playback of albums and playlists while a user records them onto a physical cassette deck.

Its main responsibilities are:

- Calculate cassette-side capacity.
- Allocate complete tracks to Side A and Side B.
- Scan source tracks for basic playback problems.
- Manage playback transitions between cassette sides.
- Prevent ordinary player behaviour from bypassing cassette-side boundaries.
- Preserve and restore the user's playback settings and queue.
- Provide a usable interface on the device's 240 × 320 display.

CRA must use Sonix Player's existing playback engine and controls. It must not introduce a separate audio engine.

The aim is a practical V1 implementation, not a comprehensive media-verification system.

---

# 2. User development environment

The user is inexperienced with software development and GitHub. Instructions must be explicit and incremental.

## Available environment

- Windows PC.
- GitHub account.
- GitHub Desktop installed and signed in.
- Access to a Linux laptop over SSH if necessary.
- Preference for GitHub Actions for firmware builds.
- No preference to install Ubuntu or WSL on Windows.

## Important instruction for future development guidance

- Give one practical action at a time.
- Explain what the action accomplishes.
- Do not assume familiarity with Git, C, firmware builds, or LVGL.
- Every PowerShell command must be a single line.
- Do not provide multiline PowerShell commands.
- Avoid asking the user to repeat information already established.
- Do not claim a build, integration, or test succeeded until verified.
- Do not ask the user to manually combine multiple overlay ZIP files.
- Keep the eventual deliverable as one coherent package.

---

# 3. GitHub and local repository status

## GitHub fork

The user created this fork:

https://github.com/NitzerSmeg/sonix-player-tempotec-v1

It was forked from:

https://github.com/mr-f0xx/sonix-player-tempotec-v1

GitHub Actions were enabled for the fork.

The repository contains two workflows:

- `.github/workflows/build-tempotec-v1.yml`
- `.github/workflows/web-emulator-pages.yml`

The firmware workflow supports manual execution through `workflow_dispatch`, includes an acknowledgement, and builds TempoTec V1 firmware using Ubuntu 24.04.

The web-emulator workflow is not required for the initial CRA firmware integration.

**Important:** The firmware build workflow has not yet been run for CRA changes. Do not start it until source changes are ready.

## Local repository

The user has:

- Cloned their fork using GitHub Desktop.
- Confirmed the repository opens in File Explorer.
- Made a backup copy of the local clone.
- Created a development branch called `cra-integration`.

The current working branch is:

`cra-integration`

The backup is separate from the working repository.

## Repository layout

The relevant source tree is:

`sonix-player`

Important directories include:

- `src`
- `tests`
- `assets`
- `tools`
- `web`
- `webemu`
- `patches`

The tests directory already contains many existing tests, including:

- `tests/test_taperecorder.c`
- `tests/test_tapepads.c`

Do not confuse the existing audio-input recorder with CRA.

---

# 4. Existing recorder functionality — do not overwrite

The repository contains:

- `src/system/audio/taperecorder.c`
- `src/system/audio/taperecorder.h`
- `tests/test_taperecorder.c`

These implement an existing audio recording/memo subsystem.

They are not a cassette playback scheduler.

CRA must be implemented separately and must not replace or repurpose these files.

---

# 5. Proposed V1 behaviour

The detailed product requirements are intended to be maintained separately in:

- `CRA_V1_SPEC.md`
- `CRA_V1_CHECKLIST.md`

Those documents have been drafted in conversation but have not yet been approved or committed to the repository.

The following is the current agreed design baseline.

## 5.1 Source material

Support:

- Albums.
- Playlists.
- Permanent downloads that are ordinary local library tracks.

Do not support in V1:

- Temporary streaming-cache tracks.
- Remote streaming sources.

Accept:

- Exact durations.
- Estimated durations.
- Manually entered durations for eligible tracks whose duration is unknown.

Do not allow manual duration entry to override actual errors such as missing files, unsupported formats, inaccessible paths, or failed file opens.

Never silently omit a track.

## 5.2 Cassette presets

| Cassette | Total duration | Per-side capacity |
|---|---:|---:|
| C46 | 46 min | 23 min |
| C60 | 60 min | 30 min |
| C90 | 90 min | 45 min |
| C100 | 100 min | 50 min |
| C110 | 110 min | 55 min |
| C120 | 120 min | 60 min |

Custom cassette durations are supported.

Each side gets half the total cassette duration.

## 5.3 Track allocation

- Preserve playlist order.
- Never split tracks.
- Only use a contiguous split between tracks.
- Both sides must fit within capacity.
- Choose the valid split with the smallest difference between Side A and Side B durations.
- If no valid split exists, report that the playlist cannot be allocated.
- Round durations up to whole seconds.

## 5.4 Side A / Side B transition

V1 uses manual cassette flipping only:

1. Play Side A tracks in order.
2. After the final Side A track ends, stop playback and enter a persistent waiting state.
3. Display **SIDE A COMPLETE — FLIP TAPE** (or equivalent).
4. Wait indefinitely for the user to flip the cassette and press the dedicated Continue command.
5. Start the first Side B track.

Normal Play/Pause must not bypass the flip prompt. There is no automatic reverse, countdown, timing allowance, or automatic resume.

Recorder profiles and transition-delay settings are not part of this V1 workflow.

## 5.6 Crossfade and gapless

Crossfade must never be used during CRA.

- Suppress crossfade while CRA is active.
- Preserve the user's original crossfade enabled state, mode, and duration.
- Restore normal crossfade behaviour after CRA ends or is aborted.
- Do not overwrite saved user preferences.

No CRA gapless toggle or separate gapless mode is included in V1. Existing gapless behavior must not start a track beyond the current side boundary. Do not alter the user's saved gapless preference.

## 5.7 Interruption

Unexpected playback interruption suspends the CRA schedule.

The user must be offered:

- Continue.
- Abort.

CRA must not silently advance its schedule during an interruption.

---

# 6. Repository investigation findings

This section records the source-level investigation already performed.

## 6.1 Playback subsystem

Relevant directory:

`src/system/playback`

Files present:

- `audiobook.c`
- `audiobook.h`
- `device_state.c`
- `device_state.h`
- `playlist.c`
- `playlist.h`
- `sleeptimer.c`
- `sleeptimer.h`

### `playlist.h`

The existing playlist subsystem provides useful queue-management functions.

Important interfaces include:

- `playlist_load_folder`
- `playlist_load_paths`
- `playlist_load_paths_ordered`
- `playlist_insert_next`
- `playlist_insert_at`
- `playlist_is_custom`
- `playlist_is_ordered`
- `playlist_is_library_backed`
- `playlist_library_spec`
- `playlist_appended_count`
- `playlist_appended_at`
- `playlist_appended_slots`
- `playlist_current_entry`
- `playlist_count`
- `playlist_current_index`
- `playlist_path_at`
- `playlist_current_path`
- `playlist_set_current`
- `playlist_advance_auto`
- `playlist_peek_auto`
- `playlist_peek_crossfade`
- `playlist_next`
- `playlist_prev`
- `playlist_set_mode`
- `playlist_get_mode`
- `playlist_is_shuffled`

### Queue modes

Existing playback modes include:

- NORMAL
- REPEAT_ALL
- REPEAT_ONE
- SHUFFLE
- SHUFFLE_REPEAT

### Important queue behaviour

`playlist_load_paths()`:

- Clears the existing queue.
- Pushes the supplied paths.
- Marks it as a custom queue.
- Creates an identity order.
- Applies shuffle when the current global mode requires it.

`playlist_load_paths_ordered()`:

- Loads paths.
- Marks the queue as ordered.
- Restores identity order.
- Prevents shuffle/repeat behaviour from controlling the ordered queue.

An ordered CRA queue may therefore be useful, but it is not sufficient by itself to implement safe queue restoration.

**Do not overwrite the user's original queue without first designing a restoration mechanism.**

## 6.2 Device-state playback interfaces

File:

`src/system/playback/device_state.h`

Important functions include:

- `device_state_get(device_state_t *out)`
- `device_state_play_file`
- `device_state_restore_file`
- `device_state_restore_list`
- `device_state_play_list`
- `device_state_play_list_ordered`
- `device_state_play_queue_index`
- `device_state_toggle_play_pause`
- `device_state_seek`
- `device_state_stop`
- `device_state_take_completion`
- `device_state_queue_changed`

The `device_state_t` structure includes:

- Playback status.
- Current file path.
- Current and total progress.
- Stream sample rate and channels.
- Song metadata.
- Live-stream information.
- Battery status.
- Volume.

### Queue loading behaviour

`device_state_play_list()` calls `playlist_load_paths()` and then loads/plays the current path.

`device_state_play_list_ordered()` calls `playlist_load_paths_ordered()` and then loads/plays the selected track.

Both therefore replace the active queue.

`device_state_play_queue_index()` changes the current queue index and plays the selected path.

## 6.3 Queue persistence and restoration

The existing `queue_persist()` logic in `device_state.c` distinguishes library-backed queues from ordinary path queues.

For library-backed queues, it saves:

- The library query/specification.
- Appended tracks.
- Appended track slots.

For ordinary queues, it enumerates paths and saves them.

This is useful evidence that the project already understands different queue types.

However:

- Queue persistence is intended for reboot recovery.
- It is not a ready-made temporary CRA session snapshot.
- The inspected persistence path does not persist streaming queues such as Qobuz, Tidal, SoundCloud, Jellyfin, or Subsonic.

`device_state_restore_list()` can restore a path list and some associated state, but it does not by itself prove complete restoration of every queue type or playback preference.

**Required design work:** Create an explicit CRA playback-context snapshot and restoration strategy.

Do not flatten library-backed queues into paths. Preserve their query/specification and appended-track structure where possible.

Unsupported queue contexts should be rejected safely rather than risking loss of the user's current playback state.

## 6.4 Playback mode persistence

`playlist_set_mode(new_mode)`:

1. Changes the global playback mode.
2. Calls `apply_mode_change()`.
3. Calls `mode_save()`.
4. Saves the setting using `config_set_int()` and `config_save()`.

This means temporarily calling `playlist_set_mode()` during CRA can overwrite the user's persistent playback preference.

Avoid using it as a temporary mode override unless the implementation has a safe way to prevent persistent configuration changes.

`playlist_get_mode()` returns NORMAL for an ordered queue, otherwise the global mode.

This distinction matters when restoring the original queue and playback mode.

---

# 7. Track completion and cassette-side boundary control

The most important playback integration point identified so far is in:

`src/gui/nowplaying/player.c`

The function:

`handle_track_finished()`

currently performs normal end-of-track behaviour.

The inspected implementation is:

```c
static void handle_track_finished(void) {
    if (dlna_owns_playback()) {
        dlna_notify_finished();
        return;
    }

    char path[512];
    audio_get_current_file(path, sizeof(path));

    if (podcastcache_is_episode(path)) {
        long long episode = podcastcache_episode_id(path);
        podcastplayed_set(episode, true);
        podcastbookmark_clear(path);
        podcastpage_episode_heard(episode);
        podcastsaved_episode_heard(episode);
    }

    if (podcast_stop_at_episode_end() && podcastcache_is_episode(path)) {
        refresh_now_playing();
        return;
    }

    if (device_state_advance_auto(NULL, 0)) {
        refresh_now_playing();
    }
}
```

Both `track_end_async()` and `update_progress()` call `device_state_take_completion()` and then invoke `handle_track_finished()`.

`device_state_advance_auto()` handles normal queue advancement and loads/plays the next track.

## Required CRA integration

The likely integration point is inside `handle_track_finished()`, before normal automatic advancement.

When CRA is active:

- Determine whether the completed track is the last track on the current cassette side.
- If it is a side boundary, suppress normal advancement.
- Pause playback.
- Notify the CRA state machine.
- Allow the selected transition mode to determine when playback resumes.
- Otherwise, advance to the next CRA track using the existing playback engine.

This is a proposed architecture, not yet implemented.

Before editing, inspect the surrounding completion logic and determine the safest way to integrate CRA without disrupting podcast, DLNA, audiobook, or other special playback handling.

---

# 8. Pause and resume investigation

The following functions were located:

In `src/system/audio/audio.c`:

- `audio_pause()`
- `audio_resume()`

In `src/system/playback/device_state.c`:

- `device_state_toggle_play_pause()`
- `load_paused()`

In `src/gui/nowplaying/player.c`, existing UI code calls:

- `audio_pause()`
- `apply_playback_status(AUDIO_STATUS_PAUSED)`

One inspected comment specifically explains why `audio_pause()` is used instead of `device_state_toggle_play_pause()` in a particular pause operation.

This suggests direct pause may be safer than a toggle when CRA needs to force a pause.

**Not yet inspected:** The exact implementations of:

- `device_state_toggle_play_pause()` around line 2072 in `device_state.c`.
- `audio_pause()` and `audio_resume()` around lines 5329–5343 in `audio.c`.
- The relevant `player.c` pause example around line 7266.

These should be inspected before implementing forced CRA boundary pauses.

Do not assume a pause call alone updates every UI or device-state field correctly.

---

# 9. Crossfade investigation

Relevant files:

- `src/system/audio/audio.c`
- `src/system/audio/audio.h`
- `src/system/playback/device_state.c`

The audio interface includes:

```c
void audio_set_fade(bool enabled, int seconds);
void audio_set_fade_mode(audio_fade_mode_t mode);
audio_fade_mode_t audio_get_fade_mode(void);
bool audio_crossfade_active(void);
int audio_fade_seconds(void);
```

The audio engine stores:

- `fade_enabled`
- `fade_secs`
- `fade_mode`

These are internal static variables.

`audio_crossfade_active()` returns true only when crossfade is enabled and the selected mode is `AUDIO_FADE_CROSSFADE`.

`audio_set_fade()` changes the enabled state and duration.

There is no existing public getter for the enabled state.

The fade mode and duration do have getters.

## Implications for CRA

CRA needs to preserve the user's original crossfade configuration.

The current public API is insufficient to read the original enabled state directly.

Possible solution:

- Add a small public getter for the enabled state, or
- Introduce a dedicated temporary CRA override mechanism.

Do not use persistent configuration values as a substitute for the actual current runtime state without checking that they remain synchronised.

`device_state_sync_crossfade()` contains a central crossfade eligibility check and invalidates a crossfade plan when crossfade is inactive.

A CRA-active guard may be appropriate there.

The session-start operation should also invalidate any pending crossfade plan.

Do not modify saved user settings.

---

# 10. Gapless boundary investigation (not a V1 feature)

There is no user-facing CRA gapless toggle in V1. This investigation is retained only to ensure existing engine behavior cannot cross the Side A or Side B boundary.

The audio engine has:

```c
void audio_set_gapless(bool enabled);
bool audio_get_gapless(void);
```

`gapless_enabled` is a static variable in `audio.c`.

The implementation uses gapless state to decide whether PCM should remain open across tracks.

There are several gapless-related code paths in `audio.c`, including logic around:

- PCM retention.
- Track transitions.
- Gapless-held PCM.
- Crossfade handoff.

The existing getter/setter pair appears to provide the basic ability to preserve and temporarily change the runtime preference.

However, the complete effects of disabling gapless during active playback have not yet been verified.

## Required work

- Inspect `audio_set_gapless()` and `audio_get_gapless()`.
- Check whether changing gapless while audio is active is safe.
- Determine how the engine's existing gapless behavior interacts with the CRA side boundary.
- Do not add a CRA gapless toggle or change the saved user preference.

Do not assume that disabling gapless alone solves all boundary-control issues. The track-completion interception remains necessary.

---

# 11. Streaming and local-file detection

The function:

`streamkeep_is_stream_track(const char *path)`

is implemented in:

`src/system/streaming/streamkeep.c`

It checks ownership by:

- Tidal cache.
- Qobuz cache.
- SoundCloud paths.
- Jellyfin cache.

It does not cover every streaming or special media type.

Other path-detection functions identified include:

- `jellyfincache_owns(path)`
- `podcastcache_owns(path)`
- `podcastcache_is_episode(path)`
- `podcastdl_owns(path)`
- `qobuzcache_owns(path)`
- `soundcloudcache_is_soundcloud_path(path)`
- `subsonicstream_owns(path)`
- `subsonicdl_owns(path)`
- `tidalcache_owns(path)`

## Important source-scope distinction

Do not reject every track associated with a streaming service.

A permanently downloaded track that has become an ordinary local library file is allowed in CRA V1.

The intended exclusion is temporary cache or remote streaming playback, not the historical origin of a local file.

The source validation logic needs to distinguish these cases.

Podcast and Subsonic download behaviour has not yet been fully specified. Check how these paths are represented and played before deciding whether they qualify as ordinary local library tracks.

---

# 12. Proposed CRA architecture

The following is a suggested starting architecture. Names are provisional and should be checked against existing project naming conventions.

Implemented playback-core files (current paths):

```text
src/system/playback/cra.h
src/system/playback/cra.c
src/system/playback/cra_session.h
src/system/playback/cra_session.c
src/system/playback/device_state.h   (managed playback declaration)
src/system/playback/device_state.c   (managed playback implementation)
tests/test_cra.c
tests/test_cra_session.c
```

The main Makefile discovers `src/**/*.c` automatically. The host test Makefile has a `cra` target, and `.github/workflows/cra-host-tests.yml` runs those tests on relevant pushes and pull requests.

Potential UI files:

```text
src/gui/cra/
```

Potential tests:

```text
tests/test_cra_allocation.c
tests/test_cra_scan.c
tests/test_cra_session.c
```

Do not create all of these files blindly.

First inspect the build system and existing module conventions to determine whether a single module or multiple source files are appropriate.

## Suggested responsibility boundaries

### CRA core

Owns:

- Session state.
- Cassette configuration.
- Track allocation.
- Session lifecycle and side-boundary state.
- Session lifecycle.

### CRA scan

Owns:

- Source checks.
- Duration availability.
- Scan findings.
- Manual duration eligibility.

### CRA playback integration

Owns:

- Existing playback engine interaction.
- Queue snapshot and restoration.
- Track completion interception.
- Side-boundary pause and resume.
- Crossfade suppression and side-boundary protection.

### CRA UI

Owns:

- Cassette and profile selection.
- Scan results.
- Side allocation.
- Session controls.
- Transition prompts.
- Progress and status.

The UI should not independently manage the audio engine.

---

# 13. Proposed CRA state machine

A session state machine will help prevent accidental playback advancement.

Suggested states:

```text
INACTIVE
  |
  v
CONFIGURING
  |
  v
SCANNING
  |
  v
READY
  |
  v
PLAYING_SIDE_A
  |
  +---- Side A final track ends ----> WAITING_FOR_FLIP
                                             |
                                   dedicated Continue command
                                             |
                                             v
                                      PLAYING_SIDE_B

WAITING_FOR_FLIP has no timeout and cannot be exited by normal Play/Pause.
                                     |
                                     v
                                  COMPLETE
```

An interruption should suspend the active state and present a Continue/Abort decision.

Abort and completion must both execute common cleanup.

The final implementation may require additional states for error handling and interruption recovery.

---

# 14. Outstanding technical risks

These are unresolved engineering questions, not confirmed limitations.

## 14.1 Queue restoration

The existing queue subsystem has several queue types and special behaviours.

A correct CRA implementation must not lose:

- Original queue contents.
- Original ordering.
- Library query/specification.
- Appended tracks.
- Current queue index.
- Current track and position.
- Playback mode.

Streaming queues may not be restorable through the same mechanism as local queues.

A safe V1 strategy may be to reject certain starting contexts until proper restoration support exists.

## 14.2 Temporary playback mode

`playlist_set_mode()` saves to persistent configuration.

A temporary CRA queue must not overwrite the user's saved playback mode.

Investigate whether an existing internal temporary mode or queue-state mechanism can be used safely.

## 14.3 Track-end interception

The central completion handler is a promising integration point, but the following must be verified:

- It is reached for all relevant playback completion paths.
- It does not interfere with special playback modes.
- It prevents normal auto-advance before the next track starts.
- It handles the completion event only once.
- It works when gapless is enabled.
- It works when crossfade was previously enabled.

## 14.4 Forced pause

The audio pause function and the UI playback-status update may be separate responsibilities.

The implementation must ensure both audio and player state are consistent.

## 14.5 Timing allowances

Tape-end, Side B start, and automatic-reverse allowances are not part of the revised V1 workflow and must not be implemented.

## 14.6 Audio settings restoration

Crossfade settings must be restored on every exit path. V1 does not change the saved gapless preference:

- Normal completion.
- User abort.
- Playback error.
- Unexpected interruption followed by abort.

A single cleanup routine is recommended.

---

# 15. Immediate next development steps

Resume from the current repository state. Do not repeat the completed setup.

## Step 1 — Inspect pause/resume implementations

Inspect:

- `device_state_toggle_play_pause()` in `device_state.c`.
- `audio_pause()` and `audio_resume()` in `audio.c`.
- An existing direct-pause example in `player.c`.

This is the immediate next action.

Determine which functions must be called to pause audio and keep the player UI/device state consistent.

## Step 2 — Confirm gapless boundary behavior

Inspect the existing gapless paths only as needed to ensure no next-side track can start before CRA authorizes it. Do not add a gapless toggle or modify the saved preference.

## Step 3 — Inspect build integration

Review the source-file inclusion rules and test build conventions.

Determine how a new CRA module should be added without changing unrelated build behaviour.

## Step 4 — Finalise technical architecture

Before writing substantial code, decide:

- CRA module boundaries.
- Session-state representation.
- Queue snapshot representation.
- Supported queue types.
- Safe track-completion interception.
- Temporary crossfade suppression and guaranteed side-boundary interception.
- Common cleanup routine.

## Step 5 — Allocation and session-state foundations

Implemented:

- Contiguous cassette-side allocation in `src/system/playback/cra.c`.
- Independent manual-flip state machine in `src/system/playback/cra_session.c`.
- Host tests for allocation, Side A boundary waiting, dedicated Continue, Side B start and completion.

GitHub Actions host tests pass. They do not compile the full player firmware.

## Step 6 — Playback integration

Implemented, pending full firmware/device validation:

- Queue-preserving managed play and paused-restore entry points in `device_state.c`.
- A CRA controller that snapshots the previous current track, position and status.
- Natural track completion interception before normal queue advancement.
- Guards against normal auto-advance, Next/Previous bypass, Play/Pause bypass at the flip boundary and crossfade staging.
- Previous playback-context restoration on successful completion or abort.
- A dedicated Continue button and persistent translated Side A flip prompt in Now Playing.

The ordinary playlist contents, ordering and playback mode are not replaced by CRA.

## Step 7 — Add Fast Scan

Implement the limited V1 scan and its result reporting. Do not implement Deep Verification. Confirm the supported local source types and file-open behavior before allowing a source into a CRA plan.

## Step 8 — Add source selection and allocation UI

Build the small-screen source selection, cassette capacity selection, allocation review and unknown-duration correction flow around the tested CRA core.

## Step 9 — Full build and device validation

Run the full MIPS firmware build and test the workflow on the actual TempoTec V1. The host-test workflow alone does not establish that the modified `device_state.c` and `player.c` compile for the target or behave correctly on hardware.

---

# 16. Development safeguards

- Do not overwrite `taperecorder.c` or `taperecorder.h`.
- Do not modify unrelated playback behaviour unnecessarily.
- Do not silently discard source tracks.
- Do not split tracks.
- Do not use crossfade during CRA.
- Do not let existing gapless behavior bypass cassette-side boundaries.
- Do not overwrite persistent playback preferences with temporary CRA settings.
- Do not flatten library-backed queues into ordinary path lists.
- Do not claim full queue restoration until it has been tested.
- Do not invoke Deep Verification in V1.
- Do not claim successful firmware integration based only on a successful source-code edit.
- Keep changes on `cra-integration` until they are reviewed and tested.

---

# 17. Current implementation status

| Area | Status |
|---|---|
| GitHub fork | Complete |
| GitHub Actions enabled | Complete |
| Local clone | Complete |
| Local backup | Complete |
| `cra-integration` branch | Created |
| Existing recorder subsystem identified | Complete |
| Playlist interfaces investigated | Complete |
| Device-state interfaces investigated | Complete |
| Queue persistence investigated | Partial |
| Track completion handler identified | Complete |
| Crossfade implementation investigated | Partial |
| Existing gapless boundary behavior | To verify |
| Streaming path detection investigated | Partial |
| Pause/resume implementation | Inspected: `audio_pause()` immediately reports PAUSED; natural EOF reports STOPPED |
| CRA source files | Allocation and session headers/sources added |
| CRA allocation code | Implemented; host tests passed in GitHub Actions |
| CRA Fast Scan | Not implemented |
| CRA session state machine | Implemented and connected to device_state natural-completion handling |
| CRA flip prompt and dedicated Continue transport control | Added to Now Playing; full device layout validation pending |
| CRA session launch/configuration UI | Not implemented |
| CRA allocation/session tests | GitHub Actions run #5 passed |
| Queue-preserving managed playback entry points | Added and used by CRA session controller for track starts and context restoration |
| CRA firmware build | Not run |

---

# 18. Source files already examined

The following files or areas have been inspected during the initial investigation:

- `src/system/audio/taperecorder.h`
- `src/system/audio/taperecorder.c`
- `src/system/playback/playlist.h`
- `src/system/playback/playlist.c`
- `src/system/playback/device_state.h`
- `src/system/playback/device_state.c`
- `src/system/audio/audio.h`
- `src/system/audio/audio.c`
- `src/gui/nowplaying/player.c`
- `src/system/streaming/streamkeep.c`

The following functions or areas were specifically investigated:

- `playlist_load_paths()`
- `playlist_load_paths_ordered()`
- `playlist_set_mode()`
- `playlist_get_mode()`
- `queue_persist()`
- `device_state_restore_list()`
- `device_state_play_list()`
- `device_state_play_list_ordered()`
- `device_state_advance_auto()`
- `device_state_sync_crossfade()`
- `handle_track_finished()`
- `audio_set_fade()`
- `audio_set_fade_mode()`
- `audio_crossfade_active()`
- `audio_fade_seconds()`
- `audio_set_gapless()`
- `audio_get_gapless()`
- `streamkeep_is_stream_track()`

---

# 19. Handoff instructions for the next development session

Start by confirming the user is still working in:

- Repository: `sonix-player-tempotec-v1`
- Branch: `cra-integration`

Do not ask the user to reclone the repository or recreate the backup.

The CRA allocation module and independent manual-flip session state machine are now in place. A managed playback entry point has also been added to load a CRA path without replacing the playlist or persisting the temporary track as the saved queue position. The host-test workflow is running; confirm its result before relying on the tests.

Continue with one action at a time, using single-line PowerShell commands.

The CRA V1 specification, technical handoff, and implementation checklist have been updated on `cra-integration` to reflect the user's revised manual-flip scope. The revised scope takes precedence over older requirements.

Continue with small, independently testable implementation steps. The playback controller and flip-wait UI are in place but have not yet been compiled as part of the full firmware. Verify the MIPS firmware build and inspect the live-device behavior before treating this integration as complete. Then implement source selection and Fast Scan.

---

**End of technical handoff.**