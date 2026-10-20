# AGENTS.md for Smartwatch SYP 4AHIF

This file is the central working instruction for AI agents and automated tools in this repository.
It is not intended as primary documentation for people.
Human facing documentation belongs in `README.md`, `pflichtenheft.md` and `Projektfortschritt.md`.

## 0. Format Rules for This File and All Project Documents

* No emojis are allowed.
* No dash characters are allowed.
* This includes hyphen like marks, en dash like marks, em dash like marks, minus signs used as separators and horizontal rules.
* Use periods, colons, parentheses, numbered lists and bullet lists with asterisks instead.
* This file follows these rules.
* New documents, comments, commit messages and descriptions follow these rules.
* Existing file names or external labels with special characters are not renamed without cause, but new content avoids such characters.

## 1. Purpose of This File

This file ensures that agents work consistently, traceably and in line with the project plan.

It answers:

1. Which documents are authoritative?
2. In which order should information be read?
3. What may be changed and what may not?
4. How is progress documented?
5. How are uncertainty, contradictions and open points handled?
6. Which rules apply to UI, simulator, hardware separation, mocks, data structures and tests?
7. How should agents communicate and hand over results?
8. What counts as done?

## 2. Project Understanding

This project develops a custom smartwatch based on an ESP32 S3 with a round touch display.

### 2.1 Core Goal

A transparent and extensible open source wearable should be created.
The project develops hardware and software instead of relying on closed commercial systems.

### 2.2 Key Project Parts

1. Hardware prototyping with ESP32 S3, display, sensors, RTC, battery and vibration motor.
2. Software development in C and C++.
3. UI with LVGL on a round 240x240 display.
4. PC simulator for early UI development without a physical watch.
5. Time functions: alarm, timer and stopwatch.
6. Connectivity: BLE connection to a smartphone.
7. Fitness and sensor functions: step counter, activity history and compass.
8. Application: Tic Tac Toe.
9. Documentation and project progress as living artifacts.

### 2.3 Important Project Reality

The project works on two tracks.

1. Software and UI in the simulator run early and independent from final hardware.
2. Hardware, drivers and integration happen in parallel or later by the hardware team.

Central architecture rule:

> UI code never accesses hardware registers, I2C, GPIO, SPI, BLE hardware or sensor near drivers directly.
> It works against structs, interfaces, abstractions and mocks.

This rule comes from section 6.2 of `pflichtenheft.md` and is emphasized in `Projektfortschritt.md`.

## 3. Authoritative Document Hierarchy

Agents must evaluate information in this order.

1. `pflichtenheft.md`
   * binding requirements.
   * functional scope.
   * non functional requirements.
   * system architecture.
   * data model basics.
2. `Projektfortschritt.md`
   * current state.
   * open tasks.
   * next steps.
   * changelog.
   * roles and blockers.
3. `README.md`
   * project proposal.
   * overall overview.
   * phase planning.
   * budget, risks and context.
4. Code, configuration, scripts and build system
   * actual implementation.
   * technical reality.
   * detailed behavior.
5. Discussions, issues, pull request descriptions and commit messages
   * extra context.
   * decision reasons.
   * review history.

### 3.1 On Contradictions

If documents contradict each other:

1. Do not decide silently.
2. Name the contradiction explicitly.
3. Check whether it is outdated information, plan versus reality, target versus current state, typo or real ambiguity.
4. If possible, point to the authoritative source.
5. If it has technical impact, ask a targeted question or document an assumption.

Principle:

1. `pflichtenheft.md` describes the target state.
2. `Projektfortschritt.md` describes the current state.
3. `README.md` describes the project frame.
4. Code describes the actual implementation.

## 4. General Working Rules

### 4.1 Must Do

1. Work incrementally.
2. Keep changes small, focused and reviewable.
3. Read relevant context before changing files.
4. Update documentation after every meaningful change.
5. Use existing terminology from project documents.
6. Use English for this file and for agent instructions unless another language is explicitly required.
7. Reference sections of `pflichtenheft.md` when requirements matter.
8. Reference `Projektfortschritt.md` when status matters.
9. Document assumptions explicitly.
10. Document blockers explicitly.
11. Maintain the changelog in `Projektfortschritt.md`.
12. Keep separation between UI and hardware strict.
13. Prefer mocks and stubs in the simulator over real hardware dependencies.
14. Keep code, docs and progress consistent.
15. Report unverified states honestly.

