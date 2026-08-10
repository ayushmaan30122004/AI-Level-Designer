# ADR-005 — System Boundaries & Module Responsibilities

**Status:** Accepted  
**Date:** 2026-08-10

## Context

The plugin contains responsibilities for Unreal Editor interaction, Scene Graph management, AI communication, validation, procedural generation, placement, asset resolution, and Unreal Actor creation.

Tight coupling between these responsibilities would make the codebase difficult to change and maintain.

## Decision

The plugin uses modular logical subsystems with explicit responsibilities and controlled dependencies.

```text
Unreal Editor
      ↓
Editor Layer
      ↓
Scene Graph Core
      ├── AI Layer
      ├── Validation
      ├── Generation
      └── Placement
             ↓
       Asset Resolution
             ↓
       Unreal Adapter
             ↓
        Unreal World
```

These are logical boundaries first. V1 does not require every subsystem to be a separate Unreal module.

## Responsibilities

### Editor Layer

UI, user interactions, commands, status, and editor presentation.

### Scene Graph Core

Nodes, components, relationships, constraints, graph operations, and serialization interfaces.

### AI Layer

LLM communication, prompt construction, structured output handling, parsing, and AI-specific error handling.

### Generation / Procedural Layer

Procedural generators, seeds, generator expansion, and derived graph data.

### Placement Engine

Spatial placement, transforms, spatial constraints, and placement relationships.

### Asset Resolution

Asset references, loading, availability validation, and preparation for construction.

### Unreal Adapter

Translation of validated Scene Graph data into Unreal objects.

## Dependency Rule

Core systems should not depend on Unreal runtime objects unless their responsibility specifically requires Unreal integration.

The Scene Graph must not directly depend on `AActor` or `UWorld` simply to represent level data.

## Consequences

### Benefits

- Clear responsibilities.
- Easier testing.
- Reduced coupling.
- Easier future extension.
- Better debugging.
- Better contributor experience.

### Costs

- More interfaces.
- Some additional abstraction.
- More care required when assigning responsibilities.

## Alternatives Rejected

### One large plugin module

Would tightly couple unrelated responsibilities.

### Every subsystem as a separate Unreal module/plugin

Unnecessary complexity for V1.

### Direct cross-system access

Creates hidden dependencies and makes changes expensive.

## Frozen V1 Rule

AI Level Designer uses clear logical subsystem boundaries. Core graph and generation logic remain separated from Unreal-specific realization, while Unreal integration is isolated behind dedicated adapter/editor boundaries. Physical module separation is introduced only where justified by implementation needs.
