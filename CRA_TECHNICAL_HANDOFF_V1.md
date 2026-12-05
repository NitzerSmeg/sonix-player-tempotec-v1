# CRA Technical Handoff — V1 Authoritative

**Project:** Cassette Recording Assistant (CRA)  
**Target:** TempoTec Variations V1  
**Repository:** https://github.com/NitzerSmeg/sonix-player-tempotec-v1  
**Branch:** `cra-integration`  
**Display:** 240 × 320 LVGL  
**Document status:** Current working handoff; scope clarified and authoritative for V1

> **Authority:** This document supersedes the scope and workflow descriptions in the older `CRA_TECHNICAL_HANDOFF.md`. Historical repository investigation in that document may still be useful, but any conflicting feature description is obsolete. The user-approved ten-step workflow below is the V1 product scope.

---

## 1. Product goal

CRA assists a user recording an album or playlist onto a physical cassette. It prepares a cassette-side allocation, checks source tracks using Fast Scan, then controls playback across the Side A / Side B boundary using Sonix Player's existing playback engine.

CRA is not an audio recorder and must not replace or repurpose Sonix's existing audio-input recorder.

## 2. Authoritative V1 user workflow

1. Choose an album or playlist.
2. Choose cassette capacity.
3. Run Fast Scan.
4. Calculate the best Side A / Side B allocation.
5. Review scan and allocation results.
6. Start cassette playback.
7. Stop at the Side A boundary.
8. Display the flip instruction.
9. Wait indefinitely for the user to flip the cassette and press dedicated Continue.
10. Play Side B and finish.

This sequence is the acceptance-level workflow. Implementation must support the entire sequence; a session state machine or firmware build alone does not constitute a complete CRA feature.

## 3. V1 functional requirements

### 3.1 Source selection

- Support library albums and saved playlists.
- Preserve the album's or playlist's existing track order.
- Do not introduce a separate multi-select track-picking workflow.
- Do not modify the source album or saved playlist.
- Support ordinary local library tracks, including permanent downloaded files that are available as normal local tracks.
- Exclude remote streams and temporary streaming-cache tracks.
- Never silently omit a source track. Report any track that prevents scanning or allocation.

### 3.2 Cassette capacity

Provide these presets:

| Cassette | Total duration | Capacity per side |
|---|---:|---:|
| C46 | 46 min | 23 min |
| C60 | 60 min | 30 min |
| C90 | 90 min | 45 min |
| C100 | 100 min | 50 min |
| C110 | 110 min | 55 min |
| C120 | 120 min | 60 min |

Also support a user-entered custom total duration. Each side receives half the total duration. The interface and validation must make the capacity units and rounding explicit.

### 3.3 Fast Scan

Fast Scan is required in V1. It is a practical preflight scan, not exhaustive media verification.

It must gather/validate the information needed to decide whether the source tracks can be allocated and played:
- Track availability and basic file accessibility.
- Whether the format can be opened by the existing playback stack, to the extent safely testable without starting normal playback.
- Track duration availability and quality (exact or estimated).
- Track-level scan findings and actionable reasons for any blocking issue.

Duration handling:
- Accept exact durations.
- Accept estimated durations and identify them as estimates.
- Permit manual duration entry only when duration is unknown and the track is otherwise eligible.
- Manual duration must not override a real fault such as a missing file, unsupported format, inaccessible path or failed file open.
- Round durations up to whole seconds for capacity calculations.

Do not implement Deep Verification in V1. Do not describe Fast Scan as guaranteeing complete media integrity.

**Open engineering definition:** Before implementing scan probes, document exactly which checks are safe, which APIs provide the evidence, and how each result is classified (pass, warning/estimated, or blocking error). Do not invent checks unsupported by the playback stack.

### 3.4 Automatic side allocation

