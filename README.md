# Lumina Class Switch Node

A single Blueprint node — **Switch on Blueprint Class** — that routes execution through
one of several output pins based on a class reference. Think "Switch on Enum," except the
cases are Blueprint or native classes you choose.

## Features

- One class input (`Selection`) plus one execution input.
- Add/remove output pins directly on the node (**+ Add pin**), each mapped to a class.
- Optional `Default` pin for the no-match case.
- Exact-class matching out of the box (subclass matching is a one-line change — see below).

## Requirements

- Unreal Engine 5.7
- Works in **Blueprint-only** projects (when installed as a binary build) and in **C++** projects.

## Installation

1. Copy the `LuminaClassSwitchNode` folder into your project's `Plugins/` directory
   (create it if it doesn't exist).
2. Launch the project. If prompted, enable the plugin under **Edit → Plugins**, then restart.

Blueprint-only projects require a binary build of the plugin (precompiled DLLs). C++ projects
can use either the binary build or the source directly.

## Usage

1. In any Blueprint graph, right-click and search for **Switch on Blueprint Class**.
2. Wire a class into **Selection** (for example, from a `Get Class` node).
3. Click **+ Add pin**, then assign each case's class in
   **Details → Pin Options → Pin Classes**.
4. Connect each case output — and optionally **Default** — to downstream logic.

## Matching semantics

By default the node matches the **exact** class. To also match subclasses, edit
`NotEqual_ClassClass` in
`Source/LuminaClassSwitchNode/Private/LuminaClassSwitchLibrary.cpp`:

```cpp
// Exact match (default):
return *A != *B;

// Match subclasses too:
return !(*A && *B && A->IsChildOf(B));
```

With subclass matching, **pin order matters** — the first matching case wins, so list the
most-derived classes first.

## How it works

The node is a `UK2Node_Switch` subclass. At Blueprint compile time it expands into a chain of
class-comparison + branch nodes, so there is zero per-frame reflection cost at runtime.

| Module | Type | Contents |
|---|---|---|
| `LuminaClassSwitchNode` | Runtime | `ULuminaClassSwitchLibrary` — the comparison call; ships in packaged games. |
| `LuminaClassSwitchNodeEditor` | UncookedOnly | `UK2Node_LuminaSwitchClass` — the node; editor-only, stripped from cooked builds. |

## License

See [LICENSE](LICENSE). The bundled MIT license suits free or independent distribution. If you
publish through Fab / the Unreal Engine Marketplace, that store's content license governs use
instead.
