# TASK.md — Audit CRA Playback-Context Preservation

- **Serves milestone:** M1 — Safe playback foundation
- **Objective:** Trace CRA start, managed track changes, Continue, normal completion and abort. Establish from source whether the user's ordinary playlist/queue (type, order, current item/index and persisted state) remains intact, what playback state is restored, and which contexts are safe or must be rejected. Record verified findings and specific gaps in TECHNICAL_HANDOFF.md. This is an inspection/documentation task; make no source-code changes.
- **Files to provide / authorised to inspect:**
  - `CRA_TECHNICAL_HANDOFF_V1.md`
  - `sonix-player/src/system/playback/device_state.c`
  - `sonix-player/src/system/playback/device_state.h`
  - `sonix-player/src/system/playback/playlist.c`
  - `sonix-player/src/system/playback/playlist.h`
  - `sonix-player/src/system/playback/cra_session.c`
  - `sonix-player/src/system/playback/cra_session.h`
  - `sonix-player/tests/test_cra_session.c`
- **Files authorised to change:** `TECHNICAL_HANDOFF.md` only. No source files or retained CRA reference documents.
- **Interfaces / rules that must not change:** V1 behavior in CRA_TECHNICAL_HANDOFF_V1.md; existing playlist contracts; public CRA controller/session APIs; the ordinary queue must not be replaced or persisted with temporary CRA tracks.
- **Relevant decisions:** CRA uses the existing Sonix engine and a private ordered path sequence. Never infer full restoration from a managed-play function name.
- **Out of scope:** Implementation, refactoring, UI work, Fast Scan, changes to V1 scope, edits to legacy CRA documents.
- **Done check:** TECHNICAL_HANDOFF.md contains an evidence-backed lifecycle map for start/track transition/Continue/completion/abort; states exactly what queue and playback context are preserved, persisted or restored; identifies unsupported/unverified cases and test gaps; labels source facts versus inference; cites paths and symbols. Confirm no source or legacy-reference file changed.

**Worker stop rule:** If a necessary caller, dependant, persistence path or fact is outside the authorised list, reply exactly `NEED: <file or fact> because <reason>` and stop.
