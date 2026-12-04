# CRA Development Workflow SOP

**Project:** Cassette Recording Assistant (CRA) — V1  
**Repository:** `NitzerSmeg/sonix-player-tempotec-v1`  
**Working branch:** `cra-integration`

## 1. Purpose and document roles

This SOP defines how an AI assistant must orient itself, select the next task, carry out work, verify it, and keep the project documents current. Its purpose is to keep the immediate task connected to the approved V1 product goal without requiring the AI or user to reread the entire project history for every action.

The three project documents have distinct roles:

1. **[CRA Immediate Work](CRA_IMMEDIATE_WORK.md)** — the short operational pointer. It lists only the next immediate tasks, in priority order, and explains which larger-scope requirements each task serves. Start here to determine what work is currently next.
2. **[CRA V1 Technical Handoff](CRA_TECHNICAL_HANDOFF_V1.md)** — the authoritative product scope, user workflow, requirements, exclusions, architecture guidance, acceptance criteria and development gates. Use this to understand what a task means and why it matters.
3. **[CRA V1 Checklist](CRA_V1_CHECKLIST.md)** — the implementation and verification tracker. Use this to see what has been implemented, what remains unverified, and where to record test evidence.

**Authority order:** The Technical Handoff controls product scope. The Checklist records implementation and evidence but cannot change scope. Immediate Work prioritizes the next work but cannot create requirements or override either document. This SOP controls the process for consulting and updating those documents.

Older or historical CRA documents and conversation summaries are supporting context only. If they conflict with the V1 Technical Handoff, the V1 Technical Handoff wins. Do not revive an excluded feature because it appears in an older document, source comment or previous discussion.

## 2. Required start-of-session procedure

Before proposing or making a substantive CRA change:

1. Confirm the repository is `NitzerSmeg/sonix-player-tempotec-v1` and the working branch is `cra-integration`.
2. Read this SOP.
3. Read `CRA_IMMEDIATE_WORK.md` and identify the first outstanding task. Do not choose a later task simply because it looks easier.
4. Read the relevant sections of `CRA_TECHNICAL_HANDOFF_V1.md`, including the requirement, acceptance criterion, exclusions and development gate that the task references.
5. Read the relevant section(s) of `CRA_V1_CHECKLIST.md` to understand current implementation and verification status.
6. Check the current branch-tip commit and inspect the relevant source, tests and workflows at that exact branch state. Use repository evidence, not recollection, as the basis for technical conclusions.
7. Distinguish verified facts from assumptions, historical reports and unresolved questions.

If Immediate Work is missing, stale, or inconsistent with the authoritative handoff, resolve the document inconsistency before implementation. If a referenced task has already been completed, verify that claim against the current source and tests before removing it from the list.

Do not ask the user to repeat decisions already settled in the authoritative handoff. Ask one concise question only when an essential product decision is genuinely absent.

## 3. Select and scope the task

Work on **one immediate task at a time**, in the order shown in Immediate Work.

Before editing, establish a short task trace:

- Immediate Work bullet being addressed.
- Relevant Technical Handoff section(s) and acceptance criterion/criteria.
- Relevant Checklist item(s).
- Source files and tests expected to be involved.
- Verification required to call the task complete.

Keep the change as narrow as possible while satisfying the mapped requirement. Do not expand the V1 feature set, redesign unrelated behavior, or start a later task as a convenience.

If repository investigation shows that the listed task is incorrectly ordered, blocked, already complete, or based on a false assumption, do not silently substitute work. Explain the evidence and proposed adjustment, then update Immediate Work to reflect the corrected next step. If the adjustment changes product scope, follow Section 7 and obtain explicit user approval first.

## 4. Implement and verify

1. Inspect the complete relevant code path before editing; include callers, callbacks, state transitions, cleanup paths and persistence effects where applicable.
2. Make the smallest coherent implementation change that satisfies the mapped requirement.
3. Add or update regression tests for the behavior changed. Tests should cover relevant normal, boundary, failure and cleanup cases.
4. Run the most relevant available tests first, then broader required checks such as host tests, translation checks, emulator build or target firmware build as appropriate to the task.
5. Inspect actual test/build results. A source file or API existing is not proof that a feature works.
6. Record limitations accurately. A host test pass, successful firmware compilation, emulator behavior and physical-device validation are distinct evidence levels.
7. Do not claim a task is complete until its mapped acceptance criteria have been verified to the level required by the handoff.

If a test cannot be run, state why and leave the relevant checklist item unverified. Do not convert an assumption into a pass.

