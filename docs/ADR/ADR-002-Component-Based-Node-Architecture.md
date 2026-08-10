# ADR-002 — Component-Based Node Architecture

**Status:** Accepted  
**Date:** 2026-08-10

## Context

Scene Graph nodes may represent combinations of spatial, asset, gameplay, procedural, constraint, and metadata capabilities.

A deep inheritance hierarchy becomes difficult to maintain when capabilities need to be combined.

## Decision

Scene Graph nodes use a component-based architecture rather than a deep inheritance hierarchy.

The node provides identity and structural information, while components provide specialized capabilities.

```text
Node
├── Identity
├── Hierarchy
├── Transform Component
├── Asset Component
├── Procedural Component
├── Gameplay Component
├── Constraint Component
└── Metadata Component
```

A node contains only the components required for its purpose.

The core node owns concepts such as `id`, `type`, `name`, parent relationship, child relationships, and its component collection.

## Consequences

### Benefits

- Easier extension.
- Less inheritance complexity.
- Better separation of responsibilities.
- Natural support for feature combinations.
- Easier serialization and testing.

### Costs

- More indirection when accessing data.
- Component validation is required.
- Compatibility rules may be required.
- Runtime mapping to Unreal components must be designed carefully.

## Alternatives Rejected

### Deep inheritance hierarchy

Difficult to represent combinations of capabilities.

### One giant Node class

Creates a large structure containing many unrelated optional fields.

## Frozen V1 Rule

Nodes define identity and structural relationships; components define specialized capabilities and data. Nodes prefer composition over inheritance.
