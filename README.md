# DecoAI — starter project

**Initial configuration**
- Scope: Both (selection + whole level)
- Style: Custom prompt
- Quality: All
- Platform target: Android first
- Language: C++ / Geode SDK

## What is included
- Geode mod metadata and CMake project
- Configuration model
- Offline prompt-to-decoration-plan prototype
- Minimal mod load hook

## Important boundary
The current code does not add, move, modify, or delete level objects. It generates decoration suggestions only. Keep AI planning separate from any procedural editor functionality and check the current Geode rules before publishing or adding editor-mutating features.

## Build
Install the Geode SDK and Geode CLI for your platform, then from this directory run:

```bash
geode build
```

If your installed SDK template uses a different metadata schema or CMake setup, regenerate the project with the current Geode CLI and copy the `src` files into that template.

## Next milestones
1. Add a Geode popup with prompt input and scope selection.
2. Read selection/level metadata through supported editor APIs.
3. Show a structured preview plan.
4. Add settings, error handling and Android build workflow.
