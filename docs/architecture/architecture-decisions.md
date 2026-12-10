---
type: group
---

# Architecture decisions

The decisions behind CSRT's architecture are recorded as Architecture Decision Records (ADRs), one decision per record, in `docs/adr/`. Each ADR gives the context that required the decision, the choice made, the alternatives considered and the consequences accepted with it. The [Architecture overview](architecture-overview.md) and [Layering design](layering-design.md) describe the design those decisions produced, and link to the ADR behind each rule.

How to write an ADR, and what each status means, is set out in the [Architecture Decision Records](../conventions/documentation/architecture-decision-records.md) convention.

## Records

The table is generated from the ADR files, so it always lists every ADR, in identifier order. It gives each one's decision title; open an ADR for its status and reasoning. On GitHub, where the table isn't rendered, the records are the files in `docs/adr/`, starting with [ADR-0001](../adr/0001-organise-csrt-into-layers-whose-dependencies-point-inward.md).

```{adr-table}
```

```{toctree}
:glob:
:hidden:

../adr/*
```
