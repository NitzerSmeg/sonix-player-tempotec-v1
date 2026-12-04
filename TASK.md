# TASK.md — Audit CRA Crossfade, Gapless and Transport Boundaries

- **Milestone:** M1 — Safe playback foundation
- **Objective:** Trace runtime crossfade/gapless behavior and every relevant Now Playing transport path during CRA, especially the Side A boundary and flip wait. Determine whether crossfade can start or hand off a track, whether gapless can run past a side boundary, whether ordinary Play/Pause/Next/Previous or other controls can bypass dedicated Continue, and whether temporary audio settings can be safely restored without changing saved preferences. Record source evidence, gaps and a safe recommendation in TECHNICAL_HANDOFF.md. Inspection/documentation only; no source changes.
- **Inspect:** `CRA_TECHNICAL_HANDOFF_V1.md`; `sonix-player/src/system/playback/device_state.c/.h`; `sonix-player/src/system/playback/cra_session.c/.h`; `sonix-player/src/system/audio/audio.c/.h`; `sonix-player/src/system/audio/crossfade.c/.h`; `sonix-player/src/gui/nowplaying/player.c`.
- **Change only:** `TECHNICAL_HANDOFF.md`. Do not edit source or retained CRA reference documents.
- **Must preserve:** Crossfade enabled state, mode and duration; saved gapless preference; normal playback behavior; Side A hard stop; indefinite flip wait; dedicated Continue as the only Side B start; existing audio-input recorder.
- **Out of scope:** Code, refactoring, UI changes, new settings, launch flow and Fast Scan.
- **Done check:** Map relevant runtime setting getters/setters and persistence effects; trace crossfade staging/handoff, gapless transition and transport callbacks; identify any bypass or unverified caller; distinguish source facts from inference and cite symbols/paths. No source or legacy-reference changes.

**Stop rule:** If safe work requires an unauthorised caller, dependant or fact, reply exactly `NEED: <file or fact> because <reason>` and stop.
