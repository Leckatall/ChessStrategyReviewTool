---
type: group
---

# Components

Each component design tells callers what they can rely on from a component that several features
use: the state it owns, the invariants it maintains and when it announces changes. For the
outline, see [Component design pages](../../conventions/documentation/component-design-pages.md).

- [Board and notation](board-and-notation.md) explains legal moves, undo, FEN loading and checked notation values.
- [Session](session.md) owns the current position and its arrows and announces changes to both.
- [ExplorerSession](explorer-session.md) owns opening statistics and tracks pending lookups by position.
- [SessionRepertoire](session-repertoire.md) owns the open repertoire and tracks its save state.

```{toctree}
:hidden:

board-and-notation
session
explorer-session
session-repertoire
```