### 4.2 Must Not

1. Do not invent requirements.
2. Do not change `pflichtenheft.md` without explicit approval.
3. Do not delete completed tasks from `Projektfortschritt.md` without archiving or marking them done.
4. Do not overwrite existing progress notes without comment.
5. Do not perform destructive actions without announcing them.
6. Do not claim something is tested without verification.
7. Do not add secrets, tokens, passwords or personal data.
8. Do not mix large refactoring with functional changes.
9. Do not ignore architecture separation between UI and hardware.
10. Do not place hardware dependent code in UI layers.
11. Do not remove simulator capabilities for simplicity without checking consequences.
12. Do not change build or tooling structure without documentation.
13. Do not mark hardware dependent items done without real hardware validation.
14. Do not claim the build passes without checking exit status or logs.

## 5. Roles and Responsibilities

According to `Projektfortschritt.md`:

1. Victor is responsible for UI, software, simulator, phase 2, phase 3, phase 5 game parts and UI parts of phase 4.
2. Paul, Elena and Annika are responsible for hardware and drivers, phase 1, sensor drivers, BLE drivers, RTC drivers and all hardware dependent items.
3. The shared interface consists of structs from section 6.2 of `pflichtenheft.md`:
   * `WatchSettings`
   * `AlarmConfig`
   * `FitnessData`
   * `BLEPayload`

### 5.1 Agent Rules by Role

When an agent works on UI and software:

1. Focus on simulator, LVGL, screens, navigation, mock data, state and settings.
2. No direct hardware access.
3. Simulate hardware events through abstractions or mocks.
4. Keep UI behavior testable without a real watch.

When an agent works on hardware and drivers:

1. Focus on sensors, RTC, BLE, power, GPIO, I2C, SPI and actuators.
2. Keep drivers cleanly separated from UI.
3. Coordinate interfaces and structs early.
4. Document changes to hardware interfaces.

When an agent works across areas:

1. Check whether a change affects both sides.
2. Treat interface contracts carefully.
3. Ask a targeted question or document an assumption when unclear.

## 6. Project Phases and Agent Focus

Phases are described in `README.md` section 4 and operationalized in `Projektfortschritt.md`.

### Phase 1 Hardware Prototyping and Validation

1. Component procurement.
2. Individual sensor tests.
3. LiPo integration and charging circuit checks.
4. Vibration motor soldering.
5. Basic power consumption measurement.

Agent rule: Until physical hardware is available, do not claim real measured values. Simulator values are not hardware proof.

### Phase 2 Software Foundation and UI Base

Current status according to progress: running.

Done:

1. Development environment setup.
2. Display control in PC simulator.
3. LVGL as build time dependency via `scripts/bootstrap.ps1`.
4. FreeRTOS intentionally absent in simulator.
5. Git workflow and conventions established.
6. Digital watch face with time, date and battery.

Open:

1. Analog watch face.
2. Menu structure and swipe or tap navigation.
3. Light mode and dark mode.
4. Merge PR 19 once green build is confirmed.
5. Create mock data structs.

Agent rule: Phase 2 is stabilization. Changes must keep simulator buildable and preserve UI hardware separation.

### Phase 3 Time Functions

1. Alarm.
2. Timer.
3. Stopwatch.
4. Vibration on expiry.

Agent rule: Build logic first in simulator with mock trigger. Integrate hardware vibration later.

### Phase 4 Connectivity and Basic Tracking

1. BLE stack and pairing.
2. Connection status.
3. Time sync and weather sync.
4. Step counter.

Agent rule: Route BLE data through `BLEPayload` abstraction. UI must not handle raw packets directly.

### Phase 5 Sensor Extension and Application

1. Compass.
2. Activity history.
3. Tic Tac Toe.

Agent rule: Game UI must not contain hidden hardware assumptions. Sensor values must remain mockable.

### Phase 6 System Integration and Closure

