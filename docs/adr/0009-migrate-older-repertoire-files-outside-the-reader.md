# ADR-0009: Migrate older repertoire files outside the reader

- **Status:** proposed
- **Date:** 2026-12-09

## Context

Under [ADR-0008](0008-version-the-repertoire-format-with-major-and-minor-numbers.md), a major change to the repertoire format removes, moves or redefines keys. A file written in an older major therefore cannot be read as if it were in the current one.

Repertoires are kept for a long time, so files of every past major can still reach a newer app. A reader that handled every past major would carry checks for each old layout on the path that reads every current file, and those checks would grow with each major change.

When this ADR was recorded, the format was at its first major version and no file had been written.

## Decision

The reader of repertoire files handles the current major only. Turning a document of an older major into one of the current major is the job of a separate migration component, which runs before the reader sees the document.

Migration is part of the application, but it is not on the reader's path: the reader contains no knowledge of older layouts, and the migration does not change how a current-major file is read.

## Consequences

- The reader, and the tests that cover it, deal with one layout. Old layouts never add branches to the code that reads every current file.
- Migration code can be written, tested and later removed without touching the reader.
- Each major change has to come with a migration step from the previous major, and the reader of the outgoing major is effectively rewritten as that step.
- A file of an older major goes through two stages before it opens, so opening it costs more than opening a current file.
- A major change that drops information has no lossless migration. Such a change needs its own handling, designed when it first arises.

## Alternatives considered

- **Have the reader handle every major.** Not selected because guards for outdated layouts would accumulate on the reader's main path.
- **Migrate with a separate tool outside the application.** Not selected because migration can stay independent of the reader while living in the application, as long as it stays off the reader's path.

## Links

- [Repertoire file format](../design/specifications/repertoire-format.md#reading-a-file-of-another-version): when migration runs and what happens to the migrated file.
