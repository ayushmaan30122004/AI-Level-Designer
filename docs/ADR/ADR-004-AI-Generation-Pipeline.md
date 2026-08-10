# ADR-004 — AI Generation Pipeline

**Status:** Accepted  
**Date:** 2026-08-10

## Context

The LLM interprets natural-language level requests, but direct LLM manipulation of Unreal Actors would introduce invalid data, unpredictable execution, difficult debugging, non-determinism, and tight coupling.

## Decision

The LLM generates Scene Graph data, not Unreal Engine objects.

```text
Natural Language Prompt
          ↓
       AI / LLM
          ↓
   Structured Graph Data
          ↓
      Parse Graph
          ↓
       Validate
          ↓
 Procedural Expansion
          ↓
   Asset Resolution
          ↓
    Placement Engine
          ↓
 Unreal Actor Creation
```

The core boundary is:

> AI proposes; deterministic systems validate and execute.

The AI layer may understand natural language, select node/component types, produce graph data, provide procedural parameters, and establish semantic relationships.

The AI layer must not directly spawn Actors, manipulate physics, load arbitrary assets, execute arbitrary C++, or bypass validation.

After validation, processing should be deterministic given the same graph and deterministic inputs such as procedural seeds.

Invalid AI output must not reach Unreal.

## Consequences

### Benefits

- AI is isolated from Unreal internals.
- Generated data can be validated.
- Deterministic processing is possible.
- Easier debugging and testing.
- AI providers can potentially be changed later.
- Scene Graph remains the stable interface between AI and the engine.

### Costs

- Structured AI output is required.
- Validation adds a processing stage.
- AI cannot directly perform arbitrary Unreal operations.

## Alternatives Rejected

### LLM directly controls Unreal

Unsafe, difficult to debug, and highly coupled.

### LLM generates executable code

Introduces unnecessary security, determinism, and maintenance problems for V1.

### AI only generates natural-language descriptions

Requires another system to infer structured level data.

## Frozen V1 Rule

The AI layer generates structured Scene Graph data. It never directly controls Unreal Engine. All AI output passes through deterministic validation and processing before Unreal objects are modified or created.
