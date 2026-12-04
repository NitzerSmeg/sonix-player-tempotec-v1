# AGENTS.md — CRA Development Rules

## Required project context

For every substantive task, read PROJECT.md, STATE.md, the complete active TASK.md, and the relevant sections of CRA_TECHNICAL_HANDOFF_V1.md. Read only the source files and facts authorised by TASK.md. Do not use old chat history or CRA_IMMEDIATE_WORK.md as the active task queue.

## Authority and retained documentation

- CRA_TECHNICAL_HANDOFF_V1.md is the approved V1 product-scope and acceptance authority.
- PROJECT.md summarises the approved goal and boundaries; it does not override the detailed handoff.
- STATE.md is the concise current position.
- TASK.md defines the one active authorised work unit.
- PROJECT_CHECKLIST.md records new accepted work and verification evidence.
- TECHNICAL_HANDOFF.md records the current verified technical map.
- Existing CRA documents, including CRA_WORKFLOW_SOP.md, CRA_IMMEDIATE_WORK.md, CRA_V1_CHECKLIST.md and older handoffs/specifications, are retained as reference. Do not rewrite, delete, rename or treat their old task order as current without explicit approval.

## Work boundaries

- Work only on the active TASK.md objective, files and done check.
- Make the smallest safe change. Do not silently expand scope or refactor unrelated Sonix code.
- Preserve the existing audio-input recorder; CRA is a playback scheduler, not a recorder.
- Do not implement features excluded by the V1 handoff.
- Inspect necessary callers, dependants, shared interfaces and persistence behavior; the file list is not permission to ignore dependencies.
- If safe work requires an unauthorised file or fact, respond exactly `NEED: <file or fact> because <reason>` and stop.
- If new information changes scope or the done check, return to Plan.

## Verification and reporting

- Report exact files changed, assumptions, checks actually run and their actual results.
- Distinguish host tests, translation checks, target firmware compilation, emulator behavior and physical-device validation.
- Never claim an unrun check passed.
- The worker does not accept its own work. The user/operator reviews the diff and supplies actual done-check output to a separate Checkpoint session.
- Checkpoint outcomes are ACCEPT, FIX, REPLAN or BLOCKED. After two unsuccessful FIX attempts, replan.
- Do not change CRA_TECHNICAL_HANDOFF_V1.md or approved V1 behavior without explicit project-owner approval.

## User/environment constraints

- Give one practical action at a time and explain its purpose.
- For Windows PowerShell, provide single-line commands only.
- Prefer GitHub Actions for firmware builds; do not require Ubuntu/WSL installation.
- Keep the workflow usable with ordinary GitHub/ChatGPT free-tier capabilities.
- Do not touch the separate AI-Development-Methodology repository while working on CRA.
