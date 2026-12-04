# Cassette Recording Assistant (CRA)
## Version 1 — Product and Functional Specification

**Status:** Proposed baseline  
**Target device:** TempoTec Variations V1  
**Target firmware:** Sonix Player fork — `mr-f0xx/sonix-player-tempotec-v1`  
**Interface:** LVGL, 240 × 320 display

---

## 1. Purpose

Cassette Recording Assistant (CRA) is a playback-management feature for the TempoTec Variations V1.

Its purpose is to make recording albums and playlists onto analogue cassette tapes straightforward and predictable.

CRA calculates which tracks should be recorded on each cassette side, manages playback at the correct boundaries, and coordinates manual or automatic-reverse cassette transitions.

CRA is not a separate music player. It must use the existing Sonix playback engine and playback controls.

The original album or playlist must remain unchanged.

## 2. Core design principles

1. **Preserve track order.** Tracks must remain in their original album or playlist order.
2. **Never split a track.** A track must be recorded in its entirety on one side.
3. **Never silently omit a track.** If the complete selection cannot be accommodated, CRA must report the problem.
4. **Preserve the source.** CRA must not modify the original album, playlist or library.
5. **Use existing playback infrastructure.** CRA must integrate with Sonix's existing queue and playback engine.
6. **Preserve user settings.** Temporary CRA behaviour must not overwrite saved playback preferences.
7. **Make transitions predictable.** Playback must stop at the intended cassette-side boundary.
8. **Make timing configurable.** Recorder-specific delays and allowances must be adjustable.
9. **Keep V1 focused.** V1 provides Fast Scan and the complete recording workflow, not comprehensive library integrity verification.

## 3. Supported source material

CRA V1 supports:

- Complete albums.
- Existing playlists.

The source selection is treated as an ordered list of tracks.

CRA must use the selected source's existing order, regardless of the player's normal shuffle setting.

CRA must not rearrange tracks to improve cassette capacity utilisation.

CRA must not modify the original source selection.

V1 assumes a curated local music library. Streaming-only and remote playback sources are outside the supported V1 workflow.

Permanently downloaded music files that behave as ordinary local library tracks are acceptable.

## 4. Cassette formats and capacity

CRA must provide these cassette presets:

| Preset | Total duration | Side capacity |
|---|---:|---:|
| C46 | 46 minutes | 23 minutes |
| C60 | 60 minutes | 30 minutes |
| C90 | 90 minutes | 45 minutes |
| C100 | 100 minutes | 50 minutes |
| C110 | 110 minutes | 55 minutes |
| C120 | 120 minutes | 60 minutes |

A custom cassette duration must also be supported.

For custom durations, each side receives half the total cassette duration.

The side capacity is the maximum planned programme duration for that side. Timing allowances for tape ends and recorder transitions are handled separately.

## 5. Track allocation

### 5.1 Allocation rules

CRA divides the ordered track list into two contiguous sections:

- Side A: tracks at the beginning of the selection.
- Side B: all remaining tracks.

Tracks cannot be moved across other tracks, reordered or split.

### 5.2 Balance-fill allocation

CRA must select the contiguous split boundary that produces the closest possible balance between Side A and Side B, subject to both sides fitting within their respective cassette capacities.

The objective is to minimise the difference between the planned durations of the two sides.

The allocation must never exceed the capacity of either side.

If no valid split exists, CRA must report that the selection cannot fit on the chosen cassette.

CRA must not silently discard tracks or create an incomplete recording plan.

### 5.3 Track duration handling

Track durations may be:

- Exact.
- Estimated.
- Unknown.

Exact and estimated durations may be used in planning.

Unknown durations must be resolved before the recording plan can be accepted.

The user may manually enter a duration for an eligible unknown-duration track.

Manual duration entry must not override actual playback or file errors, including:

- Missing files.
- Unsupported formats.
- Failed file opens.
- Non-local or unsupported paths.

Manually entered durations must be clearly identified as user-supplied estimates.

### 5.4 Duration rounding

Durations are rounded up to whole seconds for cassette allocation.

This prevents fractional-second rounding from causing the planned duration to exceed the available capacity.

## 6. Fast Scan

Fast Scan is the only validation mode included in V1.

Its purpose is to identify inexpensive, readily detectable problems before recording.

Fast Scan may report:

- Missing files.
- Unsupported formats.
- Unreadable or inaccessible paths.
- Failed file opens.
- Unknown or unavailable durations.
- Duration estimates.
- Other inexpensive checks already supported by the implementation.

