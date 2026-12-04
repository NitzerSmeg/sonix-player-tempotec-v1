# CRA Immediate Work

**Project:** Cassette Recording Assistant (CRA) — V1  
**Branch:** `cra-integration`  
**Last updated:** 2026-12-04 11:36:14 AM PST (America/Los_Angeles)  
**Baseline commit:** `ec7e19aee0d6ad6e5354fe3aa35f15119ea27ad4`

> This is the short, current work pointer. It identifies only the next immediate tasks and why they matter to the approved V1 scope. It does not define or change requirements. The authoritative scope, workflow and acceptance criteria remain in the [CRA V1 Technical Handoff](CRA_TECHNICAL_HANDOFF_V1.md).

## Next immediate steps

- Guard the crossfade handoff callback so a pending handoff cannot advance or persist the ordinary queue after CRA starts. *(Handoff §§3.6, 6.3–6.4; Gate 4.)*
- Make the Side A boundary deterministic by preventing held gapless audio from continuing into Side B, without changing the user's saved gapless preference. *(Handoff §§3.5–3.6, 6.4; Gate 4.)*
- Capture and restore the user's original crossfade enabled state, mode and duration on both normal completion and abort. *(Handoff §§3.6–3.7, 6.4; Gate 4.)*
- Prevent physical Next/Previous input from silently aborting CRA and then operating on the ordinary queue. *(Handoff §§3.5–3.7; Gate 4.)*
- Add regression tests for boundary handling, queue integrity and runtime-setting restoration before moving on to the preparation workflow. *(Handoff §5, Acceptance Criteria 9 and 13–15; Gate 6.)*

## Update rule

When an immediate task is completed and verified, update **Last updated**, **Baseline commit**, and this list so it contains only the work that remains next. Remove completed items rather than keeping a running history here; record implementation and verification history in `CRA_V1_CHECKLIST.md`. Keep each bullet to one line and map it to the relevant handoff section or gate.

**Priority rule:** Work through this list in order, one task at a time. Do not expand V1 scope or start later-stage work until the current task has been verified. If the audit changes the recommended order, revise this document and explain why.
