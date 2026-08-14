# Lumina Blueprint Utils

A growing collection of Blueprint utilities for Unreal Engine.

Today it ships two flow-control nodes that route execution across several output pins based on
a class or Actor. Think "Switch on Enum," except the cases are Blueprint or native classes you
choose:

- **Switch on Blueprint Class** — routes on a class *reference* you feed in.
- **Switch on Actor Class** — routes on an Actor *instance*, casting it to each case class and
  exposing the cast result on an `As X` pin.

## Features

### Switch on Blueprint Class

- One class input (`Selection`) plus one execution input.
- Add/remove output pins directly on the node (**+ Add pin**), each mapped to a class.
- Optional `Default` pin for the no-match case.
- Exact-class matching out of the box (subclass matching is a one-line change — see below).

### Switch on Actor Class (multi-cast)

- One `Actor` input (`Selection`) plus one execution input.
- Each case is a class; the input Actor is cast against the cases **in order**, and the first
  successful cast fires that case's execution pin.
- Every case exposes an **`As X`** output pin (typed to the case class) carrying the cast
  result, so you can use the down-cast Actor without a separate `Cast To` node.
- Optional `Default` pin for the no-match case. Casts match subclasses (standard cast rules),
  so list the most-derived classes first.

## Requirements

- Unreal Engine 5.7
- Works in **Blueprint-only** projects (when installed as a binary build) and in **C++** projects.
- **Packaging** a Blueprint-only project needs a C++ toolchain installed (on Windows, Visual
  Studio 2022 with the *Game development with C++* workload). Unreal compiles the plugin's
  runtime module into your game executable, so the editor alone isn't enough at package time.

## Installation

1. Copy the `LuminaBlueprintUtils` folder into your project's `Plugins/` directory
   (create it if it doesn't exist).
2. Launch the project, tick **Lumina Blueprint Utils** under **Edit → Plugins**, then restart.

Step 2 is required — the plugin ships disabled by default, and ticking it is what writes a
plugin reference into your `.uproject`. In a Blueprint-only project that reference is also what
tells Unreal to compile the runtime module into packaged builds; without it, packaging quietly
falls back to the stock engine executable and the game fails at startup with *"module
'LuminaBlueprintUtils' could not be found."*

Blueprint-only projects need a binary build of the plugin (precompiled DLLs) to run the editor.
C++ projects can use either the binary build or the source directly.

## Usage

### Switch on Blueprint Class

1. In any Blueprint graph, right-click and search for **Switch on Blueprint Class**.
2. Wire a class into **Selection** (for example, from a `Get Class` node).
3. Click **+ Add pin**, then assign each case's class in
   **Details → Pin Options → Pin Classes**.
4. Connect each case output — and optionally **Default** — to downstream logic.

### Switch on Actor Class

1. In any Blueprint graph, right-click and search for **Switch on Actor Class**.
2. Wire an Actor into **Selection** (for example, an `Other Actor` from an overlap event).
3. Click **+ Add pin**, then assign each case's class in
   **Details → Pin Options → Pin Classes** (the picker is limited to `Actor` subclasses).
4. Connect each case's execution output and its **`As X`** pin to downstream logic, and
   optionally wire **Default** for the no-match case.

## Matching semantics

By default the node matches the **exact** class. To also match subclasses, edit
`NotEqual_ClassClass` in
`Source/LuminaBlueprintUtils/Private/LuminaClassSwitchLibrary.cpp`:

```cpp
// Exact match (default):
return *A != *B;

// Match subclasses too:
return !(*A && *B && A->IsChildOf(B));
```

With subclass matching, **pin order matters** — the first matching case wins, so list the
most-derived classes first.

## How it works

Both nodes are `UK2Node_Switch` subclasses that expand at Blueprint compile time, so there is
zero per-frame reflection cost at runtime:

- **Switch on Blueprint Class** expands into a chain of class-comparison + branch nodes.
- **Switch on Actor Class** expands into a chain of standard `Dynamic Cast` nodes — each case's
  `Cast Failed` falls through to the next case, and finally to `Default`.

| Module | Type | Contents |
|---|---|---|
| `LuminaBlueprintUtils` | Runtime | `ULuminaClassSwitchLibrary` — the comparison call; ships in packaged games. |
| `LuminaBlueprintUtilsEditor` | UncookedOnly | `UK2Node_LuminaSwitchClass` and `UK2Node_LuminaSwitchActorClass` — the nodes; editor-only, stripped from cooked builds. |

## License

See [LICENSE](LICENSE). The bundled MIT license suits free or independent distribution. If you
publish through Fab / the Unreal Engine Marketplace, that store's content license governs use
instead.
