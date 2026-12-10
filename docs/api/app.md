---
type: api-reference
---

# App layer

The app layer, in `src/app/` (namespace `csrt::application`), holds the use cases, the ports through which they reach the outside world, the session that owns the current board position and the arrows drawn on it, and the explorer session that owns the opening-explorer results. The [Layering design](../architecture/layering-design.md) explains where it sits among the other layers.

These pages are generated from the doc comments in the layer's headers, one page per header. The [comments convention](../conventions/documentation/comments.md) says how to write them.

## Session

- [Session](app/session.md): the owner of the current board position and the arrows drawn on it.
- [ExplorerSession](app/explorer-session.md): the owner of every opening-explorer result fetched while the application runs.

## Ports

- [OpeningExplorer](app/opening-explorer.md): the port through which the app layer asks for move statistics of a position.
- [RepertoireRepository](app/repertoire-repository.md): the port through which the app layer reads and writes repertoire files.

## Use cases

- [ExplorePosition](app/explore-position.md): fetches move statistics for the position the user is looking at.
- [PlayOnBoard](app/play-on-board.md): the use case through which the board is shown and played on.

```{toctree}
:hidden:

app/session
app/explorer-session
app/opening-explorer
app/repertoire-repository
app/explore-position
app/play-on-board
```