- Preserve the original source order.
- Tracks must remain whole; never split a track.
- The split must be contiguous: Side A is a prefix and Side B is the remaining suffix.
- Both sides must fit within their per-side capacity.
- Evaluate valid split points and choose the valid split with the smallest absolute difference between Side A and Side B total durations.
- If no valid split exists, report that the source cannot be allocated for the selected capacity and explain why.
- Do not reorder tracks to improve the fit.
- Present the resulting Side A and Side B track lists, durations, remaining capacity and any duration-estimate warnings for review before playback.

### 3.5 Playback and side transition

- Use Sonix Player's existing playback engine.
- Play Side A in allocated order.
- At the end of the final Side A track, suppress ordinary queue advancement and stop/pause playback at the boundary.
- Display a clear prompt such as **SIDE A COMPLETE — FLIP TAPE**.
- Wait indefinitely. Do not use a countdown or timer.
- Only the dedicated Continue command may start Side B.
- Normal Play/Pause must not bypass the flip prompt.
- While the session is in `WAITING_FOR_FLIP`, hide the ordinary progress/seek indicator and show the dedicated Continue control in its place; the progress indicator returns when Side B playback begins. The hidden slider must not remain touch-accessible.
- Continue starts at the first Side B track, exactly once; it must not restart Side A or skip the first Side B track.
- Play Side B in allocated order and finish after its final track.

### 3.6 Playback safeguards and restoration

- Crossfade must not occur during CRA or across a cassette-side boundary.
- Preserve the user's original crossfade enabled state, mode and duration, then restore them on normal completion or abort.
- Existing gapless behavior must not cause playback to cross a cassette-side boundary.
- Do not add a CRA-specific gapless toggle or change the user's saved gapless preference.
- Preserve and restore the original playback context, including queue type/order, current item/index and playback position where supported.
- Preserve persistent playback settings. Temporary CRA behavior must not overwrite saved preferences.
- Do not flatten a library-backed queue into a path-only queue if that loses its query/specification or appended-track structure.
- If a starting playback context cannot be safely snapshotted and restored, reject starting CRA with a clear explanation rather than risking user data/state loss.
- Use a common cleanup path for completion and abort.

### 3.7 Abort

The user must be able to abort CRA. Abort must stop CRA ownership, release CRA resources, restore the prior playback context and restore temporary runtime audio settings without changing saved preferences.

## 4. Explicit V1 exclusions

The following are out of scope and must not be implemented as V1 requirements:

- Deep Verification or exhaustive media-integrity testing.
- Automatic reverse.
- Automatic reverse detection or recorder control.
- Timed reverse allowance or any timed Side B start allowance.
- Tape-end allowance.
- Countdown or automatic resume at the Side A boundary.
- Interruption recovery with a Continue/Abort suspension workflow.
- A CRA-specific gapless toggle or gapless mode.
- A new manual multi-select track workflow.
- Reordering tracks to make a cassette fit.

Do not reintroduce excluded features based on older notes, code patterns, or convenience. Any scope change requires explicit user approval and an update to this document first.

## 5. Acceptance criteria

V1 is not complete until all of the following are demonstrated:

1. An album can be selected and its tracks load in the album's existing order.
2. A saved playlist can be selected and its tracks load in saved playlist order.
3. All cassette presets and custom capacity are represented correctly.
4. Fast Scan reports track findings and duration confidence without silently omitting tracks.
5. Unknown duration can be entered manually only when the track is otherwise eligible.
6. Allocation selects the best valid contiguous split, keeps tracks whole and respects both side capacities.
7. No-valid-allocation cases are reported clearly.
8. The user can inspect scan results and both side allocations before starting.
9. Side A plays in order and stops at its allocated boundary, including when the normal player has gapless/crossfade configured.
10. The flip prompt remains until the dedicated Continue action is pressed.
16. During `WAITING_FOR_FLIP`, the progress/seek indicator is hidden and not touch-accessible while dedicated Continue is visible; the indicator returns after Side B starts.
11. Continue starts the first Side B track exactly once.
12. Side B plays in order and the session completes normally.
13. Abort and normal completion restore the user's original queue/context and temporary audio settings as supported by the agreed restoration design.
14. Existing non-CRA playback and the existing audio-input recorder continue to work.
15. Host tests and a successful target firmware build pass; emulator checks are useful but do not replace target-device validation.

