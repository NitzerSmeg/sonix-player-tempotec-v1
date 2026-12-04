# CRA Project Checklist and Verification Record

This is the current methodology-era progress record. It records tasks accepted through the Plan / Work / human verification / Checkpoint workflow. It does not replace or rewrite the retained [legacy CRA_V1_CHECKLIST.md](CRA_V1_CHECKLIST.md).

## Status definitions

- **Not started**
- **In progress**
- **Blocked**
- **Implemented — verification pending**
- **Verified / accepted**
- **Deferred**
- **Superseded**

## Accepted task history

| Date | Task | Milestone | Checkpoint | Commit |
|---|---|---|---|---|
| 2026-12-04 | Audit CRA playback-context preservation | M1 | ACCEPT | `da69727db3c69ff77a6d9a735351ab441b86507e` |
| 2026-12-04 | Audit CRA crossfade, gapless and transport boundaries; record clarified V1 decisions | M1 | ACCEPT | `bbf5900520eeb473d839d7e4a3ea2177c92342ef` |

## Verification evidence

| Date | Commit SHA | Check / workflow | Actual result and limitations |
|---|---|---|---|
| 2026-12-04 | `bbf5900520eeb473d839d7e4a3ea2177c92342ef` | Independent documentary checkpoint | ACCEPT. Reviewed the completed audit against the inspection-only TASK.md done check and the approved V1 handoff; verified that the audit commit's clarification diff changes only `TECHNICAL_HANDOFF.md` (21 additions, 7 deletions). Source paths/symbols, conclusions, user decisions and verification limits are recorded. Software build/runtime tests were not applicable because this task made no executable changes; no runtime behavior is thereby verified. |

## Deferred items and risks

- Implement CRA-local crossfade exclusion and close the already-committed/pending handoff race; do not change persisted or global runtime audio settings.
- Correct Next/Previous abort handling to preserve the cassette side active at key detection. The precise restart point within that side remains unspecified and must be resolved before implementation.
- Gapless is optional and deferred; it must not delay V1.
- Bluetooth, DLNA and SonixLink are not supported CRA control paths in V1; leave their behavior unchanged unless a later approved task requires otherwise.
- No source changes, target firmware build, emulator run or physical-device validation were part of the accepted audit.

## Architecture review log

| Date / milestone or accepted-task count | Findings | Approved follow-up |
|---|---|---|
| | | |