Fast Scan must not claim to have verified complete file integrity.

It must not perform a full media integrity audit or imply that every file has been decoded and checked from beginning to end.

### 6.1 Handling scan results

Every selected track must have an accounted-for result.

No track may disappear from the preparation process without an explicit explanation.

Eligible unknown-duration tracks may be resolved through manual duration entry.

Actual file or playback errors cannot be overridden by entering a duration.

After the user resolves eligible unknown durations, CRA must recalculate the allocation.

### 6.2 V2 exclusions

The following are explicitly deferred to V2:

- Deep Verification.
- Full-file decoding and integrity checks.
- Background library validation.
- Persistent validation caches.
- Comprehensive integrity diagnostics.

Any existing groundwork for these features must not be invoked as part of the V1 workflow.

## 7. Recorder profiles

CRA must support saved recorder profiles.

Each profile represents a cassette recorder or deck and stores its transition configuration.

A profile must include:

- Recorder name.
- Transition mode.
- Tape-end allowance.
- Manual Side B start allowance.
- Automatic-reverse allowance.

The user must be able to select a recorder profile when preparing a recording.

Profile values must be editable and retained for future sessions.

## 8. Transition modes

CRA V1 supports two transition modes.

### 8.1 Manual cassette flip

In manual mode:

1. CRA plays Side A.
2. At the end of Side A, CRA pauses playback.
3. The user flips the cassette.
4. The user prepares the recorder for Side B.
5. The user presses Continue when ready.
6. CRA applies the configured Side B start allowance.
7. Side B playback begins.

There must be no fixed countdown that forces the user to flip the cassette.

The user controls when Side B resumes.

The default Side B start allowance is 8 seconds.

This allowance must be configurable per recorder profile.

### 8.2 Automatic reverse

In automatic-reverse mode:

1. The user starts CRA and the cassette recorder together.
2. CRA plays Side A.
3. At the planned Side A endpoint, CRA pauses playback.
4. The recorder performs its automatic reverse operation.
5. CRA waits for the configured automatic-reverse allowance.
6. CRA resumes playback for Side B.

The default automatic-reverse allowance is 8 seconds.

The allowance is measured from the beginning of CRA's pause at the Side A boundary.

The allowance must be configurable per recorder profile.

### 8.3 Tape-end allowance

The tape-end allowance accounts for the difference between the planned programme endpoint and the practical end of the cassette recording.

The default is 8 seconds.

It must be independently configurable per recorder profile.

It must not be confused with the Side B start allowance or automatic-reverse allowance.

## 9. Playback management

CRA must use the existing Sonix playback queue and playback engine.

It must not introduce a separate audio playback engine.

During an active CRA session:

- Tracks must play in the planned order.
- CRA must detect the end of each track.
- Playback must advance normally between tracks on the same cassette side.
- Playback must pause at the planned Side A boundary.
- The next side must not start until the applicable transition procedure is complete.
- Playback must stop after the planned final track on Side B.

CRA must account for the existing player behaviours that could interfere with these requirements, including automatic queue advancement, gapless playback and crossfade.

### 9.1 Crossfade

Crossfade must be suppressed throughout an active CRA session.

The user's saved crossfade preference, enabled state, mode and duration must be preserved.

When CRA ends or is aborted, normal crossfade behaviour must be restored without changing the user's saved preferences.

CRA must never use crossfade.

### 9.2 Gapless playback

Gapless playback must be handled so that it cannot cause the next track to begin before CRA has made its transition decision.

The user's saved gapless preference must be preserved.

Normal gapless behaviour must be restored when CRA ends or is aborted.

### 9.3 Playback queue preservation

CRA must preserve the original playback context.

This includes, as applicable:

- Original queue contents.
- Original queue ordering.
- Current track.
- Current playback position.
- Playback mode.
- Queue type and source information.

When CRA ends or is aborted, the original playback context must be restored as far as the supported Sonix playback architecture permits.

CRA must not permanently replace the user's original queue.

The implementation must explicitly handle library-backed queues rather than flattening them into ordinary track lists and losing their source information.

Unsupported playback contexts must be rejected safely before CRA starts.

## 10. Session interruption

Unexpected playback interruption must suspend the CRA session schedule.

Examples include:

- Playback being stopped unexpectedly.
- An audio playback failure.
- An interruption that prevents the planned sequence from continuing.

CRA must present the user with a choice to:

- Continue the CRA session.
- Abort the CRA session.

