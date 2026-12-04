# Cassette Recording Assistant — Project Charter

## Goal

Build CRA V1 for the TempoTec Variations V1: prepare an album or saved playlist for cassette recording, scan its tracks, calculate and review a valid Side A / Side B allocation, then manage playback through Sonix Player's existing engine. At Side A completion, playback must stop and wait indefinitely for the user to flip the tape and press a dedicated Continue control.

## Not building

- An audio recorder, separate playback engine, or cassette-deck hardware controller.
- Deep Verification or exhaustive media-integrity checking.
- Automatic reverse, reverse detection, countdowns, timed allowances, or automatic Side B start.
- Interruption-recovery Continue/Abort workflow.
- A CRA-specific gapless mode/toggle.
- Remote streaming or temporary streaming-cache sources.
- Manual multi-select track picking, track splitting, or automatic reordering.

## Milestones

- **M1 — Safe playback foundation:** verify and complete playback ownership, side boundaries, queue/context preservation, cleanup and transport safeguards.
- **M2 — Preparation core:** define and implement safe Fast Scan, duration handling, cassette capacities and tested allocation results.
- **M3 — Preparation experience:** select albums/playlists, configure capacity, present scan findings and review both side allocations before playback.
- **M4 — End-to-end CRA session:** connect the reviewed plan to playback; complete Side A, indefinite flip wait, dedicated Continue, Side B and abort/cleanup.
- **M5 — Verification and release:** host tests, translation checks, target firmware build, emulator checks where useful, and physical-device validation.

## Pieces and how they connect

| Piece | Responsibility | Main paths / contracts |
|---|---|---|
| Sonix library and playlist | Supplies ordered album/playlist tracks | `sonix-player/src/system/library/`, `sonix-player/src/system/playback/playlist.*` |
| CRA allocation core | Computes a valid contiguous cassette split | `sonix-player/src/system/playback/cra.*` |
| CRA session state | Owns the private ordered track sequence and manual-flip states | `sonix-player/src/system/playback/cra_session.*` |
| Playback integration | Starts managed tracks, intercepts completion and restores ordinary playback | `device_state.*`, `gui/nowplaying/player.c`, audio APIs |
| Preparation UI and scan | Source/capacity selection, Fast Scan, corrections and allocation review | To be designed within the existing LVGL UI |
| Verification | Host tests and GitHub Actions; then firmware and device checks | `sonix-player/tests/`, `.github/workflows/cra-host-tests.yml`, firmware workflow |

## Rules that must stay true

- The approved V1 scope in [CRA_TECHNICAL_HANDOFF_V1.md](CRA_TECHNICAL_HANDOFF_V1.md) controls product behavior; older or conflicting notes do not override it.
- Preserve source order and original album/playlist data. Never split or silently omit a track.
- Use the existing Sonix playback engine and preserve the user's ordinary playback context and saved preferences.
- Side A must stop at its boundary; only dedicated Continue starts Side B.
- Keep the existing audio-input recorder separate and untouched.
- Distinguish verified source behavior, host tests, firmware builds, emulator behavior and physical-device evidence.

## Supporting records

- **Current status / next action:** STATE.md
- **Single authorised work unit:** TASK.md
- **Coding-agent rules:** AGENTS.md
- **New accepted-work history:** PROJECT_CHECKLIST.md
- **Current verified technical map:** TECHNICAL_HANDOFF.md
- **Approved V1 scope and acceptance criteria:** CRA_TECHNICAL_HANDOFF_V1.md

Existing CRA documents are retained unmodified as reference. The old SOP and immediate-work pointer are not the active workflow or task queue.
