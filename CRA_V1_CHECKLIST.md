# CRA V1 Implementation Checklist

**Project:** Cassette Recording Assistant (CRA)  
**Target:** TempoTec Variations V1  
**Repository:** NitzerSmeg/sonix-player-tempotec-v1  
**Branch:** `cra-integration`  
**Display:** 240 × 320 LVGL

> **Scope authority:** `CRA_TECHNICAL_HANDOFF_V1.md` is the authoritative V1 requirements and architecture document. This checklist tracks implementation and verification; it does not add or change product scope. If an item here conflicts with the handoff, the handoff wins.
>
> **Status convention:** `[ ]` not verified complete; `[x]` previously reported implemented or tested, but still subject to revalidation at the current branch tip; `[~]` partially implemented or requires audit. Do not promote an item to `[x]` without evidence recorded in the verification log.

---

## 1. Repository and project baseline — Gate 0

- [ ] Confirm repository is `NitzerSmeg/sonix-player-tempotec-v1`.
- [ ] Confirm work is on `cra-integration`.
- [ ] Record branch-tip commit SHA before substantive changes.
- [ ] Read this checklist and `CRA_TECHNICAL_HANDOFF_V1.md`.
- [ ] Inspect the current CRA source, tests and workflow files at the branch tip.
- [ ] Identify all CRA-related modifications to existing Sonix Player files.
- [ ] Preserve the existing audio-input recorder; do not repurpose `taperecorder.c/.h`.
- [ ] Record verified facts separately from assumptions and historical notes.

## 2. V1 workflow and source requirements — Gate 1 / Gate 3

- [ ] User can choose a library album.
- [ ] User can choose a saved playlist.
- [ ] Album tracks load in the album's existing order.
- [ ] Playlist tracks load in saved playlist order.
- [ ] Source album/playlist is not modified.
- [ ] No separate multi-select track-picking workflow is introduced.
- [ ] Every source track is accounted for; no track is silently omitted.
- [ ] Ordinary local library tracks are eligible, including permanent downloaded files represented as ordinary local tracks.
- [ ] Remote streams and temporary streaming-cache tracks are excluded with a clear reason.
- [ ] Special media/cache ownership is classified accurately; do not reject a local download solely because of its service origin.
- [ ] If any source track blocks preparation, show which track and why.

## 3. Cassette capacity — Gate 2 / Gate 3

- [ ] C46: 46 minutes total, 23 minutes per side.
- [ ] C60: 60 minutes total, 30 minutes per side.
- [ ] C90: 90 minutes total, 45 minutes per side.
- [ ] C100: 100 minutes total, 50 minutes per side.
- [ ] C110: 110 minutes total, 55 minutes per side.
- [ ] C120: 120 minutes total, 60 minutes per side.
- [ ] Custom total cassette duration is supported.
- [ ] Custom side capacity is exactly half the entered total duration.
- [ ] Units and validation limits are clear in the UI.
- [ ] Track durations are normalized upward to whole seconds for capacity calculations.
- [ ] Tests cover each preset, custom values, invalid values and rounding boundaries.

## 4. Fast Scan — Gate 2 / Gate 3

- [ ] Define scan result classes: pass, warning/estimated, and blocking error.
- [ ] Document each probe, its source API/evidence and whether it is safe without starting normal playback.
- [ ] Check track existence and basic file accessibility.
- [ ] Check whether the existing playback stack can open the format, to the extent safely testable.
- [ ] Detect failed file opens.
- [ ] Obtain duration and classify it as exact, estimated or unknown.
- [ ] Report track-level findings and actionable blocking reasons.
- [ ] Permit manual duration entry only for otherwise eligible tracks with unknown duration.
- [ ] Manual duration entry cannot override missing files, unsupported formats, inaccessible paths or failed opens.
- [ ] Estimated durations remain identified as estimates in results/review.
- [ ] Fast Scan is described as a practical preflight, not exhaustive integrity verification.
- [ ] Deep Verification is not implemented or invoked in V1.
- [ ] Scan never silently skips a track.

## 5. Automatic side allocation — Gate 2

- [x] Preserve source track order.
- [x] Never split a track.
- [x] Only consider contiguous split points (Side A prefix, Side B suffix).
- [x] Require both sides to fit their per-side capacities.
- [x] Select the valid split with the smallest absolute difference between side durations.
- [x] Report when no valid split exists.
- [ ] Revalidate the existing allocator and its tests against the current handoff.
- [ ] Confirm tie-breaking behavior is deterministic and documented.
- [ ] Confirm every source track appears exactly once in the result.
- [ ] Return the Side A and Side B track lists.
- [ ] Return planned duration and remaining capacity for each side.
- [ ] Carry estimated-duration warnings into the review result.
- [ ] Test empty/one-track inputs and all boundary conditions supported by the API.

