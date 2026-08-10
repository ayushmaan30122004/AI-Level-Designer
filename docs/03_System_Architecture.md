# 03 — System Architecture

## 1. Purpose

This document defines the high-level architecture of the AI Level Designer for Unreal Engine. It describes how the major subsystems interact and establishes boundaries between AI, the Scene Graph, deterministic generation systems, and Unreal Engine.

The architecture is based on ADR-000 through ADR-005.

## 2. Architecture Principles

- The Scene Graph is the canonical design-time representation.
- Nodes use composition through components.
- AI proposes structured data; deterministic systems validate and execute it.
- Unreal-specific realization is isolated from core graph logic.
- Subsystems communicate through defined interfaces and data structures.
- V1 prioritizes simplicity, maintainability, and extensibility over unnecessary complexity.

## 3. High-Level Architecture

```text
User
  ↓
Natural Language
  ↓
AI / LLM
  ↓
Scene Graph
  ↓
Validation
  ↓
Procedural Generation / Placement / Asset Resolution
  ↓
Unreal Adapter
  ↓
Unreal Engine
  ↓
Editable Level
```

The Scene Graph represents design intent; Unreal Engine realizes that intent.

## 4. Core Subsystems

| Subsystem | Responsibility |
|---|---|
| Editor Layer | User interface and editor interaction |
| AI Layer | Prompt processing and structured graph generation |
| Scene Graph Core | Nodes, components, relationships, constraints |
| Validation | Schema, reference, and hierarchy validation |
| Procedural Generation | Expansion of procedural definitions |
| Placement Engine | Spatial placement and constraint resolution |
| Asset Resolution | Resolving and loading Unreal assets |
| Unreal Adapter | Converting graph data into Unreal objects |

These are logical boundaries. V1 does not require every logical subsystem to be a separate physical Unreal module.

## 5. Data Flow

```text
Prompt
  ↓
AI
  ↓
Structured Graph
  ↓
Parse
  ↓
Validate
  ↓
Expand Procedural Nodes
  ↓
Resolve Assets
  ↓
Solve Placement
  ↓
Create Unreal Actors
```

AI does not directly manipulate the Unreal world.

## 6. Generation Pipeline

### Design Phase

```text
Prompt → AI → Scene Graph → Validation
```

### Construction Phase

```text
Validated Graph
  → Procedural Expansion
  → Asset Resolution
  → Placement
  → Unreal Actor Creation
```

This allows generated data to be inspected and validated before modifying the Unreal level.

## 7. Unreal Integration

The Unreal Adapter translates validated Scene Graph information into Unreal objects.

```text
Scene Graph Node
      ↓
Unreal Adapter
      ↓
AActor + UActorComponents
```

The Scene Graph does not own Unreal's live Actor state.

Unreal remains responsible for Actors, Components, rendering, physics, world state, and runtime lifecycle.

## 8. Dependency Boundaries

Core graph logic should not directly depend on Unreal runtime objects simply to represent level data.

Unreal-dependent systems are introduced where Unreal interaction is actually required.

## 9. Validation and Error Handling

No unvalidated AI output should reach Unreal.

```text
AI Output
   ↓
Validation
   ├── Valid → Build
   └── Invalid → Error Report
```

Validation includes schema validity, required fields, node references, hierarchy integrity, component validity, and constraint references.

## 10. V1 Architectural Constraints

- Unreal Engine remains the target platform.
- The Scene Graph remains the canonical design-time representation.
- Nodes use composition through components.
- JSON is the initial persistence and transport format.
- AI generates structured graph data rather than Unreal code.
- Deterministic systems process validated graph data.
- Unreal realization is isolated behind dedicated integration boundaries.
- New features should not unnecessarily expand the architecture.

## 11. Related ADRs

- ADR-000 — Architecture Philosophy
- ADR-001 — Scene Graph as Canonical Design-Time Representation
- ADR-002 — Component-Based Node Architecture
- ADR-003 — Scene Graph Data Model & Serialization
- ADR-004 — AI Generation Pipeline
- ADR-005 — System Boundaries & Module Responsibilities

**Status: Frozen for V1**