## 6. Technical architecture and known repository findings

### 6.1 Existing recorder — do not modify for CRA

The existing `src/system/audio/taperecorder.c/.h` and `tests/test_taperecorder.c` implement audio-input recording/memo functionality. They are not the cassette playback scheduler. CRA must remain separate.

### 6.2 Playback subsystem

Relevant source area: `sonix-player/src/system/playback/`

Investigated interfaces include:
- `playlist_load_paths()`
- `playlist_load_paths_ordered()`
- `playlist_set_mode()` / `playlist_get_mode()`
- `playlist_is_library_backed()`
- `playlist_library_spec()`
- `playlist_appended_count()`, `playlist_appended_at()`, `playlist_appended_slots()`
- `playlist_current_entry()`, `playlist_count()`, `playlist_current_index()`, `playlist_path_at()`
- `device_state_play_list()`, `device_state_play_list_ordered()`
- `device_state_restore_list()`
- `device_state_advance_auto()`
- `device_state_sync_crossfade()`

Both ordinary list-loading functions replace the active queue. `playlist_set_mode()` persists the mode, so it must not be used as a temporary CRA override without a non-persistent mechanism. Queue persistence for reboot recovery is not equivalent to a complete in-memory session snapshot.

### 6.3 Track completion

`src/gui/nowplaying/player.c` contains `handle_track_finished()`, which normally advances playback through `device_state_advance_auto()`. CRA must intercept completion before ordinary advancement and distinguish an internal CRA track transition from the Side A boundary. Preserve special handling such as DLNA and podcast completion.

### 6.4 Audio settings

Investigated audio interfaces include:
- `audio_set_fade()`
- `audio_set_fade_mode()`
- `audio_get_fade_mode()`
- `audio_crossfade_active()`
- `audio_fade_seconds()`
- `audio_set_gapless()`
- `audio_get_gapless()`

Crossfade enabled-state getter/runtime override details require verification. Gapless setter behavior during active playback also requires verification. Never assume that changing a runtime setting is safe without inspecting its implementation and transition effects.

### 6.5 Source validation

`streamkeep_is_stream_track()` covers some streaming-cache ownership but is not a complete classifier for all special media paths. Permanent downloaded files that appear as ordinary local library tracks remain eligible. Validate actual path ownership and playback capability rather than rejecting a file solely because of its service origin.

### 6.6 Pause and resume

The exact implementations of `device_state_toggle_play_pause()`, `audio_pause()`, `audio_resume()` and the relevant player UI status updates must be inspected before relying on them for a boundary stop. Audio state and UI/device-state state must remain consistent.

## 7. Current implementation status (known from the latest development notes)

The following items have been reported as present in the branch during development; they are not a substitute for a fresh repository/build verification:

- CRA session module: `sonix-player/src/system/playback/cra_session.c/.h`.
- Session states include IDLE, PLAYING_SIDE_A, WAITING_FOR_FLIP, PLAYING_SIDE_B and COMPLETE.
- Session tests: `sonix-player/tests/test_cra_session.c`.
- Host test workflow: `.github/workflows/cra-host-tests.yml`.
- CRA controller API has been added to `device_state.h/.c`, including start, continue, track-finished, abort, active and state accessors.
- Now Playing has a dedicated Continue control for the flip-wait state and hides ordinary transport/navigation controls that could bypass the boundary.
- Translation keys for the flip-complete message and prompt have been added.
- No complete CRA launch/source-selection/configuration/scan/allocation/review UI has been verified.
- The session controller was previously found to lack a user-facing start path.
- Potential queue persistence side effects in CRA start and temporary crossfade/gapless runtime suppression/restoration require review.