## 6. Preparation and review experience — Gate 3 / Gate 5

- [ ] Provide a discoverable CRA entry point.
- [ ] Present album and playlist source selection.
- [ ] Present cassette preset and custom-duration selection.
- [ ] Run Fast Scan before allocation is accepted.
- [ ] Present scan findings, including blocking errors and estimated durations.
- [ ] Provide eligible unknown-duration manual corrections.
- [ ] Present the complete Side A and Side B allocations.
- [ ] Present each side's planned duration and remaining capacity.
- [ ] Make it possible to review the result before playback begins.
- [ ] Starting playback requires an explicit user action after review.
- [ ] Layout is usable on the 240 × 320 display; long track lists and warnings remain navigable.
- [ ] Do not ask the user to choose the last Side A track manually; allocation is automatic.

## 7. Playback integration and side boundaries — Gate 4

- [ ] Use the existing Sonix Player playback engine.
- [ ] Play Side A in allocated order.
- [x] Existing CRA controller/session logic includes a manual flip-wait state (revalidate at branch tip).
- [x] Dedicated Continue action exists in the reported Now Playing integration (revalidate at branch tip).
- [x] Normal Play/Pause is guarded from bypassing the flip prompt in the reported integration (revalidate at branch tip).
- [ ] At the end of the final Side A track, prevent ordinary queue advancement and stop playback at the boundary.
- [ ] Show a clear persistent prompt such as **SIDE A COMPLETE — FLIP TAPE**.
- [ ] Wait indefinitely; no countdown or timed allowance.
- [ ] Only the dedicated Continue action starts Side B.
- [ ] Continue starts the first Side B track exactly once.
- [ ] Side B plays in allocated order.
- [ ] Stop after the final Side B track and complete the session.
- [ ] Preserve necessary special playback completion handling (for example podcast/DLNA paths) without bypassing CRA boundaries.
- [ ] Handle track-open/playback failure during CRA safely and visibly.
- [ ] Verify normal non-CRA playback after CRA completes or aborts.

## 8. Queue, playback context and cleanup — Gate 4

- [x] Managed CRA playback entry points were reported as added to avoid replacing/persisting the user's playlist queue (revalidate actual call paths).
- [x] Capture of previous track, position and playback status was reported (revalidate completeness).
- [x] Restoration of previous track/position was reported (revalidate all exit paths).
- [ ] Snapshot and restore queue type and source information, not just a flattened path list.
- [ ] Preserve library-backed queue specifications/query data.
- [ ] Preserve appended tracks and their queue slots/positions.
- [ ] Determine which special/streaming queue types can be safely snapshotted.
- [ ] Reject CRA start with a clear explanation when the current context cannot safely be restored.
- [ ] Inspect every CRA start/track-transition/continue/abort/complete call for queue mutation and persistence side effects.
- [ ] Verify temporary CRA playback does not overwrite saved queue or playback mode.
- [ ] Use one common cleanup path for normal completion and abort.
- [ ] Cleanup restores the original context where supported and leaves no CRA state active.
- [ ] Document any technically unsupported restoration context and verify it is rejected before CRA starts.

## 9. Crossfade and gapless safeguards — Gate 4

### Crossfade

- [x] Prevent crossfade staging during an active CRA session (reported; revalidate).
- [x] Invalidate any pending crossfade plan when CRA starts (reported; revalidate).
- [ ] Determine and preserve the original crossfade enabled state.
- [ ] Preserve crossfade mode and duration.
- [ ] Suppress crossfade for the full CRA session and across the side boundary.
- [ ] Apply temporary runtime overrides without writing persistent user configuration.
- [ ] Restore the original runtime crossfade state on completion and abort.

### Gapless

- [ ] Inspect gapless implementation and the effect of changing it during active playback.
- [ ] Ensure gapless cannot start a track beyond the current cassette-side boundary.
- [ ] Do not change the user's saved gapless preference.
- [ ] Do not add a CRA-specific gapless toggle or mode.
- [ ] Test both sides with gapless enabled in the user's normal settings.

## 10. Abort and completion — Gate 4

- [ ] User can abort CRA from supported active states.
- [ ] Abort stops CRA-owned playback and releases CRA resources.
- [ ] Abort restores the original playback context where supported.
- [ ] Abort restores temporary crossfade/runtime settings.
- [ ] Normal Side B completion stops CRA and runs the same cleanup path.
- [ ] Completion and abort do not alter saved playback preferences.
- [ ] Verify normal player operation after both completion and abort.

## 11. Host and integration testing — Gate 2 / Gate 4 / Gate 6

### Allocation tests

