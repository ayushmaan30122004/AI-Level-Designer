# ADR-000: Architecture Philosophy

**Status:** Accepted (Frozen) 🟢

**Date:** 2026-08-07

**Authors:**
- Ayushmaan Gupta
- ChatGPT (Technical Mentor)

---

# Context

The AI Level Designer project aims to build a professional, open-source Unreal Engine Editor Plugin capable of converting natural language descriptions into editable level prototypes using Large Language Models (LLMs), procedural generation, and a Scene Graph.

The project is expected to evolve over several months and eventually involve multiple subsystems, contributors, and architectural decisions.

Without a clearly defined architectural philosophy, individual implementation decisions can gradually introduce inconsistent abstractions, tightly coupled systems, duplicated responsibilities, and technical debt.

This Architecture Decision Record establishes the guiding principles that govern every future architectural and implementation decision within the project.

All subsequent ADRs, architecture documents, and source code must remain consistent with these principles.

---

# Problem Statement

How should architectural decisions be evaluated to ensure long-term consistency, maintainability, extensibility, and alignment with the project's vision?

---

# Decision

The AI Level Designer project shall follow the architectural principles defined below.

These principles represent the long-term design philosophy of the project and serve as the foundation for every future architectural decision.

---

# Principle 1 — Data-Driven Architecture

The system shall operate primarily on structured data rather than hardcoded procedural logic.

Every major subsystem should consume and produce well-defined data structures instead of directly invoking engine functionality.

Example workflow:

```
User Prompt
        │
        ▼
Scene Graph
        │
        ▼
Placement Engine
        │
        ▼
Runtime
```

This approach improves maintainability, debugging, validation, serialization, and extensibility.

---

# Principle 2 — Scene Graph First

Every generated level must first exist as a Scene Graph.

The Scene Graph is the canonical design-time representation of the generated Unreal Engine level.

All major systems operate on the Scene Graph rather than directly manipulating Unreal Actors.

The Unreal level is a realization of the Scene Graph, not its source of truth.

---

# Principle 3 — Composition Over Inheritance

Nodes shall acquire functionality through components instead of deep inheritance hierarchies.

Components encapsulate individual capabilities and may be attached or detached without modifying node types.

This approach:

- improves extensibility
- reduces class explosion
- encourages modular design
- simplifies future feature additions

---

# Principle 4 — Deterministic Processing After AI

Artificial Intelligence is responsible only for generating the initial Scene Graph.

Every processing stage after Scene Graph generation must be deterministic.

Given the same Scene Graph and project configuration, the system must always produce identical results.

Deterministic processing enables:

- reproducibility
- debugging
- testing
- validation
- predictable editor behavior

---

# Principle 5 — Separation of Responsibilities

Every subsystem shall own one clearly defined responsibility.

Subsystems communicate through explicit interfaces and shared data structures rather than hidden dependencies.

Example subsystem ownership:

| Subsystem | Responsibility |
|------------|----------------|
| Editor | User interaction |
| AI | Prompt → Scene Graph |
| Scene Graph | World representation |
| Placement Engine | Spatial reasoning |
| Asset Resolver | Asset discovery and loading |
| Runtime | Unreal Actor creation |

No subsystem should assume another subsystem's responsibilities.

---

# Principle 6 — Unreal-First Architecture with Runtime Separation

The project is intentionally designed as an Unreal Engine Editor Plugin.

The architecture should embrace Unreal Engine's ecosystem whenever it provides meaningful advantages, including:

- Asset Registry
- Asset Manager
- Gameplay Tags
- World Partition
- PCG Framework
- Blueprints
- Editor APIs
- Data Assets
- Content Browser integration

The Scene Graph may reference Unreal concepts such as:

- Asset paths
- Gameplay Tags
- Blueprint classes
- Editor metadata

However, the Scene Graph shall never contain transient runtime objects, including:

- AActor instances
- UObject pointers
- UWorld references
- Component pointers
- Physics simulation state
- GPU resources
- Runtime navigation data

Persistent design-time information belongs in the Scene Graph.

Transient runtime state belongs to Unreal Engine.

---

# Principle 7 — Validation Before Execution

Every generated Scene Graph must successfully pass validation before entering subsequent pipeline stages.

Validation is mandatory.

Invalid graphs shall never proceed to:

- procedural expansion
- placement
- asset resolution
- actor spawning
- runtime execution

Validation failures should produce clear and actionable diagnostics.

---

# Principle 8 — Extensibility by Design

The architecture shall be designed for extension rather than modification.

New capabilities should be introduced through well-defined interfaces and modular components whenever possible.

Examples include:

- AI providers
- procedural generators
- placement algorithms
- asset libraries
- editor tools

Adding new functionality should minimize modifications to existing systems.

---

# Principle 9 — Explainability and Traceability

Every generated object should be traceable throughout the generation pipeline.

Example:

```
Unreal Actor
        │
        ▼
Scene Graph Node
        │
        ▼
LLM Output
        │
        ▼
User Prompt
```

Traceability improves:

- debugging
- validation
- reproducibility
- user confidence
- editor tooling

---

# Principle 10 — Architecture Before Implementation

Major implementation work shall follow architectural design.

Before implementation begins, each major feature should define:

- requirements
- responsibilities
- interfaces
- data flow
- expected inputs and outputs
- trade-offs

Implementation should realize the architecture rather than define it.

---

# Principle 11 — Product-Driven Architecture

Architectural decisions shall optimize for the project's defined product vision rather than hypothetical future products.

The objective of this project is to build the best possible AI-powered Unreal Engine Level Designer.

Generalization should occur only when justified by real project requirements.

The project intentionally prioritizes:

- deep Unreal Engine integration
- editor workflow
- production usability
- maintainability

over speculative support for unrelated engines or platforms.

---

# Alternatives Considered

## Feature-Driven Development

Implement features without defining architectural principles.

**Rejected**

Reason:

This approach commonly leads to inconsistent architecture, duplicated logic, and increasing technical debt.

---

## Unreal-Centric Runtime Model

Treat Unreal Actors and engine objects as the primary representation of generated levels.

**Rejected**

Reason:

Runtime objects are unsuitable as persistent design data and complicate validation, serialization, testing, and deterministic generation.

---

## Fully Engine-Agnostic Architecture

Design the core architecture for multiple game engines from the outset.

**Rejected**

Reason:

The project's vision is explicitly focused on Unreal Engine.

Introducing generalized abstractions before they are required would increase complexity without providing immediate value.

---

# Consequences

## Positive

- Establishes a consistent architectural philosophy.
- Aligns all future design decisions.
- Encourages modular and maintainable systems.
- Simplifies onboarding for contributors.
- Supports deterministic processing and validation.
- Enables professional documentation and long-term scalability.
- Maintains strong alignment with Unreal Engine's ecosystem.

---

## Trade-offs

- Requires greater architectural discipline.
- Increases upfront design effort before implementation.
- Contributors must understand the project's architectural philosophy before introducing significant changes.

---

# Related ADRs

- ADR-001 — Scene Graph as the Canonical Design-Time Representation
- ADR-002 — Component-Based Node Architecture
- ADR-003 — Scene Graph Data Model & Serialization
- ADR-004 — AI Generation Pipeline
- ADR-005 — System Boundaries & Module Responsibilities

---

# Compliance

All future Architecture Decision Records, architecture documents, implementation designs, and source code shall be evaluated against the principles defined in this document.

Any architectural proposal that conflicts with this ADR requires a formal review and explicit supersession through a new ADR.

Until such a decision is accepted, this document remains the governing architectural philosophy of the AI Level Designer project.

---

# Revision History

| Version | Date | Description |
|----------|------------|-----------------------------|
| 1.0 | 2026-08-07 | Initial accepted version. |