1. Case.
2. Long term test.
3. Bug fixing.
4. Documentation.
5. Presentation.

Agent rule: Real integration happens here. Earlier mocks must be replaceable by real drivers without major UI logic changes.

## 7. Handling `pflichtenheft.md`

`pflichtenheft.md` is the binding requirement source.

### 7.1 Agents Must

1. Read requirements before implementation.
2. Use terminology consistently.
3. Check whether new features are covered by the specification.
4. Ask a targeted question or document an assumption when unclear.

### 7.2 Changes to `pflichtenheft.md`

Changes are allowed only if:

1. The change was explicitly requested.
2. The reason is documented.
3. The change is traceable.
4. Affected sections are clearly marked.

Preferred format for change requests:

1. Requested change.
2. Reason.
3. Affected requirements.
4. Impact on implementation, testing and documentation.
5. Status: proposed, accepted or rejected.

### 7.3 Important Specification Points

1. Section 2.2 time and display.
2. Section 2.3 menu system.
3. Section 2.4 time functions.
4. Section 2.5 phone connection.
5. Section 2.6 fitness and sensors.
6. Section 2.7 game.
7. Section 3.1 watch face and menu control.
8. Section 3.2 time functions.
9. Section 3.3 phone connection and sync.
10. Section 3.4 fitness tracking and compass.
11. Section 3.5 game Tic Tac Toe.
12. Section 4 non functional requirements.
13. Section 5 quantity framework.
14. Section 6.1 hardware setup.
15. Section 6.2 software architecture and data model.

## 8. Handling `Projektfortschritt.md`

`Projektfortschritt.md` is the central current state document.

### 8.1 Required Updates

After every relevant work period or completed substep update:

1. current phase.
2. open next steps.
3. completed items.
4. blockers.
5. changelog.
6. infrastructure and tooling status if affected.

### 8.2 Recommended Entry Format

Each new entry contains:

1. Date in DD.MM.YYYY format.
2. Short task description.
3. Status: done, in progress, blocked or waiting for approval.
4. Description.
5. Implemented changes.
6. Affected files.
7. Tested or verified.
8. Result.
9. Next steps.
10. Open questions and blockers.

### 8.3 Changelog Rule

Each session receives one entry.

Format: date, person, what changed.

Example: 16.10.2026, Victor, phase 2 started, LVGL PC simulator configured, digital watch face added.

### 8.4 Never Allowed

1. Deleting completed tasks without comment.
2. Marking done without verification.
3. Claiming build passes without exit status or logs.
4. Hiding open points.
5. Marking hardware dependent items done without real hardware validation.

## 9. Handling `README.md`

`README.md` is the project proposal and overview.

### 9.1 Update When These Change

1. project goal.
2. functional scope.
3. setup.
4. usage.
5. architecture overview.
6. important configuration.
7. known limitations.
8. contributors.
9. license and legal notes.

### 9.2 Not Suitable For

1. daily progress logs.
2. long requirement catalogs.
3. experimental intermediate states.
4. internal discussions.

`Projektfortschritt.md` is responsible for those.

## 10. Technical Guardrails

### 10.1 Simulator First

The PC simulator is the primary development tool for UI and software logic.

Rules:

1. The simulator must remain buildable.
2. UI features should be developable without a real watch.
3. Hardware effects are initially represented as mock or stub.
4. FreeRTOS is intentionally absent in the simulator according to current progress.

### 10.2 UI and Hardware Separation

Central rule:

> UI code never accesses I2C or GPIO directly.
> It reads structs and mock functions.

Concrete meaning:

1. UI reads state from abstractions.
2. Drivers deliver data into defined structs.
3. Actuators are controlled through interfaces.
4. BLE data is parsed and provided to UI as structured data.
5. Sensor values are normalized or abstracted before UI use.

### 10.3 Data Structures

At least these structs matter.

1. `WatchSettings`
   * dark mode.
   * active watch face.
   * brightness.
2. `AlarmConfig`
   * time.
   * repetition.
   * active.
3. `FitnessData`
   * daily values for steps, distance and active minutes.
4. `BLEPayload`
   * weather.
   * time sync.
   * additional phone data if planned.

Rules:

