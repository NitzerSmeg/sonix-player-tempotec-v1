# TASK.md — Audit CRA Playback-Context Preservation

- **Milestone:** M1 — Safe playback foundation
- **Objective:** Trace CRA start, managed track changes, Continue, completion and abort. Verify whether the ordinary queue (type, order, current item/index and persisted state) remains intact, what playback state is restored, and which contexts are safe or must be rejected. Record evidence and gaps in TECHNICAL_HANDOFF.md. Inspection/documentation only; no source-code changes.
- **Inspect:** `CRA_TECHNICAL_HANDOFF_V1.md`; `sonix-player/src/system/playback/device_state.c`, `device_state.h`, `playlist.c`, `playlist.h`, `cra_session.c`, `cra_session.h`; `sonix-player/tests/test_cra_session.c`.
- **Change only:** `TECHNICAL_HANDOFF.md`. Do not edit source or retained CRA reference documents.
- **Must preserve:** V1 behavior; existing playlist and CRA APIs; ordinary queue contents/order and saved queue state. Temporary CRA tracks must not replace or persist as the user's queue.
- **Relevant decision:** CRA uses the existing Sonix engine and a private ordered track sequence. Do not infer complete restoration from function names.
- **Out of scope:** Code, refactoring, UI, Fast Scan, scope changes and legacy-document edits.
- **Done check:** TECHNICAL_HANDOFF.md maps start, track transition, Continue, completion and abort; states exactly what queue/playback context is preserved, persisted or restored; identifies unsupported cases and test gaps; distinguishes source facts from inference and cites paths/symbols. No source or legacy-reference file changes.

**Stop rule:** If safe work requires an unauthorised caller, dependant or fact, reply exactly `NEED: <file or fact> because <reason>` and stop.