CRA must not silently skip tracks, recalculate the side allocation or resume at an unrelated queue position.

The session must retain its planned track allocation and transition state while suspended.

## 11. User interface

The interface must be designed for the TempoTec Variations V1's 240 × 320 LVGL display.

The UI must support the complete V1 workflow:

1. Select an album or playlist.
2. Select a cassette preset or custom duration.
3. Select a recorder profile.
4. Select or confirm the transition mode.
5. Run Fast Scan.
6. Resolve eligible unknown durations.
7. Review the Side A and Side B allocation.
8. Start the recording session.
9. Manage manual or automatic-reverse transitions.
10. Continue, suspend or abort as appropriate.

The interface must make the following information clear:

- Selected source.
- Selected cassette format.
- Selected recorder.
- Transition mode.
- Side A track allocation and duration.
- Side B track allocation and duration.
- Scan warnings and unresolved problems.
- Current session side and track.
- Current transition or pause state.

The interface must remain usable on the small display without requiring unnecessarily complicated navigation.

## 12. Session completion and abort

At normal completion:

- CRA stops playback after the final planned track.
- The CRA session ends cleanly.
- Temporary playback restrictions are removed.
- The user's saved playback preferences are restored.
- The original playback context is restored.

On abort:

- CRA stops managing playback.
- Temporary playback restrictions are removed.
- The user's saved playback preferences are restored.
- The original playback context is restored where possible.

CRA must not leave crossfade or gapless settings altered after the session.

## 13. Explicit V1 exclusions

The following are not part of V1:

- Deep Verification.
- Full-file integrity verification.
- Background library validation.
- Persistent validation caching.
- Automatic track reordering.
- Track splitting.
- Crossfade during recording.
- Streaming-only or remote playback sources.
- A separate playback engine.
- Automatic cassette deck control or hardware integration.
- Automatic measurement of the physical tape position.
- Automatic detection of whether a cassette has physically reversed.

These exclusions must not prevent future V2 development.

## 14. V1 acceptance criteria

CRA V1 is considered functionally complete only when all the following have been demonstrated.

### Preparation and planning

- [ ] Albums can be selected.
- [ ] Playlists can be selected.
- [ ] All cassette presets are available.
- [ ] Custom cassette duration works.
- [ ] Track order is preserved.
- [ ] Tracks are never split.
- [ ] Balance-fill allocation is correct.
- [ ] Neither side exceeds its capacity.
- [ ] Impossible allocations are reported.
- [ ] No selected track is silently omitted.

### Fast Scan

- [ ] Fast Scan identifies supported inexpensive errors.
- [ ] Exact and estimated durations are accepted.
- [ ] Eligible unknown durations can be entered manually.
- [ ] Actual file errors cannot be overridden.
- [ ] The plan recalculates correctly after manual duration entry.
- [ ] Scan results do not claim full integrity verification.

### Recorder profiles and transitions

- [ ] Recorder profiles can be created and saved.
- [ ] Recorder settings can be edited.
- [ ] Manual flip mode works.
- [ ] Manual Side B start allowance is configurable.
- [ ] Automatic-reverse mode works.
- [ ] Automatic-reverse allowance is configurable.
- [ ] Tape-end allowance is configurable.
- [ ] Default allowances are 8 seconds, but this number should be customizable.

### Playback integration

- [ ] CRA uses the existing Sonix playback engine.
- [ ] Playback follows the planned track order.
- [ ] Side A ends at the planned boundary.
- [ ] Manual mode waits for user confirmation.
- [ ] Automatic-reverse mode waits for the configured allowance.
- [ ] Side B starts at the correct point.
- [ ] Final playback stops after the last planned track.
- [ ] Gapless playback cannot bypass CRA boundaries.
- [ ] Crossfade is suppressed during CRA.
- [ ] Original user audio preferences are restored.
- [ ] Original playback context is preserved and restored.
- [ ] Unexpected interruptions are handled safely.

### Device and firmware

- [ ] The interface works on the 240 × 320 display.
- [ ] The firmware builds successfully.
- [ ] The firmware installs on the TempoTec Variations V1.
- [ ] The complete recording workflow has been tested on the actual device.

## 15. Version policy

This document defines the agreed functional scope of CRA V1.

Changes to the V1 scope must be deliberate and documented.

Implementation details may change as the Sonix architecture is better understood, but they must not silently alter the functional requirements.

Features explicitly deferred to V2 must remain excluded from the V1 workflow.

---

**End of CRA V1 Specification**