1. Structs are the shared interface between UI and hardware.
2. Changes to structs require coordination.
3. Coordinate before first merge.
4. Name fields clearly.
5. Document units and time bases.
6. Mark optional fields clearly.

### 10.4 Display and Safe Zone

According to progress:

1. 240x240.
2. round.
3. observe safe zone rule.

Agent rules:

1. Do not place UI elements at the physical edge.
2. Keep touch targets large enough.
3. Account for round display clipping.
4. Keep light mode and dark mode contrast rich.
5. Do not place critical information outside the safe display area.

### 10.5 Performance

From section 4 of `pflichtenheft.md`:

1. Touch input must be processed below 100 ms without noticeable latency.

Agent rules:

1. No blocking operations in UI thread.
2. Move heavy work out or buffer it in simulation.
3. Keep animations sparse and smooth.
4. Watch rendering load.
5. Avoid unnecessary permanent loops in simulator UI code.

### 10.6 Power

Even if not directly measurable in simulator:

1. Prepare deep sleep strategy.
2. Think about display timeout.
3. Abstract sensor intervals.
4. Avoid unnecessary polling constructs in UI.
5. Document power relevant decisions once simulated or implemented.

## 11. UI and UX Rules

### 11.1 Watch Faces

1. Digital watch face shows at least time, date and battery.
2. Analog watch face needs moving hands.
3. Both faces must be switchable through `WatchSettings`.
4. Dark mode and light mode must apply cleanly to active state.

### 11.2 Menu Navigation

1. Menu is reachable by swipe or tap.
2. Navigation must be testable in simulator.
3. Gestures must be functional, not only visual.
4. Each menu item should be clearly named and recognizable.

### 11.3 States

UI states must be modeled explicitly, for example:

1. active watch face.
2. dark mode on or off.
3. connection status.
4. alarm active or inactive.
5. timer running or expired.
6. stopwatch running, paused or stopped.
7. sensor values available, mocked or unavailable.

### 11.4 Make Mocks Visible

When values are simulated, code must make that clear.

1. Use names like `mock_time_provider`, `mock_fitness_data` or `stub_ble_payload`.
2. Add comments announcing replacement by real drivers.
3. Do not hide real hardware assumptions inside UI.

## 12. Simulator, Build and Tooling Rules

### 12.1 Buildability

The simulator build has high priority.

Rules:

1. Do not merge changes that break simulator build unless explicitly marked work in progress.
2. Document build errors immediately.
3. If a build cannot be verified, communicate clearly: not verified because reason. Recommended check: concrete step.

### 12.2 LVGL

1. LVGL is integrated as build time dependency through `scripts/bootstrap.ps1`.
2. Current pin according to progress is `9b8b8f8c`.
3. Change LVGL pins only with clear reason.
4. Do not commit LVGL sources unnecessarily if bootstrapping is the established path.

### 12.3 FreeRTOS

1. FreeRTOS is intentionally absent in simulator.
2. UI code must not create hard FreeRTOS dependency in simulator path.
3. Architecture should remain task ready for target hardware without blocking simulator.

### 12.4 Scripts and Paths

1. Respect existing bootstrap and build scripts.
2. Document new scripts.
3. Do not change paths without reason.
4. Name platform dependencies clearly.

## 13. Hardware Separation and Mock First Principle

### 13.1 Principle

All hardware near functions are initially represented as mock, stub or interface.

Examples:

1. RTC replaced by PC clock or simulated time provider.
2. Battery replaced by simulated charge level.
3. Vibration replaced by mock trigger with log.
4. BLE replaced by simulated payloads.
5. Sensors replaced by synthetic or testable data sources.

### 13.2 Goal

The hardware team should later replace mocks with real drivers without major UI rebuild.

### 13.3 Forbidden Patterns

These patterns are not allowed in UI layers.

1. direct I2C read access.
2. direct GPIO set or clear actions.
3. direct BLE raw packet processing in UI.
4. sensor dependent calculations without abstraction.
5. hardware timing assumptions without mock.

### 13.4 Allowed Patterns

Allowed:

1. interfaces and abstractions.
2. structs as data transfer.
3. mock providers.
4. stub functions.
5. clear separation between `ui`, `core`, `hal`, `drivers` and `sim` where present.

## 14. Code and Change Rules

### 14.1 Style

1. Follow existing repository style.
2. No mass style changes without assignment.
3. Use speaking names.
4. Add comments only when they provide real value.
5. Use English for agent instructions in this file. Other project documents may remain in their established language unless explicitly changed.

### 14.2 Changes

1. Keep changes topically together.
2. Prefer small reviewable steps.
3. Do not move files without reason.
4. Document build and tooling changes explicitly.
5. For new dependencies state reason, version, license and impact.

### 14.3 TODO Items

Only concrete and traceable TODO items.

Preferred format:

1. TODO Victor: add analog watch face with hand animation. Reference: pflichtenheft section 2.2 and 3.1.
2. TODO hardware team: implement QMC5883L calibration. Reference: pflichtenheft section 3.4.

Do not use vague TODO items such as improve, broken or later.

### 14.4 Magic Numbers

1. Avoid them.
2. Name constants.
3. Document units.
4. Capture display sizes, timeout values and thresholds clearly.

### 14.5 Error Handling

1. Do not swallow errors silently.
2. Make simulator relevant errors visible.
3. With mocks, state clearly what is simulated and what is not.
4. With missing hardware, do not pretend validation happened.

## 15. Git Workflow

According to progress, conventions exist.

1. branches.
2. `.gitignore`.
3. `.gitattributes`.
4. pull request review.
5. PR 19 remains open toward develop.

### 15.1 Recommended Branch Names

Use underscores instead of dash characters.

1. `feature_analog_watchface`
2. `feature_menu_navigation`
3. `docs_update_agents_md`
4. `fix_simulator_build`

### 15.2 Commit Messages

Clear, short and unique.

Examples:

1. feat: add digital watch face in simulator.
2. docs: update project progress and agents file.
3. fix: correct LVGL bootstrap build path.
4. refactor: separate UI sensor access through mock interface.

### 15.3 Pull Request Rules

1. Description states what changed.
2. Description states why it changed.
3. Description states how it was tested.
4. Description lists open points.
5. Description lists affected documents.
6. No merge if build is not green or review is pending.
7. For UI changes, screenshots or motion captures help if available.
8. Mark hardware dependencies clearly.

## 16. Testing and Verification Duty

Agents may report changes complete only after adequate verification.

### 16.1 By Change Type

Markdown and docs:

1. check structure.
2. check links.
3. check headings.
4. check consistency with other docs.
5. check formatting.

Code and simulator:

1. run build.
2. test startup.
3. test UI interaction.
4. inspect logs.
5. run unit or integration tests if present.
6. check rendering against safe zone.

Hardware near changes:

1. Report verified only if real hardware exists and was tested.
2. Otherwise label simulator only or not hardware validated.

### 16.2 Definition of Done

A task is done only if:

1. change is implemented.
2. simulator build is not broken unnecessarily.
3. relevant docs are updated.
4. `Projektfortschritt.md` is updated.
5. open points are clear.
6. no secrets were added.
7. hardware near assumptions are not presented as validated.

### 16.3 If Verification Is Impossible

Communicate:

1. Not verified because reason.
2. Recommended check: concrete step.

Example:

1. Not verified because no physical ESP32 S3 board is available.
2. Recommended check: build in PC simulator and test UI behavior against mock data.

## 17. Communication Rules for Agents

### 17.1 In Responses

1. Summarize briefly what changed.
2. Name affected files.
3. Name open points.
4. Make assumptions explicit.
5. Ask when uncertain.
6. Avoid unnecessary repetition.

### 17.2 Example Closing Message

I updated `Projektfortschritt.md` with the current phase 2 status and made next steps concrete. `pflichtenheft.md` was not changed because no requirement change was requested. The simulator build was verified. Hardware dependent points remain marked as hardware items.

### 17.3 When Asking Questions

Ask targeted questions.

Good:

1. Should the analog watch face first show hand animation only, or also second precision with PC clock mock?

Bad:

1. What should I do?

## 18. Standard Workflow for Agents

Before working on a task:

1. Read task or request.
2. Check `pflichtenheft.md` for relevant requirements.
3. Check `Projektfortschritt.md` for current state and open points.
4. Check `README.md` for project context.
5. Identify affected files.
6. Plan minimal and traceable change.
7. Perform change.
8. Verify result.
9. Update `Projektfortschritt.md`.
10. Update `README.md` if user relevant.
11. Summarize changes and open points.

### 18.1 Session Start Checklist

1. Read current phase.
2. Read next steps.
3. Check open PRs and blockers.
4. Determine whether hardware work or simulator work is due.
5. Clarify whether a requirement change would be needed.

### 18.2 Session End Checklist

1. Record progress.
2. Add changelog entry.
3. Update open points.
4. Record build and test status.
5. Document assumptions.
6. Make next steps concrete.

## 19. Handling Ambiguity

If a request is ambiguous:

1. Do not choose one interpretation silently.
2. State the most likely interpretation.
3. Highlight uncertainty.
4. Ask a targeted question if needed.
5. If no question is possible, document assumption in `Projektfortschritt.md`.

Example:

1. Assumption: because no explicit requirement change was requested, `pflichtenheft.md` was not modified. The change was documented as implementation step in `Projektfortschritt.md`.

## 20. Versioning and Traceability

Changes should remain traceable later.

Recommended:

1. clear commit messages.
2. reference tasks, requirements or files.
3. no mixed changes from different topics.
4. document decisions when not obvious.

Examples:

1. docs: update project progress and agents file.
2. feat: document implementation step for requirement XY.

## 21. Security and Confidentiality

Agents must never write, output or commit:

1. API keys.
2. passwords.
3. personal access tokens.
4. private keys.
5. confidential customer data.
6. personal data without necessity.

If such data was inserted accidentally:

1. report immediately.
2. remove it.
3. point out history cleanup if required.

Additional:

1. Do not call external services without necessity.
2. Do not run unknown scripts blindly.
3. Do not commit build artifacts.
4. Do not document local paths with personal data unchanged.

## 22. Special Project Rules for AI Agents

### 22.1 No Hardware Hallucinations

Agents must not claim:

1. a sensor was tested.
2. battery life was measured.
3. BLE works.
4. vibration was validated.

unless real hardware testing happened.

Correct handling:

1. mark as mock.
2. mark as simulator validated.
3. leave as hardware item.

### 22.2 No Silent Architecture Breaks

Agents must not:

1. couple UI directly to hardware.
2. process BLE raw data in UI screens.
3. insert I2C or GPIO calls into LVGL callbacks.
4. introduce forced FreeRTOS dependency in simulator.

### 22.3 Documentation Is Part of Work

A change is complete only if:

1. code or text changed.
2. docs are consistent.
3. progress was updated.

### 22.4 Split Large Tasks

If a task is too large:

1. define substeps.
2. implement first meaningful part.
3. document remainder as next steps.

### 22.5 Respect Existing Decisions

Existing decisions include:

1. LVGL via bootstrap.
2. FreeRTOS absent in simulator.
3. UI hardware separation through structs.

Agents must not overturn these without explicit reason.

## 23. Recommended File Mapping

Where present in repository:

1. UI screens and LVGL widgets contain simulator and presentation logic only, no hardware access.
2. Core domain logic contains alarm, timer, stopwatch, fitness evaluation and game logic.
3. HAL, drivers and hardware adapters contain I2C, GPIO, SPI, BLE, RTC and sensor access.
4. Mocks, stubs and simulation providers contain replaced hardware sources for simulator.
5. Docs contain `README.md`, `pflichtenheft.md`, `Projektfortschritt.md` and `AGENTS.md`.

If this structure does not fully exist yet, establish it gradually without unnecessary large refactoring.

## 24. Concrete Rules for Main Features

### 24.1 Digital Watch Face

Must show:

1. time.
2. date.
3. battery state.

In simulator:

1. time from PC clock or mocked time provider.
2. battery as mock value.
3. dark mode and light mode from `WatchSettings`.

### 24.2 Analog Watch Face

Must show:

1. moving hands.
2. consistent time source like digital face.
3. switchability through settings.