- [x] Host allocation/session tests have previously passed in GitHub Actions (revalidate against current branch tip).
- [ ] Test each cassette preset.
- [ ] Test custom cassette durations.
- [ ] Test a source that fits on Side A.
- [ ] Test a source requiring both sides.
- [ ] Test exact-capacity boundaries.
- [ ] Test no valid contiguous split.
- [ ] Test a track longer than one side's capacity.
- [ ] Test exact and estimated durations.
- [ ] Test unknown duration and eligible manual correction.
- [ ] Test rounding upward to whole seconds.
- [ ] Test deterministic tie-breaking.
- [ ] Verify each track is allocated exactly once and order is preserved.

### Fast Scan tests

- [ ] Valid local track.
- [ ] Missing file.
- [ ] Unsupported format.
- [ ] Inaccessible path.
- [ ] Failed file open.
- [ ] Exact, estimated and unknown duration.
- [ ] Manual duration permitted only for otherwise eligible unknown-duration tracks.
- [ ] Permanent local download is not rejected solely due to service origin.
- [ ] Temporary cache and remote stream are rejected.
- [ ] No silent omission and no claim of exhaustive verification.

### Playback and restoration tests

- [ ] Side A track order and normal intra-side progression.
- [ ] Side A boundary with crossfade disabled and enabled in user settings.
- [ ] Side A boundary with gapless disabled and enabled in user settings.
- [ ] Flip prompt persists indefinitely until dedicated Continue.
- [ ] Play/Pause cannot bypass the flip prompt.
- [ ] Continue starts the first Side B track exactly once.
- [ ] Side B track order and final completion.
- [ ] Abort during Side A, flip-wait and Side B.
- [ ] Playback failure during a CRA session.
- [ ] Restore ordinary custom queue, current item, position and play/pause state.
- [ ] Restore library-backed queue specification and appended tracks, or reject unsupported context before start.
- [ ] Crossfade state/mode/duration restored without persistent preference changes.
- [ ] Saved gapless preference remains unchanged.
- [ ] Ordinary playback works after completion and abort.

## 12. Device verification and release — Gate 6

- [ ] Host tests and translation-key checks pass on the current commit.
- [ ] Target TempoTec V1 firmware build succeeds.
- [ ] Build artifact is validated and recorded.
- [ ] Install and launch on physical TempoTec V1.
- [ ] Verify the complete preparation workflow on device.
- [ ] Verify 240 × 320 layout, navigation and long-list behavior.
- [ ] Verify Side A stop, indefinite flip prompt, dedicated Continue and Side B completion.
- [ ] Verify no overlap, unintended advancement or omitted tracks.
- [ ] Verify cleanup and restoration after completion and abort.
- [ ] Verify existing Sonix Player playback and audio-input recorder remain functional.
- [ ] Record commit SHA, workflow run IDs, artifacts and exact test limitations.
- [ ] Update the technical handoff with verified status, defects and the next task.

---

## 13. Explicit V1 exclusions — do not implement

- Deep Verification or exhaustive media-integrity testing.
- Automatic reverse or reverse detection/control.
- Timed reverse allowance, countdowns or automatic Side B start/resume.
- Tape-end allowance.
- Interruption-recovery suspension workflow with Continue/Abort.
- CRA-specific gapless toggle or gapless mode.
- Manual multi-select track picking.
- Track splitting or automatic track reordering.
- Separate playback engine or direct recorder hardware control.
- Physical tape-position detection.

These exclusions are intentional. A proposed scope change must identify the affected requirement, reason, impact and alternative, and receive explicit user approval before the handoff or implementation is changed.

## 14. Verification log

Append an entry for each meaningful verification milestone. Do not record a feature as complete based only on the existence of a source file or API.

| Date | Commit SHA | Workflow/test | Result and limitations |
|---|---|---|---|
| TBD | TBD | Existing host allocation/session workflow | Previously reported passing; revalidation pending |

## 15. Next task sequence

1. Establish the current branch tip and inspect all CRA source, tests and workflows.
2. Audit the existing session/controller/player integration for queue mutation and persistence side effects.
3. Inspect pause/resume, track completion, gapless and crossfade runtime behavior.
4. Define and test Fast Scan result classes and safe probes.
5. Revalidate and complete the independent allocation core.
6. Implement source → cassette → Fast Scan → allocation → review.
7. Only then connect the reviewed preparation result to playback start.

**V1 completion rule:** The full workflow in `CRA_TECHNICAL_HANDOFF_V1.md` must be demonstrated, including safe source handling, Fast Scan, allocation/review, manual flip, Side B completion, cleanup and restoration. A state machine, host test pass, emulator run or firmware build alone does not constitute a complete V1 feature.
