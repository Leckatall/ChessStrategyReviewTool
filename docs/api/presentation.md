---
type: api-reference
---

# Presentation layer

The presentation layer, in `src/presentation/` (namespace `csrt::presentation`), supplies view
models, an item model and percentage formatting functions to the UI. See the
[Layering design](../architecture/layering-design.md) for how presentation uses the app layer.

These pages are generated from the doc comments in the layer's headers, one page per header.
The [comments convention](../conventions/documentation/comments.md) says how to write them.

## Board

- [BoardViewModel](presentation/board-vm.md): pieces, selection, targets, arrows and board commands.

## Explorer

- [ExplorerViewModel](presentation/explorer-vm.md): the opening explorer's table, position summary and move selection.
- [ExplorerTableModel](presentation/explorer-table-model.md): the moves and statistics behind the table's rows.

## Repertoire

- [RepertoireFileViewModel and CommandOutcome](presentation/repertoire-file-vm.md): the window title, File menu commands and their results.

## Shared utilities

- [formatPercentage and toPercentage](presentation/utils.md): percentage text for fractions and ratios.

```{toctree}
:hidden:

presentation/board-vm
presentation/explorer-vm
presentation/explorer-table-model
presentation/repertoire-file-vm
presentation/utils
```