## 5. Update the project documents after verified work

After a meaningful task is completed and verified, update the documents in this order:

### 5.1 Update the Checklist

- Mark only the checklist items supported by the new evidence.
- Add a verification-log entry with the date, commit SHA, exact test/workflow and result, including limitations.
- Keep partially implemented or unverified items open.
- Do not mark an entire feature complete merely because one subtask or build passed.

### 5.2 Update Immediate Work

Reassess the remaining work against the Technical Handoff and current repository state.

- Remove the completed task from the immediate list; do not retain completed items as a history.
- Add only the next actionable tasks, in priority order.
- Keep each task to one concise bullet line.
- Each bullet must reference the relevant Technical Handoff section, acceptance criterion and/or development gate.
- If a task is blocked, state the blocker and the specific next action needed to resolve it.
- Do not list the entire V1 roadmap here. This file is deliberately a short operational pointer.

Update the metadata every time Immediate Work is substantively refreshed:

- **Last updated:** use the current local date and time, including AM/PM or 24-hour format, the time-zone abbreviation, and the IANA time-zone name. Example: `2026-12-04 11:36:14 AM PST (America/Los_Angeles)`.
- **Baseline commit:** record the exact branch-tip commit SHA that was inspected when the updated task list was prepared. This identifies the repository state on which the recommendations are based; it is not necessarily the commit that edits the document.

Obtain the current timestamp from a reliable current-time source at the time of the update. Never reuse an old timestamp, estimate the time, or use the Git commit timestamp as a substitute for the current local time. If the local time zone cannot be established, state the known UTC offset or use UTC explicitly rather than guessing.

### 5.3 Update the Technical Handoff only when appropriate

Do not routinely rewrite the Technical Handoff after implementation tasks. It is the stable scope and architecture reference.

Update it only when:
- An approved product-scope or acceptance-criteria change has been made;
- Verified architecture findings materially change the technical guidance; or
- Its implementation-status notes need correction to reflect current evidence.

Keep requirements, exclusions and implementation status clearly distinguished. Never change an approved requirement merely to make existing code appear compliant.

## 6. Commit and handoff discipline

- Keep documentation updates and source changes coherent and traceable.
- Use clear commit messages describing the actual change.
- After each repository write, fetch the changed file(s) again and verify the saved contents and branch.
- Record the resulting commit SHA in the verification log where relevant.
- At the end of a work session, report: what changed, what was verified, what remains unverified, the commit SHA, and the single next task.
- If no implementation work was performed, say so. Do not imply that documentation or audit work changed the firmware.

The Immediate Work document is a live pointer, not a project diary. The Checklist verification log and Git history preserve completed-work history.

## 7. Scope change control

The V1 Technical Handoff is authoritative. If implementation appears to require a new feature, changed user behavior, or removal/relaxation of an existing requirement:

1. Identify the exact handoff requirement or exclusion affected.
2. Explain why the current scope cannot be met as written, using repository evidence.
3. Describe the proposed change, its user-visible impact, testing impact and a scope-preserving alternative.
4. Wait for explicit user approval before changing the scope document or implementing the scope change.
5. After approval, update the Technical Handoff first, then align the Checklist and Immediate Work.

Do not infer approval from silence, a technical preference, or an old document.

## 8. V1 guardrails

- Preserve the exact user-approved V1 workflow in the Technical Handoff.
- Preserve album/playlist source order; do not introduce manual multi-select or track reordering.
- Keep Fast Scan distinct from Deep Verification; Deep Verification is excluded from V1.
- Keep manual cassette flip and dedicated Continue; do not introduce automatic reverse, timed allowance, countdown or interruption recovery.
- Preserve existing playback context and user settings; do not overwrite saved preferences for temporary CRA behavior.
- Keep CRA separate from the existing audio-input recorder. Do not repurpose `taperecorder.c/.h`.
- Do not silently omit source tracks or weaken source eligibility checks.
- Do not claim full V1 completion until the complete workflow and required target-device validation are demonstrated as specified in the Technical Handoff.

## 9. Quick operating loop

For every task, follow this loop:

**Immediate Work → Technical Handoff mapping → Checklist/source inspection → One scoped change → Tests and verification → Checklist evidence update → Immediate Work refresh (date, time, time zone, baseline SHA) → concise handoff.**

The next AI assistant should be able to begin by reading this SOP, then Immediate Work, then only the relevant portions of the Technical Handoff and Checklist. It must still inspect the current repository state before acting; these documents guide the work but do not replace source verification.
