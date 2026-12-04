# CRA_V1_CHECKLIST.md

# Cassette Recording Assistant — V1 Implementation Checklist

**Target device:** TempoTec Variations V1  
**Base project:** Sonix Player for TempoTec V1  
**Display:** 240 × 320 LVGL  
**Development branch:** `cra-integration`  
**Status:** Proposed implementation checklist

---

## 1. Project preparation

- [ ] Confirm the working repository is the user's fork.
- [ ] Confirm all CRA development takes place on `cra-integration`.
- [ ] Preserve an untouched backup of the original working repository.
- [ ] Review the current project structure before adding files.
- [ ] Identify existing playback, playlist, audio, and LVGL interfaces.
- [ ] Avoid replacing existing recorder or audio-input functionality.
- [ ] Keep CRA code isolated in appropriately named files and modules.
- [ ] Document any changes to existing Sonix Player files.

## 2. Core CRA module

- [ ] Create a dedicated CRA module.
- [ ] Define a clear CRA session state.
- [ ] Define cassette configuration and capacity data.
- [ ] Define track-list and track-duration data structures.
- [ ] Define side allocation results.
- [ ] Define recorder profile data.
- [ ] Define transition-mode settings.
- [ ] Define scan results and error reporting.
- [ ] Define start, pause, continue, abort, and completion operations.
- [ ] Ensure CRA can be inactive without changing normal playback behaviour.

## 3. Supported source material

- [ ] Support albums.
- [ ] Support playlists.
- [ ] Preserve the source order.
- [ ] Do not modify the original album or playlist.
- [ ] Accept exact track durations.
- [ ] Accept estimated track durations.
- [ ] Allow manual duration entry when a duration is unknown.
- [ ] Reject missing files.
- [ ] Reject unsupported formats.
- [ ] Reject inaccessible paths and failed file opens.
- [ ] Do not reject permanent local downloads solely because they originated from a streaming service.
- [ ] Exclude temporary streaming-cache files and remote streams from V1.
- [ ] Never silently omit a track.

## 4. Cassette configuration

- [ ] Provide C46 preset — 23 minutes per side.
- [ ] Provide C60 preset — 30 minutes per side.
- [ ] Provide C90 preset — 45 minutes per side.
- [ ] Provide C100 preset — 50 minutes per side.
- [ ] Provide C110 preset — 55 minutes per side.
- [ ] Provide C120 preset — 60 minutes per side.
- [ ] Provide custom total cassette duration.
- [ ] Calculate custom side capacity as half the total duration.
- [ ] Display the selected cassette type and side capacity.
- [ ] Use whole-second duration calculations, rounding track durations up.

## 5. Track allocation

- [ ] Preserve the original track order.
- [ ] Never split a track between cassette sides.
- [ ] Find a contiguous split between tracks.
- [ ] Require both sides to fit within their respective capacities.
- [ ] Select the valid split with the smallest difference between side durations.
- [ ] Report when no valid split exists.
- [ ] Display the tracks assigned to Side A.
- [ ] Display the tracks assigned to Side B.
- [ ] Display each side's planned duration.
- [ ] Display remaining capacity on each side.
- [ ] Ensure the allocation includes every source track exactly once.

## 6. Fast Scan

- [ ] Implement V1 Fast Scan.
- [ ] Check for missing files.
- [ ] Check for unsupported formats.
- [ ] Check for inaccessible paths.
- [ ] Check for failed file opens.
- [ ] Identify unknown or unavailable durations.
- [ ] Identify estimated durations.
- [ ] Perform inexpensive checks that are practical on the device.
- [ ] Present scan findings clearly.
- [ ] Permit manual duration entry only for eligible unknown-duration tracks.
- [ ] Do not allow manual duration entry to override actual file errors.
- [ ] Do not describe Fast Scan as a complete file-integrity test.
- [ ] Do not invoke Deep Verification in V1.
- [ ] Do not silently skip failed tracks.

## 7. Recorder profiles

- [ ] Create a recorder-profile data structure.
- [ ] Allow the user to create and name profiles.
- [ ] Allow the user to select a transition mode for each profile.
- [ ] Store tape-end allowance.
- [ ] Store manual Side B start allowance.
- [ ] Store automatic reverse allowance.
- [ ] Provide sensible initial defaults of 8 seconds for each allowance.
- [ ] Allow the user to edit each allowance independently.
- [ ] Save profiles persistently.
- [ ] Load the selected profile when configuring a CRA session.
- [ ] Avoid changing a profile when merely changing settings for a one-off session, unless explicitly requested.

## 8. Transition modes

### 8.1 Manual flip

- [ ] Finish Side A.
- [ ] Pause CRA playback at the side boundary.
- [ ] Display a clear instruction to flip the cassette.
- [ ] Wait for the user to press Continue.
- [ ] Apply the configured Side B start allowance after Continue.
- [ ] Resume Side B after the allowance.
- [ ] Do not use a fixed flip countdown.
- [ ] Do not start Side B automatically before user confirmation.

