# AGENTS.md for Smartwatch

This file is only for agents and automated tools.
Human documentation belongs in [README.md](README.md), [Pflichtenheft](resources/Pflichtenheft/) and, when maintained, [Projektfortschritt.md](Projektfortschritt.md).
For interface design method, use [UI/UX guideline](https://bschroedhtl.github.io/uiux/).
For concrete screen designs, follow the mockups in [Mockups](resources/Mockups/).

## 0. Format Rules

1. No emojis.
2. No dash characters.
3. Use periods, colons, parentheses, numbered lists and markdown links.
4. This file follows its own rules.
5. Agent output follows these rules unless the user explicitly asks otherwise.

## 1. Purpose

This file tells agents how to work in this repository.
It defines authority, scope, documentation duties, technical guardrails and handoff behavior.
It is not a substitute for [Pflichtenheft](resources/Pflichtenheft/).

## 2. Source Order

Agents read sources in this order.

1. [Pflichtenheft](resources/Pflichtenheft/) for required behavior.
2. [README.md](README.md) for project frame, phases and context.
3. [Projektfortschritt.md](Projektfortschritt.md) only when it exists and is actively maintained.
4. [Mockups](resources/Mockups/) for UI layout, spacing, hierarchy and visual direction.
5. [UI/UX guideline](https://bschroedhtl.github.io/uiux/) for interface design method.
6. Code, scripts, configuration and build files for actual implementation.
7. Issues, pull requests and commit messages for narrow context.

If the progress file is absent, stale or clearly unmaintained, treat it as historical context.
Then prefer the specification, the README, the mockups, code and tracked work items.
Do not invent current status from an unmaintained progress file.

## 3. Project Model

The project builds a custom smartwatch on an ESP32 S3 with a round touch display.
The software target is C and C++.
The UI target is LVGL on a 240x240 round display.
Early work happens in a PC simulator.
Later work integrates real hardware through drivers.
The product includes watch faces, menus, alarm, timer, stopwatch, BLE sync, fitness tracking, compass and Tic Tac Toe.

## 4. Central Architecture Rule

UI code must never access hardware directly.
UI code must not call I2C, GPIO, SPI, BLE radio internals or sensor registers.
UI code reads structs, interfaces, mocks and stubs.
Hardware code delivers data into shared structs.
Hardware code consumes actuator commands through interfaces.
The simulator must remain able to run UI logic without a physical watch.
This rule is grounded in section 6.2 of [Pflichtenheft](resources/Pflichtenheft/).

## 5. Shared Data Contracts

These structs are the main contract between UI and hardware.

1. `WatchSettings`
2. `AlarmConfig`
3. `FitnessData`
4. `BLEPayload`

Agents must not change field meaning silently.
Agents must document units.
Agents must document time bases.
Agents must mark optional fields.
Agents must coordinate struct changes before merge when hardware and UI both depend on them.
See section 6.2 of [Pflichtenheft](resources/Pflichtenheft/).

## 6. Simulator First

The PC simulator is the primary agent workspace for UI and logic.
Keep the simulator buildable.
Keep UI features testable without hardware.
Replace hardware effects with mocks first.
Do not remove simulator support for convenience.
FreeRTOS is intentionally absent in the simulator according to current project notes.
Do not introduce a hard FreeRTOS dependency into simulator UI paths.

## 7. Mock Rules

Mocks must be obvious.
Use names such as `mock_time_provider`, `mock_fitness_data` or `stub_ble_payload`.
Comments must say what real driver will replace the mock later.
Mock values must not be presented as hardware measurements.
Mock behavior must be deterministic enough for review.
Mocks belong in simulator or test paths, not in final hardware paths without abstraction.

## 8. UI and UX Work

Use the course method from [UI/UX guideline](https://bschroedhtl.github.io/uiux/).
Follow the mockups in [Mockups](resources/Mockups/) for screen composition, visual hierarchy, spacing and component style.
Treat small screens as a distinct interaction context.
Respect the round display safe zone.
Keep touch targets large enough for a wrist device.
Avoid dense layouts that only work on a desktop monitor.
Keep light mode and dark mode readable.
Keep motion subtle and purposeful.
Prefer clear icons and short labels.
Validate navigation by gesture and by direct tap where specified.
See sections 2.2, 2.3 and 3.1 of [Pflichtenheft](resources/Pflichtenheft/).

## 9. Watch Face Rules

Digital watch face must show time, date and battery.
Analog watch face must show moving hands.
Both faces must be switchable through `WatchSettings`.
Both faces must respect light mode and dark mode.
Time source in simulator may be PC clock or a mock provider.
Battery in simulator may be a mock value.
Do not hide mock state inside UI rendering code.
See sections 2.2 and 3.1 of [Pflichtenheft](resources/Pflichtenheft/).

## 10. Menu Rules

The menu must be reachable by swipe or tap as specified.
Navigation must work in the simulator.
Every menu entry must have a clear name.
Return to the watch face must be predictable.
Deep links into features must not bypass state initialization.
Gesture handling must not block rendering.
See sections 2.3 and 3.1 of [Pflichtenheft](resources/Pflichtenheft/).
See [UI/UX guideline](https://bschroedhtl.github.io/uiux/) for navigation design.
See [Mockups](resources/Mockups/) for menu appearance.

## 11. Time Function Rules

Alarm supports multiple times and snooze.
Timer supports adjustable duration.
Stopwatch supports laps.
Expiry triggers vibration through an interface.
In simulator, vibration is a mock event.
Do not call a motor pin from UI code.
Keep time logic separate from rendering logic.
See sections 2.4 and 3.2 of [Pflichtenheft](resources/Pflichtenheft/).

## 12. BLE and Sync Rules

BLE data enters the system through `BLEPayload`.
UI must not parse raw BLE packets.
Connection status is a UI state, not a radio detail.
Time sync and weather sync arrive as structured data.
Missing sync data must have a defined fallback display.
Hardware BLE stack belongs outside UI layers.
See sections 2.5 and 3.3 of [Pflichtenheft](resources/Pflichtenheft/).

## 13. Fitness and Sensor Rules

Step counting comes from sensor abstraction, not direct IMU reads in UI.
Fitness values include steps, distance and active minutes.
History spans multiple days and uses `FitnessData`.
Compass uses magnetometer abstraction.
Calibration is a hardware concern.
UI may display simulated direction values in the simulator.
Do not label simulated sensor data as validated hardware data.
See sections 2.6 and 3.4 of [Pflichtenheft](resources/Pflichtenheft/).

## 14. Game Rules

Tic Tac Toe must separate game state from rendering.
Touch input maps to board cells through UI events.
Simple AI opponent logic must be testable without LVGL.
Game logic must not depend on hardware services.
Keep the game small and stable.
See sections 2.7 and 3.5 of [Pflichtenheft](resources/Pflichtenheft/).

## 15. Performance Rules

Touch response must stay below 100 ms as specified.
Avoid blocking calls in UI threads.
Avoid heavy allocation inside render loops.
Keep animations cheap on a small display.
Profile simulator behavior before claiming performance readiness.
Do not optimize speculatively without measurement or clear bottleneck.
See section 4 of [Pflichtenheft](resources/Pflichtenheft/).

## 16. Power Rules

Power behavior cannot be fully validated in the simulator.
Prepare display timeout logic.
Prepare sleep state abstractions.
Avoid constant polling in UI code.
Keep sensor interval policy outside UI rendering.
Mark power claims as hardware pending until real board tests exist.
See sections 4 and 5.3 of [Pflichtenheft](resources/Pflichtenheft/).

## 17. Hardware Boundary

Hardware work includes sensors, RTC, BLE radio, battery monitoring and vibration motor.
Hardware drivers must expose stable interfaces.
UI must consume interfaces.
Hardware changes must not force UI rewrites when structs remain compatible.
New hardware dependencies must be documented.
Hardware validation requires a physical board.
Simulator validation is not hardware validation.
See section 6.1 of [Pflichtenheft](resources/Pflichtenheft/).
See [Projektfortschritt.md](Projektfortschritt.md) for hardware ownership when maintained.

## 18. Documentation Duties

Agents update docs when behavior, setup, architecture or scope changes.
[README.md](README.md) gets stable project information.
[Pflichtenheft](resources/Pflichtenheft/) changes only with explicit approval.
[Projektfortschritt.md](Projektfortschritt.md) gets current state only when it is maintained.
If no maintained progress file exists, do not create one as a side effect unless asked.
Code comments explain non obvious decisions only.
Do not paste long agent reasoning into repository files.
Do not delete completed history from maintained progress files.
See [UI/UX guideline](https://bschroedhtl.github.io/uiux/) for UX documentation discipline.
See [Mockups](resources/Mockups/) for design artifacts that should remain referenced.

## 19. Change Discipline

Keep changes small.
Keep changes topical.
Avoid drive by refactors.
Avoid mass formatting changes.
Avoid renaming public symbols without need.
Avoid adding dependencies without reason, license check and impact note.
Avoid committing build artifacts.
Avoid committing local IDE state.
Avoid secrets in code, docs or logs.

## 20. Git Rules

Use clear branch names without dash characters.
Prefer underscores in new branch names.
Examples: `feature_analog_watchface`, `fix_simulator_build`, `docs_agents_rule`.
Commit messages must state intent.
Pull request descriptions must state what changed, why and how it was verified.
Do not merge with a red build unless the user explicitly accepts the risk.
Mark hardware pending items clearly.
See [Projektfortschritt.md](Projektfortschritt.md) for open PR state when maintained.

## 21. Verification

Agents verify proportionate to change type.
Docs changes: check links, headings, formatting and consistency.
UI changes: build simulator, run it, inspect rendering and gesture behavior.
Logic changes: run available tests or describe manual verification.
Hardware changes: require physical board tests before claiming validation.
If verification is impossible, state the reason and the recommended next check.
Do not claim completion without evidence.
See section 4 of [Pflichtenheft](resources/Pflichtenheft/) for acceptance relevant targets.

## 22. Definition of Done

A task is done only when:

1. The requested change exists.
2. The simulator still builds when UI or core logic changed.
3. Relevant docs are updated.
4. Open risks are stated.
5. Mocks remain clearly marked.
6. No secrets were added.
7. No hardware claim exceeds actual validation.
8. The handoff message is concise.

## 23. Agent Communication

Reports must be short.
State what changed.
State affected files.
State verification status.
State open points.
State assumptions.
Ask one targeted question when a decision blocks progress.
Do not ask broad questions when a safe default exists.
Do not dump full reasoning into the final response.

## 24. Ambiguity

When a request is unclear, choose the smallest safe interpretation.
State the assumption.
If the assumption affects requirements, pause and ask.
If the assumption affects only implementation detail, proceed and document it.
Do not expand scope silently.
Do not modify [Pflichtenheft](resources/Pflichtenheft/) to resolve ambiguity.
See [UI/UX guideline](https://bschroedhtl.github.io/uiux/) for research driven clarification.

## 25. Phase Awareness

Agents should know the current phase from maintained sources.
Phase 1 is hardware validation.
Phase 2 is software foundation and UI base.
Phase 3 is time functions.
Phase 4 is connectivity and basic tracking.
Phase 5 is sensor extension and application.
Phase 6 is integration and closure.
See section 4 of [README.md](README.md).
See [Projektfortschritt.md](Projektfortschritt.md) only when maintained.

## 26. Current Focus

When the project is in phase 2, prioritize simulator stability, watch faces, menu navigation and mode switching.
Do not start hardware dependent features as if they were validated.
Do not block UI work on missing physical boards.
Use mocks for battery, vibration, BLE payloads and sensor values.
Keep the path to real drivers open.
See sections 3.1 and 6.2 of [Pflichtenheft](resources/Pflichtenheft/).

## 27. Useful Links

1. [README.md](README.md)
2. [Pflichtenheft](resources/Pflichtenheft/)
3. [Projektfortschritt.md](Projektfortschritt.md)
4. [Mockups](resources/Mockups/)
5. [UI/UX guideline](https://bschroedhtl.github.io/uiux/)
6. [LVGL documentation](https://docs.lvgl.io/)
7. [Espressif](https://www.espressif.com/)
8. [Bluetooth](https://www.bluetooth.com/)

External links are context, not authority over [Pflichtenheft](resources/Pflichtenheft/).

## 28. Maintenance

Update this file when agent workflow rules change.
Keep it short enough for agents to load reliably.
Prefer links over duplicated specifications.
Prefer rules over essays.
Prefer current constraints over historical discussion.
Record material changes in a maintained progress file when one exists.

## 29. Short Rule Set

1. Read [Pflichtenheft](resources/Pflichtenheft/) first.
2. Use [Projektfortschritt.md](Projektfortschritt.md) only when maintained.
3. Follow [Mockups](resources/Mockups/) for UI appearance.
4. Keep UI away from hardware.
5. Keep simulator buildable.
6. Mark mocks clearly.
7. Verify before reporting done.
8. No emojis.
9. No dash characters.
10. Link instead of duplicating.
11. Stay inside task scope.
