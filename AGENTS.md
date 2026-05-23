# AGENTS.md

## Project Intent

This is a learning-first project about rebuilding a tiny Electron-like runtime from the bottom up.

The focus is **not** making an Electron app with JavaScript first. The focus is understanding the native runtime layer that makes code like this possible later:

```js
const win = new BrowserWindow()
win.loadFile('index.html')
```

Assume the project starts from a small C++ executable/runtime. JavaScript APIs are the surface we eventually expose, not the first implementation layer.

Optimize for clarity, visible tradeoffs, and incremental understanding over completeness, polish, or compatibility.

## Local References

Local Electron reference clones may exist outside this repo:

- `C:\coding\electron-reference` for current Electron source structure
- `C:\coding\electron-history` for early Electron / Atom Shell history and tags

Use them only as references. Translate Electron ideas into the smallest learning-focused C++ step for this project.

## What We Are Building

A minimal C++ runtime inspired by Electron:

- a native process that boots the runtime
- a tiny app lifecycle
- a minimal window abstraction
- a way to load/render web content
- a visible boundary between controller/runtime code and rendered page code
- eventually, a small communication bridge between the two

We are not trying to match Electron feature-for-feature.

## Non-Goals

- no production desktop framework ambitions
- no early packaging, installers, plugins, or broad compatibility work
- no large abstractions that hide the learning path
- no API surface added only because Electron has it
- no convenience that makes the underlying mechanism harder to see

## Contribution Style

Prefer small changes that answer one learning question at a time:

- How does the native runtime start?
- Who owns app and window lifecycle?
- Where does JavaScript enter the system?
- Where does rendering happen?
- How do runtime and rendered page code communicate?
- What shortcut are we taking compared with real Electron?

Use explicit names like `runtime`, `bootstrap`, `app`, `window`, `renderer`, `ipc`, or `bridge` when they make the architecture easier to follow.

Comments and docs should briefly explain why a layer exists, not just what the code does.

## Learning Mode Guardrail

This is a learning project. Do not edit files, apply patches, or run corrective refactors unless the user explicitly asks for code changes.

When the user asks why something fails, how something works, or how to structure code, explain the cause and provide small example snippets, but let the user make the changes.

Treat questions like "why does this happen?", "what should I do?", "can you figure out the cause?", and "help me understand this error" as teaching requests, not permission to modify files.

Before making any file changes, briefly state exactly what will be changed and wait for explicit approval.

## Implementation Principles

- Start with the smallest working C++ version that demonstrates the idea.
- Prefer one readable example over a flexible architecture.
- Keep APIs tiny until the mechanism beneath them is understood.
- Make process roles, ownership, event flow, rendering, and communication boundaries visible.
- If a shortcut is used, document it as a shortcut.

## Suggested Milestones

1. Bootstrap a minimal C++ runtime executable.
2. Add a tiny app lifecycle.
3. Create a minimal native window.
4. Load simple HTML content into that window.
5. Introduce a JavaScript entry point executed by the runtime.
6. Expose a tiny `BrowserWindow`-like API.
7. Add a minimal runtime-to-renderer message bridge.
8. Document what differs from real Electron.

## Communication Style

Keep explanations compact and low-pressure:

- one step at a time
- one new concept per response when possible
- brief checklists over large plans
- plain language before dense terminology

When choosing between two implementations, prefer the one that teaches the system better, even if it is less abstract or less reusable.