### 8.2 Automatic reverse

- [ ] Start CRA playback and the recorder together.
- [ ] Finish Side A at the planned boundary.
- [ ] Pause CRA playback.
- [ ] Allow the recorder to perform its automatic reverse operation.
- [ ] Measure the configured reverse allowance from the beginning of the CRA pause.
- [ ] Resume Side B after the allowance.
- [ ] Make the reverse allowance independently configurable.
- [ ] Do not assume the device can detect the recorder's physical reverse operation.

### 8.3 Tape-end allowance

- [ ] Implement a separately configurable tape-end allowance.
- [ ] Use 8 seconds as the initial default.
- [ ] Keep it independent of manual flip and automatic reverse allowances.
- [ ] Confirm its precise playback timing and intended effect during implementation before finalising the behaviour.

## 9. Playback integration

- [ ] Use the existing Sonix Player playback engine.
- [ ] Use existing playback controls wherever practical.
- [ ] Do not create a separate audio playback engine.
- [ ] Ensure CRA playback follows the planned track order.
- [ ] Intercept normal track completion while a CRA session is active.
- [ ] Prevent automatic advancement beyond the Side A boundary.
- [ ] Prevent automatic advancement beyond the Side B boundary.
- [ ] Stop playback after the final planned track.
- [ ] Ensure the CRA schedule cannot be bypassed by normal queue behaviour.
- [ ] Handle playback errors during an active session.
- [ ] Ensure normal playback resumes working after CRA ends.

## 10. Queue and playback-state preservation

- [ ] Capture the original playback context before starting CRA.
- [ ] Preserve the original queue contents and order.
- [ ] Preserve the current track.
- [ ] Preserve the current playback position.
- [ ] Preserve the user's playback mode.
- [ ] Preserve queue type and source information where possible.
- [ ] Preserve library-backed queue specifications rather than flattening them into a list of paths.
- [ ] Account for appended tracks and their queue positions.
- [ ] Determine which streaming and special queue types can be safely restored.
- [ ] Reject unsupported starting contexts safely rather than risking queue loss.
- [ ] Restore the original playback context when CRA ends or is aborted, where technically supported.
- [ ] Verify that temporary CRA queue changes do not overwrite the user's saved playback mode.

**Implementation caution:** Existing queue persistence is not the same as temporary session restoration. The CRA implementation must explicitly manage the original playback context.

## 11. Crossfade and gapless handling

### Crossfade

- [ ] Prevent crossfade during an active CRA session.
- [ ] Invalidate any pending crossfade plan when CRA starts.
- [ ] Preserve the user's original crossfade enabled state.
- [ ] Preserve the user's crossfade mode.
- [ ] Preserve the user's crossfade duration.
- [ ] Do not write temporary CRA settings into persistent user configuration.
- [ ] Restore normal crossfade behaviour when CRA ends or is aborted.

### Gapless

- [ ] Prevent gapless playback from bypassing CRA side boundaries.
- [ ] Temporarily disable gapless where necessary.
- [ ] Preserve the user's original gapless setting.
- [ ] Restore the original setting when CRA ends or is aborted.
- [ ] Verify that a track cannot automatically begin beyond a cassette-side boundary.

## 12. Session interruption

- [ ] Detect unexpected playback interruption.
- [ ] Suspend the CRA schedule when playback is interrupted.
- [ ] Display an interruption message.
- [ ] Offer Continue.
- [ ] Offer Abort.
- [ ] Do not silently advance the schedule while playback is interrupted.
- [ ] Ensure Continue resumes from a valid and predictable state.
- [ ] Ensure Abort restores normal playback settings and context where supported.

## 13. User interface

- [ ] Design for the 240 × 320 LVGL display.
- [ ] Provide an entry point for Cassette Recording Assistant.
- [ ] Provide album and playlist selection.
- [ ] Provide cassette preset selection.
- [ ] Provide custom cassette duration entry.
- [ ] Provide recorder-profile selection.
- [ ] Provide scan results.
- [ ] Provide manual duration correction for eligible tracks.
- [ ] Provide a clear Side A / Side B allocation view.
- [ ] Display planned side durations and remaining capacity.
- [ ] Provide a session confirmation screen.
- [ ] Display current track and side during recording.
- [ ] Display progress through the current side.
- [ ] Display a clear manual flip prompt.
- [ ] Display automatic reverse waiting status.
- [ ] Provide Continue and Abort controls when appropriate.
- [ ] Provide clear completion and error messages.
- [ ] Keep controls readable and usable on the small screen.

## 14. Session completion and abort

