# Agentic Findings

Date: 03.11.2026
Branch: `docs_update_user_stories`
Author: AI agent (Claude Code), on request of the project team

This report summarizes the findings of one agent session. The session covered three tasks:

1. Review of `AGENTS.md` for redundancy and length.
2. Comparison of `resources/UserStories/userStories.md` with `resources/Pflichtenheft/pflichtenheft.md`.
3. Rewrite of the user stories.

`pflichtenheft.md` and `AGENTS.md` were not changed.

## 1. Repository Facts Verified in This Session

| Claim in `AGENTS.md` | Finding | Evidence |
|:---|:---|:---|
| `Projektfortschritt.md` is the central status document | The file does not exist and has no git history | `git ls-files`, `git log --all` |
| `pflichtenheft.md` is in the repository root | The file is at `resources/Pflichtenheft/pflichtenheft.md` | `git ls-files` |
| LVGL pin is `9b8b8f8c` | Correct | `scripts/bootstrap.ps1` line 8 |
| FreeRTOS is absent in the simulator | FreeRTOS sources exist but are disabled by default | `simulator/CMakeLists.txt` line 11 (`USE_FREERTOS OFF`) |
| PR 19 is open toward develop | Probably outdated, the latest merged PR is 31 | `git log` |

## 2. Review of `AGENTS.md`

### 2.1 Size

The file has 1119 lines and about 4600 words. It is loaded into agent context in every session, so its length has a direct cost. A restructured version of about 250 to 350 lines would keep all rules.

### 2.2 Blocking Problems

1. `Projektfortschritt.md` is referenced about 20 times as the second highest authority, but it does not exist. Facts marked "according to progress" (roles, phase 2 lists, safe zone rule, PR 19) cannot be checked anywhere.
2. All references to `pflichtenheft.md` use a wrong path.
3. Volatile state is stored in an instruction file: PR 19 (three times), phase 2 done and open lists, person names and the LVGL pin. These details belong in the progress file or in the build script.
4. "FreeRTOS absent" should read "FreeRTOS disabled by default in the simulator".

### 2.3 Redundancy

| Topic | Sections | Suggested single location |
|:---|:---|:---|
| UI and hardware separation | 2.3, 4.1.12, 4.2.9, 4.2.10, 5.1, 10.2, 13, 22.2, 23, 30.5 | 10.2 with the lists from 13 |
| Progress file updates | 4.1.4, 4.1.11, 8, 16.2, 18, 22.3, 30.8 | 8 |
| No claims without verification | 4.1.15, 4.2.6, 4.2.13, 4.2.14, 6, 8.4, 12.1.3, 14.5, 16, 22.1 | 16 |
| Entry template | 8.2 and 27 are identical | 8.2 |
| Closing report | 17.1, 17.2, 26 | 26 |
| Contradictions and ambiguity | 3.1, 5.1, 7.1.4, 19 | 3.1 |
| Format rules | 0, 25.13, 25.14, 30.13, 30.14 | 0 |
| Language rule | 4.1.6, 14.1.5, 30.12 | 0 |
| Watch face rules | 11.1, 24.1, 24.2 | one of them |

### 2.4 Sections to Remove or Shorten

1. Section 1 is only a table of contents.
2. Section 24 copies feature requirements from `pflichtenheft.md` sections 2 and 3. This contradicts the rule not to invent requirements and will drift from the specification. Only agent specific rules should remain.
3. Section 6 should keep only the agent rule per phase.
4. Sections 18 and 25 restate earlier sections and can be merged into one checklist.
5. Section 30 should move to the top as the list of core rules.
6. Section 21 and parts of section 14 repeat generic agent behavior.

### 2.5 Unclear Rules

1. The dash ban includes comments and minus signs. Read literally, it conflicts with code, negative numbers and command line flags. It also conflicts with German compound words. It should be limited to prose.
2. The rule to document assumptions in `Projektfortschritt.md` cannot be followed while the file is missing.

### 2.6 Proposed Structure

1. Core rules.
2. Document hierarchy with correct paths.
3. Architecture rules: UI and hardware separation, mocks, structs, simulator, LVGL, FreeRTOS.
4. Verification rules.
5. Documentation and progress rules with one template.
6. One agent rule per phase or feature, with references to the specification.
7. Git conventions.
8. Closing report template.

