# 04 — Scene Graph

## 1. Purpose

The Scene Graph is the canonical design-time representation of a level in AI Level Designer. It represents the structure and intent of a generated level before that intent is realized as Unreal Engine objects.

It is used by AI generation, validation, procedural generation, placement, and Unreal integration.

## 2. Core Model

```text
SceneGraph
├── Nodes
├── Semantic Relationships
└── Constraints
```

Nodes form the structural hierarchy. Relationships and constraints exist independently of that hierarchy.

## 3. Nodes

Every node has a small common identity and structural layer.

### Required

```text
id
type
name
```

### Structural

```text
parent
children
```

### Components

Specialized data is attached through components, such as:

- TransformComponent
- AssetComponent
- ProceduralComponent
- GameplayComponent
- ConstraintComponent
- MetadataComponent

Not every node requires every component.

## 4. Component-Based Model

Nodes use composition rather than deep inheritance.

Example:

```text
Door
├── Transform
├── Asset
├── Gameplay
└── Constraint
```

A tree might only require:

```text
Tree
├── Transform
└── Asset
```

## 5. Hierarchy

The parent-child hierarchy represents structural ownership.

A node may have zero or one parent. A parent may have multiple children.

The hierarchy supports organization, transform propagation, lifecycle relationships, and traversal.

## 6. Semantic Relationships

Semantic relationships represent meaning rather than hierarchy.

Examples:

```text
Door_A      CONNECTED_TO  Room_B
Switch_A    CONTROLS      Door_A
PlayerSpawn LEADS_TO      Room_A
```

These relationships are stored separately from the parent-child tree.

## 7. Constraints

Constraints represent rules that must be satisfied.

Examples:

```text
Door_A ALIGN_WITH Wall_A
Light_A MUST_BE_INSIDE Room_A
```

Semantic relationship:
> What does this mean?

Constraint:
> What must be true?

## 8. Static Assets

Static asset nodes reference existing Unreal resources.

The graph stores lightweight references and relevant overrides rather than embedding heavy binary asset data.

## 9. Procedural Objects

Procedural nodes describe how something should be generated.

Conceptually:

```text
ProceduralComponent
├── generator_type
├── seed
└── parameters
```

The procedural system evaluates this information and produces concrete graph data.

## 10. Serialization

The Scene Graph uses a normalized JSON representation.

```json
{
  "version": "1.0",
  "nodes": {
    "node_001": {},
    "node_002": {}
  },
  "relationships": [],
  "constraints": []
}
```

Nodes reference other nodes through IDs. This avoids deeply nested structures and makes references explicit.

## 11. Validation

Before construction in Unreal, the graph must pass validation.

Validation covers:

- schema validity
- required fields
- duplicate or missing IDs
- parent references
- component validity
- relationship references
- constraint references
- hierarchy integrity
- circular hierarchy detection

Invalid graphs must not proceed to Unreal construction.

## 12. Lifecycle

```text
JSON / AI Output
      ↓
Parse
      ↓
Validate
      ↓
Procedural Expansion
      ↓
Asset Resolution
      ↓
Placement
      ↓
Unreal Construction
```

The Scene Graph remains the central representation throughout this process.

## 13. Example

```text
Level
└── Room_A
    ├── Wall_North
    │   └── Asset
    ├── Door_A
    │   ├── Asset
    │   ├── Transform
    │   └── Constraint
    ├── Table_A
    │   ├── Asset
    │   └── Transform
    └── Light_A
        ├── Asset
        └── Transform
```

Relationships and constraints can then be stored separately:

```text
Door_A CONNECTED_TO Room_A
Door_A ALIGN_WITH Wall_North
```

## 14. V1 Design Rules

1. Scene Graph is the canonical design-time representation.
2. Nodes use composition through components.
3. Each node has at most one parent.
4. Semantic relationships are separate from hierarchy.
5. Constraints are separate from semantic relationships.
6. Static assets are referenced rather than embedded.
7. Procedural nodes describe generation rules and parameters.
8. JSON is the V1 serialization format.
9. Node references use stable IDs.
10. Invalid graphs cannot reach Unreal construction.

**Status: Frozen for V1**
