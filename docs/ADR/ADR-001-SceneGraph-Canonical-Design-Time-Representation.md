# ADR-001 — Scene Graph as the Canonical Design-Time Representation

**Status:** Accepted  
**Date:** 2026-08-10

## Context

The plugin needs a common representation of a generated level that can be produced by AI, validated before Unreal modification, processed by procedural systems, consumed by the placement engine, serialized, and converted into Unreal Actors.

Using Unreal Actors as the source of truth would tightly couple core systems to Unreal's runtime/editor state. JSON is a persistence and transport format, not the conceptual model.

## Decision

The Scene Graph is the canonical design-time representation of the level's design intent.

It represents:

- spatial hierarchy
- node identity
- transforms
- asset references
- components
- semantic relationships
- constraints
- procedural definitions
- gameplay configuration
- relevant editor metadata

Unreal Engine remains responsible for realizing that design as editor/runtime objects.

```text
Natural Language
      ↓
     AI
      ↓
 Scene Graph
      ↓
 Validation
      ↓
 Generation / Placement
      ↓
 Unreal Integration
      ↓
 AActors / Components
```

The Scene Graph does not replace Unreal Engine and does not own live Actor state, physics simulation state, rendering state, GPU resources, or transient runtime state.

## Consequences

### Benefits

- AI has a structured target.
- Generation can be validated before affecting the level.
- Levels can be serialized and version-controlled.
- Procedural generation can be deterministic.
- Core logic can be tested independently of Actor manipulation.
- Multiple systems can operate on the same representation.

### Costs

- Synchronization between the graph and Unreal must be managed.
- Serialization and versioning are required.
- Validation is required.
- Direct Unreal edits introduce synchronization questions.

## Alternatives Rejected

### Unreal Actors as source of truth

Too tightly coupled to Unreal's object and runtime state.

### JSON as source of truth

JSON is a persistence/transport format, not the conceptual model.

### Separate representation per subsystem

Creates multiple sources of truth and synchronization problems.

## Frozen V1 Rule

The Scene Graph is the single canonical representation of design intent. Generation and construction systems operate from it, while Unreal Engine owns realization and runtime state.
