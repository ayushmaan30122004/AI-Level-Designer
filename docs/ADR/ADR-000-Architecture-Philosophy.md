# ADR-000 — Architecture Philosophy

**Status:** Accepted / Frozen for V1

## Decision

AI Level Designer V1 follows these architectural principles:

1. **Unreal-first** — the project is an Unreal Engine Editor Plugin, not an engine-independent level-generation framework.
2. **Scene Graph as design-time source of truth** — generated level intent is represented by the Scene Graph before Unreal realization.
3. **Composition over deep inheritance** — nodes use components to represent capabilities.
4. **AI proposes, deterministic systems execute** — LLM output is structured data that must be validated before construction.
5. **Clear boundaries** — Unreal-specific realization is isolated from core graph logic.
6. **Simple V1** — complexity must be justified by a concrete V1 requirement.
7. **ADR-first decisions** — accepted architectural decisions are frozen unless implementation exposes a genuine flaw.
8. **Scope protection** — ideas that do not belong to V1 are recorded for future work rather than changing the frozen architecture.

## Consequence

The project is optimized for a focused, production-quality portfolio tool rather than a research thesis or a generalized framework.

**Architecture Freeze:** V1.