**Verification rule:** Re-check the current branch before changing this status. Do not label a feature complete merely because a file or API exists. Record the exact commit, test workflow/run and result for each verified milestone.

## 8. Development method — mandatory gates

Use this sequence. Do not skip ahead merely because a later component is easier to code.

### Gate 0 — Establish repository truth
- Confirm repository and branch are `NitzerSmeg/sonix-player-tempotec-v1` and `cra-integration`.
- Read this handoff, the V1 checklist and relevant source before each substantive work session.
- Check the latest commit and working-tree/branch state where tools permit.
- Record what is verified versus inferred.

### Gate 1 — Requirements and test design
- Convert every requirement in Sections 2–5 into a checklist item and testable acceptance criterion.
- Resolve ambiguities against the user's approved scope; do not ask the user to re-decide settled requirements.
- Ask one concise question only when an essential product decision is genuinely absent.

### Gate 2 — Independent scan and allocation core
- Define scan result classes and safe probes.
- Implement duration normalization and cassette capacity.
- Implement and test contiguous allocation independently of audio playback.
- Cover exact/estimated/unknown durations, manual-entry eligibility, rounding, no-fit cases, tie-breaking and boundary cases.

### Gate 3 — Source integration and review UI
- Load album and playlist tracks in their native order.
- Validate source eligibility and preserve source objects.
- Present scan findings and allocation results for review.
- Do not start playback until the user explicitly starts the prepared session.

### Gate 4 — Playback integration
- Complete queue/context snapshot and safe rejection strategy.
- Verify pause/resume and completion paths.
- Prevent crossfade/gapless from crossing the side boundary without persisting preference changes.
- Implement Side A stop, persistent flip prompt, dedicated Continue and Side B completion.
- Implement abort and common cleanup.

### Gate 5 — Device UI and usability
- Integrate the full flow into the 240 × 320 LVGL UI.
- Check navigation, long lists, warnings, duration entry, allocation readability and control discoverability.
- Do not create a second track-selection system.

### Gate 6 — Verification
- Run host tests and translation checks.
- Run the browser emulator build for fast interaction checks where appropriate.
- Run the target firmware build only after source changes are ready.
- Test on the physical TempoTec V1 before claiming full hardware validation.
- Record commit SHA, workflow run, artifacts and test limitations.

### Gate 7 — Handoff update
At the end of each meaningful task, update:
- Current status and exact commit.
- Files changed.
- Tests run and their results.
- Known defects/risks.
- The single next recommended task.

## 9. Change control and assistant operating rules

- This handoff is the authoritative V1 scope reference.
- Do not infer new requirements from old handoffs, stale comments, partial code or conversational memory.
- Before proposing implementation, map it to a requirement and acceptance test in this document.
- If code conflicts with the scope, the scope wins; identify and correct the code.
- If a requirement appears ambiguous, inspect this handoff and the source history first. Do not ask the user to repeat settled decisions.
- Any proposed scope change must state the affected requirement, reason, impact and alternative; wait for explicit user approval before editing scope or code.
- Work incrementally and explain one practical user action at a time.
- For PowerShell guidance, use one single-line command per action.
- Prefer the connected GitHub tools for repository operations; do not make the user repeatedly copy code or commands unnecessarily.
- Distinguish source edits, successful compilation, emulator behavior and physical-device validation. They are different evidence levels.
- Do not claim success without checking the actual result.

## 10. Immediate next engineering work

Do not jump straight to the launch UI. First re-establish the current branch state and audit the existing CRA code against this handoff.

Then prioritize:
1. Identify exactly what CRA code and tests currently exist at the branch tip.
2. Review the current session controller for queue mutation/persistence side effects.
3. Complete the pause/resume and gapless/crossfade runtime investigations.
4. Design and test Fast Scan and allocation as independent core modules.
5. Implement the preparation workflow (source → cassette → Fast Scan → allocation → review) before wiring the final Start action into playback.

---

**End of authoritative V1 technical handoff.**
