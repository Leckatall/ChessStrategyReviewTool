---
type: api-reference
---

# ExplorerViewModel

`#include "explorer/explorer_vm.h"`

<!-- Breathe cannot render Qt properties as C++ members. Select their getters separately
     because Doxygen gives each property and its getter the same name. Add every new public
     member to :members: or to the Property accessors section below. -->
```{doxygenclass} csrt::presentation::ExplorerViewModel
:members: ExplorerViewModel, indexClicked, positionSummaryChanged
```

## Property accessors

```{doxygenfunction} csrt::presentation::ExplorerViewModel::tableModel()
```

```{doxygenfunction} csrt::presentation::ExplorerViewModel::positionSummary() const
```
