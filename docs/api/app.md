# App layer

The app layer, in `src/app/` (namespace `csrt::application`), holds the use cases, the ports through which they reach the outside world, and the session that owns the current board position and the arrows drawn on it. The [Layering design](../architecture/layering-design.md) explains where it sits among the other layers.

This page is generated from the doc comments in the layer's headers. The [comments convention](../conventions/comments.md) says how to write them.

## Session

```{doxygenclass} csrt::application::Session
```

## Ports

```{doxygenclass} csrt::application::OpeningExplorer
```

## Use cases

```{doxygenclass} csrt::application::ExplorePosition
```

```{doxygenclass} csrt::application::PlayOnBoard
```