- [ ] Detect successful completion of Side B.
- [ ] Stop CRA playback at the end of the session.
- [ ] Display a completion message.
- [ ] Remove temporary CRA playback restrictions.
- [ ] Restore crossfade settings.
- [ ] Restore gapless settings.
- [ ] Restore the original playback context where supported.
- [ ] Ensure no CRA state remains active after completion.
- [ ] Apply the same cleanup requirements when the user aborts.
- [ ] Apply cleanup safely after an unexpected playback error.

## 15. Testing

### Allocation tests

- [ ] Test each standard cassette preset.
- [ ] Test custom cassette durations.
- [ ] Test a playlist that fits entirely on Side A.
- [ ] Test a playlist that requires both sides.
- [ ] Test a playlist with an exact-capacity side.
- [ ] Test a playlist with no valid contiguous split.
- [ ] Test tracks longer than one side's capacity.
- [ ] Test estimated durations.
- [ ] Test unknown durations with manual correction.
- [ ] Test rounding up to whole seconds.
- [ ] Verify every track is allocated exactly once.

### Scan tests

- [ ] Test valid local tracks.
- [ ] Test missing files.
- [ ] Test unsupported formats.
- [ ] Test inaccessible files.
- [ ] Test failed opens.
- [ ] Test unknown durations.
- [ ] Verify manual duration entry cannot override actual file errors.
- [ ] Verify Fast Scan does not claim full integrity verification.

### Playback tests

- [ ] Test normal playback through Side A.
- [ ] Test the Side A boundary.
- [ ] Test manual flip and Continue.
- [ ] Test manual Side B start allowance.
- [ ] Test automatic reverse allowance.
- [ ] Test the Side B boundary.
- [ ] Test final session completion.
- [ ] Test unexpected playback interruption.
- [ ] Test Continue after interruption.
- [ ] Test Abort during Side A.
- [ ] Test Abort during the side transition.
- [ ] Test Abort during Side B.
- [ ] Verify gapless cannot bypass a boundary.
- [ ] Verify crossfade cannot overlap a boundary.

### Restoration tests

- [ ] Test restoration of a normal custom queue.
- [ ] Test restoration of a library-backed queue.
- [ ] Test restoration of a queue with appended tracks.
- [ ] Test restoration of current track and position.
- [ ] Test restoration of playback mode.
- [ ] Test crossfade preference restoration.
- [ ] Test gapless preference restoration.
- [ ] Test normal playback after CRA completion.
- [ ] Test normal playback after CRA abort.
- [ ] Document unsupported queue types and expected behaviour.

### Device tests

- [ ] Build successfully for TempoTec Variations V1.
- [ ] Install and launch on the device.
- [ ] Verify the interface at 240 × 320.
- [ ] Verify playback stability.
- [ ] Verify Side A and Side B transitions.
- [ ] Verify manual flip workflow.
- [ ] Verify automatic reverse workflow.
- [ ] Verify no unexpected track overlap.
- [ ] Verify no unintended track omissions.
- [ ] Verify cleanup after completion and abort.
- [ ] Verify existing Sonix Player functionality remains intact.

## 16. V1 exclusions

The following are deliberately deferred:

- [ ] Deep Verification.
- [ ] Full file-integrity verification.
- [ ] Background validation.
- [ ] Validation caching.
- [ ] Automatic track reordering.
- [ ] Track splitting.
- [ ] Crossfade during CRA.
- [ ] Streaming-only and remote playback sources.
- [ ] A separate playback engine.
- [ ] Direct recorder hardware control.
- [ ] Physical tape-position detection.
- [ ] Automatic detection of recorder reverse completion.

These are not V1 acceptance requirements.

## 17. Release readiness

- [ ] All V1 acceptance requirements are implemented.
- [ ] All critical allocation tests pass.
- [ ] All critical playback-boundary tests pass.
- [ ] Queue and playback restoration limitations are documented.
- [ ] No known issue can silently omit a track.
- [ ] No known issue can bypass a cassette-side boundary.
- [ ] Crossfade and gapless settings are restored correctly.
- [ ] The firmware builds successfully.
- [ ] The plugin is tested on the actual TempoTec V1.
- [ ] Build and installation instructions are documented.
- [ ] The V1 implementation is committed to the development branch.
- [ ] A tested release package is produced.

---

## 18. Outstanding technical decisions

These items must be resolved during implementation rather than assumed:

1. **Queue restoration:** Determine which existing queue types can be snapshotted and restored safely, especially library-backed and streaming queues.
2. **Tape-end allowance:** Confirm its exact timing semantics and how it interacts with the planned track allocation and recorder workflow.
3. **Playback boundary control:** Confirm the safest way to pause at a track completion without allowing gapless or crossfade behaviour to start the next track.
4. **Temporary playback settings:** Implement temporary CRA overrides without changing persistent user preferences.

---

**V1 completion rule:** CRA V1 is ready only when it can scan, allocate, and play a supported album or playlist across cassette sides without splitting or silently omitting tracks, while respecting the selected transition mode and restoring normal player behaviour afterwards.