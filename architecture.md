# Sophon architecture

## Application shape

Sophon is one application with three interfaces:

- **TUI** — direct, keyboard-driven terminal interaction.
- **AIUI** — natural-language interaction and AI-assisted workflows.
- **Web UI** — browser-based interaction.

All interfaces call the same C++ application core. Domain rules, persistence,
validation, and operations belong in the core rather than being reimplemented
inside an interface.

## Process model

Sophon is initiated on demand. An invocation loads the required state, interprets
or receives the requested action, determines any additional work that needs
attention, executes the required operations, persists results, and exits when the
invocation or interactive session ends.

There is no persistent Sophon daemon. A web session may run a foreground local
HTTP process for as long as the browser interface is in use; it must not install
or leave behind a background service. Periodic work, if enabled later, can be
started by an external operating-system scheduler as a one-shot Sophon invocation.

## Initial implementation constraints

- Primary implementation language: C++.
- Initial language baseline: C++20.
- Build system: CMake.
- One shared application core; three interface adapters.
- Persistent data must have one authoritative storage layer.
- AI-generated recommendations must not silently mutate user plans or records.
- Optional topic monitoring is not part of the initial mandatory scope.

## Implementation sequence

1. Establish the core contracts and data model.
2. Implement persistence and deterministic operations.
3. Implement and test the task/deadline capability.
4. Add study plans, assessment records, reports, and recommendations.
5. Add research discovery and dotfile management.
6. Connect the AIUI, TUI, and Web UI to the same core.
7. Add optional scheduled topic monitoring.