### 2.7 Missing Reference for User Stories and UI UX Tasks

Requested by the project team: `AGENTS.md` should point agents to https://bschroedhtl.github.io/uiux/ for every task related to writing user stories and for UI UX specific tasks.

Proposed addition to `AGENTS.md` (new subsection in section 11, UI and UX Rules):

> ### 11.5 UI UX Reference
>
> For all tasks related to writing or reviewing user stories and for all UI UX specific tasks (screens, navigation, mockups, usability), consult https://bschroedhtl.github.io/uiux/ before starting.

Status: proposed, not yet applied to `AGENTS.md`. The user stories rewrite in this session (`3cae2a2`) was done without this reference and should be checked against it.

## 3. User Stories Compared With `pflichtenheft.md`

### 3.1 Coverage of the Original Five Stories

| Story | Specification | Gaps or contradictions |
|:---|:---|:---|
| 1 Time and date | 2.2, 3.1 | Lightmode and Darkmode missing |
| 2 Touch control | 2.3, 3.1, 4 | Swipe direction, menu symbols, return to watch face and latency below 100 ms missing; criteria not testable |
| 3 Alarm and timer | 2.4, 3.2 | One alarm time instead of several; vibration on expiry missing; timer reset missing; stopwatch with lap times missing |
| 4 Bluetooth | 2.5, 3.3 | Connection status, automatic search and temperature missing; data flow reversed (watch is BLE peripheral, phone sends) |
| 5 Step counter | 2.6, 3.4, 5.2 | Distance and active minutes missing; history length undefined |

### 3.2 Specification Features Without a Story

1. Stopwatch with lap times.
2. Compass.
3. Tic Tac Toe with AI opponent.
4. Lightmode and Darkmode.
5. Companion app as second actor.

### 3.3 Inconsistencies Inside the Project Documents

1. `FitnessData` in `pflichtenheft.md` section 6.2 lists only steps and distance. Sections 2.6 and 3.4 require active minutes. `AGENTS.md` section 10.3 already includes active minutes and therefore differs from the specification. This struct is a shared interface between UI and hardware teams and should be clarified before implementation.
2. Phone notifications appear in `resources/Mockups/Message_Mockup.png` and in the hardware table (vibration motor for messages), but the specification lists them only as a future extension.
3. `userStories.md` and `pflichtenheft.md` used dash characters and horizontal rules, which `AGENTS.md` section 0 forbids.

## 4. Changes Made in This Session

| Commit | File | Change |
|:---|:---|:---|
| `3cae2a2` | `resources/UserStories/userStories.md` | Rewritten: 12 stories instead of 5, references to specification sections, testable acceptance criteria, defined roles, open points section |
| this commit | `agentic-findings.md` | This report |

### 4.1 Assumptions in the New User Stories

1. The menu contains a settings entry, because switching the watch face and Darkmode needs a location and `Settings_Mockup.png` exists.
2. The daily step count restarts with each new day, derived from "tägliche Schritte" in section 2.6.
3. Synchronized time is stored in the RTC, derived from section 3.3 together with the reliability requirement in section 4.

### 4.2 Verification

1. Verified: content of the new user stories against `pflichtenheft.md` sections 2 to 5.
2. Verified: no dash characters in `userStories.md` (search with `grep`). This report contains dashes only where Markdown or technical names require them: table separator rows, the command flag `git log --all` and its own file name.
3. Not verified because no Markdown preview was rendered. Recommended check: open both files in the GitHub preview.
4. Not applicable: simulator build, because no code was changed.

## 5. Open Points

1. Decide whether `Projektfortschritt.md` should be created or whether `AGENTS.md` should stop referring to it.
2. Decide whether `FitnessData` gets an active minutes field. This needs an approved change of `pflichtenheft.md` section 6.2.
3. Decide whether phone notifications are in scope.
4. Define the maximum number of alarm times, the snooze duration, the distance calculation and the definition of an active minute.
5. Restructure `AGENTS.md` as proposed in section 2.6, as a separate documentation change. Include the UI UX reference from section 2.7.
6. Check the rewritten user stories against https://bschroedhtl.github.io/uiux/.
7. Review and merge PR 32 into `develop`.
8. The file name of this report contains a dash because it was requested this way. `AGENTS.md` section 0 asks new content to avoid dash characters, so `agentic_findings.md` would match the convention.