Agent rule: implement animation and base logic in simulator first, refine later.

### 24.3 Menu Structure

Must enable:

1. access to functions.
2. swipe and tap navigation.
3. clear return to watch face.

### 24.4 Alarm

Needs:

1. multiple alarm times.
2. snooze.
3. activation and deactivation.
4. trigger logic.

Simulator:

1. vibration as mock event.
2. time base mockable.

### 24.5 Timer

Needs:

1. adjustable duration.
2. start, stop and reset.
3. expiry event.

### 24.6 Stopwatch

Needs:

1. start, stop and reset.
2. lap times.

### 24.7 BLE and Phone Sync

Needs:

1. connection status.
2. time sync.
3. weather and temperature.

Rule:

1. UI receives only structured data from `BLEPayload`.
2. No raw packet parsing in UI layer.

### 24.8 Step Counter and Fitness

Needs:

1. steps.
2. distance.
3. active minutes.
4. multi day history.

Rule:

1. prepare UI with mock data.
2. add hardware near algorithm later.

### 24.9 Compass

Needs:

1. cardinal directions.
2. magnetometer data.

Rule:

1. calibration is hardware item.
2. UI can work with simulated directions.

### 24.10 Tic Tac Toe

Needs:

1. game field.
2. touch input.
3. simple AI opponent.

Rule:

1. separate pure game logic from UI where sensible.
2. no hidden hardware dependencies.

## 25. Review Checklist for Agents

Before handing over a change, check:

1. Is the change within task scope?
2. Was `pflichtenheft.md` not changed without cause?
3. Was `Projektfortschritt.md` updated?
4. Are open points clear?
5. Is simulator build checked or status honestly documented?
6. Was UI hardware separation preserved?
7. Are mocks clearly recognizable?
8. Are there no secrets?
9. Are there no unnecessary refactorings?
10. Were no progress records deleted?
11. Is language consistent with this file?
12. Are requirement references present where useful?
13. Are there no emojis?
14. Are there no dash characters?

## 26. Template for Agent Closing Report

Include:

1. Summary.
2. Performed.
3. Affected files.
4. Verified.
5. Not verified because reason.
6. Open points.
7. Next steps.

Example:

1. Performed: updated project progress and agents file.
2. Affected files: `AGENTS.md` and `Projektfortschritt.md`.
3. Verified: Markdown structure and consistency with reference documents.
4. Not verified because no simulator build was executed in this session.
5. Open points: PR 19 remains dependent on green build.
6. Next steps: prioritize analog watch face and menu navigation.

## 27. Template for New Progress Entries

Each entry contains:

1. Date in DD.MM.YYYY format.
2. Title.
3. Status: done, in progress, blocked or waiting for approval.
4. Description.
5. Implemented changes.
6. Affected files.
7. Tested or verified.
8. Result.
9. Next steps.
10. Open questions and blockers.

## 28. Template for Requirement Change Request

A change request contains:

1. affected requirement.
2. current wording.
3. proposed change.
4. reason.
5. impact on implementation.
6. impact on testing.
7. impact on documentation.
8. status: proposed.

## 29. Template for Mock and Interface Decision

A decision contains:

1. affected interface.
2. context.
3. decision.
4. reason.
5. alternatives.
6. consequences for UI.
7. consequences for hardware.
8. documented in.

## 30. Short Version

1. `pflichtenheft.md` states what should be built.
2. `Projektfortschritt.md` states where the project stands.
3. `README.md` states how the project is framed.
4. Code states actual implementation.
5. UI never accesses hardware directly.
6. Simulator first.
7. Mark mocks clearly.
8. Always update progress.
9. Do not invent requirements.
10. Do not close hardware items without real hardware.
11. Ask or document assumptions when unclear.
12. Use English for this file.
13. No emojis.
14. No dash characters.
15. This file is for agents, not for general human readers.

## 31. Maintenance of This File

This `AGENTS.md` is part of project documentation.

Update it when:

1. workflow changes.
2. new binding documentation rules apply.
3. roles of core files change.
4. recurring mistakes need prevention.
5. new technical or organizational constraints exist.

Record changes in `Projektfortschritt.md` if they materially affect daily project work.
