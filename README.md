# AI Level Designer for Unreal Engine

AI Level Designer is an open-source Unreal Engine Editor plugin that aims to
convert natural-language level descriptions into editable level prototypes.

## Project Status

🚧 **Early Development**

The V1 architecture and core design decisions are currently frozen.

The Unreal Engine project and `AILevelDesigner` editor plugin have been
integrated into the repository, successfully built, and verified to initialize
inside Unreal Engine 5.6.

AI-driven level generation is **not implemented yet**.

## Vision

The long-term goal is to allow developers to describe a level using natural
language and generate an editable Unreal Engine level prototype through an
AI-assisted pipeline.

The **Scene Graph** serves as the canonical design-time representation between
AI generation and Unreal Engine.

## Architecture

The planned generation pipeline is:

```text
Natural Language
       ↓
AI Generation
       ↓
Scene Graph
       ↓
Validation
       ↓
Placement & Constraints
       ↓
Unreal Engine
       ↓
Editable Level
```

The Scene Graph is the central source of truth for the design-time level
representation.

## Repository Structure

```text
AI-Level-Designer/
│
├── AILevelDesigner.uproject
├── Config/             Unreal configuration
├── Content/            Unreal project content
├── Plugins/            Unreal Engine plugins
│   └── AILevelDesigner/
├── Source/             Unreal project source
├── docs/               Project and architecture documentation
├── Examples/           Example data and generated-level examples
├── Tests/              Test infrastructure
└── Tools/              Development utilities
```

## Documentation

### Core Documents

- [Project Vision](docs/01_Project_Vision.md)
- [Product Requirements](docs/02_Product_Requirements.md)
- [System Architecture](docs/03_System_Architecture.md)
- [Scene Graph](docs/04_Scene_Graph.md)
- [Future Ideas](docs/Future_Ideas.md)

### Architecture Decision Records

- [ADR-000 — Architecture Philosophy](docs/ADR/ADR-000-Architecture-Philosophy.md)
- [ADR-001 — Scene Graph](docs/ADR/ADR-001-SceneGraph-Canonical-Design-Time-Representation.md)
- [ADR-002 — Component Architecture](docs/ADR/ADR-002-Component-Based-Node-Architecture.md)
- [ADR-003 — Data Model & Serialization](docs/ADR/ADR-003-SceneGraph-Data-Model-and-Serialization.md)
- [ADR-004 — AI Pipeline](docs/ADR/ADR-004-AI-Generation-Pipeline.md)
- [ADR-005 — System Boundaries](docs/ADR/ADR-005-System-Boundaries-and-Module-Responsibilities.md)

## Development

### Requirements

- Unreal Engine 5.6
- Visual Studio with C++ development tools
- Git

### Getting Started

1. Clone the repository.
2. Open `AILevelDesigner.uproject` with Unreal Engine 5.6.
3. Allow Unreal Engine to generate project files if required.
4. Build the project.
5. Open the Unreal Editor.
6. Verify that the `AILevelDesigner` plugin is enabled and initialized.

The plugin source is located at:

```text
Plugins/AILevelDesigner/
```

## Current Capabilities

The project currently provides:

- Unreal Engine 5.6 project foundation
- AI Level Designer editor plugin foundation
- Plugin initialization inside the Unreal Editor
- V1 system architecture
- Scene Graph architecture
- Component-based node architecture
- Scene Graph serialization design
- AI generation pipeline architecture
- Architecture Decision Records (ADRs)

## Not Yet Implemented

The following systems are planned but are not currently implemented:

- Natural-language AI generation
- Scene Graph runtime implementation
- Scene Graph validation
- Placement engine
- Spatial constraint solving
- Asset resolution pipeline
- AI provider integration
- Automatic level generation
- Automated test suite

## Roadmap

### Phase 1 — Plugin Foundation

- [x] Unreal Engine project integration
- [x] Editor plugin integration
- [x] Plugin initialization
- [x] Initial architecture documentation

### Phase 2 — Scene Graph

- [ ] Scene Graph data structures
- [ ] Node/component system
- [ ] JSON serialization
- [ ] Graph validation
- [ ] Referential integrity validation

### Phase 3 — Level Construction

- [ ] Placement engine
- [ ] Transform propagation
- [ ] Constraint system
- [ ] Asset resolution
- [ ] Actor spawning

### Phase 4 — AI Integration

- [ ] AI provider interface
- [ ] Natural-language prompt processing
- [ ] Structured Scene Graph generation
- [ ] AI response validation
- [ ] Generation error handling

### Phase 5 — End-to-End Generation

- [ ] Natural-language → Scene Graph
- [ ] Scene Graph → Unreal level
- [ ] Editable generated levels
- [ ] Example generated scenes
- [ ] Automated testing

## Architecture Principles

The project follows several core principles:

- **Scene Graph as the source of truth**
- **Component-based node architecture**
- **Explicit separation between hierarchy and semantic relationships**
- **Validation before level construction**
- **Procedural generation through deterministic rules and seeds**
- **Unreal Engine remains the execution environment**
- **AI generates structured data rather than directly manipulating the level**
- **Architecture decisions are documented through ADRs**

## Project Documentation

The complete architecture and design decisions are documented in the
[`docs/`](docs/) directory.

The project intentionally keeps documentation focused on the systems required
to build and understand the tool rather than treating the project as a
thesis-sized research document.

## Contributing

The project is currently in early development.

Contributions, technical discussions, and suggestions are welcome as the
implementation evolves.

Please review the project documentation and architecture decisions before
proposing major structural changes.

## License

This project is open source under the MIT License.

See [LICENSE](LICENSE) for details.