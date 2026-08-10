# ADR-003 — Scene Graph Data Model & Serialization

**Status:** Accepted  
**Date:** 2026-08-10

## Context

The Scene Graph requires an in-memory representation and a serialized representation for saving, loading, AI communication, version control, and debugging.

Deeply nested JSON makes cross-node relationships and circular references harder to manage.

## Decision

The Scene Graph uses a normalized, ID-based data model with a flat node registry and separate relationship and constraint registries.

```text
SceneGraph
├── nodes
│   ├── node_001
│   ├── node_002
│   └── node_003
├── relationships
└── constraints
```

Nodes reference other nodes through IDs.

Every node has a small mandatory core:

```text
id
type
name
parent
components
```

The hierarchy follows one node to at most one parent.

Semantic relationships and constraints are stored separately from the hierarchy.

JSON is the V1 persistence and transport format. It is not the conceptual data model.

A schema/version identifier is mandatory so future versions can migrate older graph data.

## Consequences

### Benefits

- Efficient node lookup.
- Clear separation of hierarchy and relationships.
- Easier serialization.
- Easier validation.
- Better version-control diffs.
- Easier AI communication.
- No circular JSON nesting problems.

### Costs

- References must be resolved by ID.
- Validation becomes essential.
- Graph traversal requires explicit relationship resolution.

## Alternatives Rejected

### Deeply nested JSON

Tightly couples serialization to hierarchy and makes cross-node relationships difficult.

### Unreal Actor serialization

Couples the graph to transient Unreal object state.

### Separate data format per subsystem

Creates multiple sources of truth.

## Frozen V1 Rule

The Scene Graph uses a normalized, ID-based data model. Nodes are stored independently, while semantic relationships and constraints use separate registries. JSON is the V1 persistence and transport format.
