# ADR-0008: Version the repertoire format with major and minor numbers

- **Status:** proposed
- **Date:** 2026-12-09

## Context

The repertoire editor saves each repertoire as one JSON file that can be copied to another installation without companion files ([Repertoire editor](../design/features/repertoire-editor.md#what-travels-in-a-csrt-file)). Installations can run different versions of the app, so a file can be opened by an app older or newer than the one that wrote it.

The editor rewrites the whole file after every accepted edit. An app that reads a file it only partly understands and then saves it can therefore destroy data it never displayed.

When this ADR was recorded, no code read or wrote the format and no repertoire file existed. Once files exist, the meaning of their version cannot be changed without breaking the apps that already read them.

## Decision

Every repertoire file records its format version as two integers, a major and a minor number, and every change to the format raises one of them.

A minor change only adds keys. Each key it adds is optional and safe to ignore: a reader that does not know the key reads every other key with unchanged meaning, and a file without the key means what it meant before the key existed.

Every other change is major: removing a key, moving it to another place in the document, or changing an existing key's meaning, type, units or allowed values.

A reader ignores keys it does not know. An app can therefore read any file of its own major, whatever the minor. Files of another major are outside this decision.

## Consequences

- An older app can open a file written by a newer app of the same major, so a repertoire copied between installations stays readable while the format grows by minor changes.
- An app that reads a newer-minor file has ignored its unknown keys, and writing the file back would delete them. Every app must stop that from happening; the [Repertoire file format](../design/specifications/repertoire-format.md#reading-a-file-of-another-version) opens such files read-only.
- Every addition must have a meaning when absent. A key that older readers cannot safely ignore costs a major change, even when it only adds information.
- A misspelled optional key is ignored rather than reported, so a writer's mistake can drop data silently. Round-trip tests of the writer have to catch it.

## Alternatives considered

- **A single version number, with every change migrated on read.** Not selected because an older app could then open no file written by a newer one, although files are meant to move between installations.
- **Reject unknown keys.** Not selected because it catches only misspelled optional keys, which writer tests catch, and the reader would have to know which keys belong to each minor version.
- **A version string such as `1.0`.** Not selected because two integers need no parsing and compare numerically.

## Links

- [Repertoire file format](../design/specifications/repertoire-format.md): the keys and the rules for reading a file of another version.
- [ADR-0009](0009-migrate-older-repertoire-files-outside-the-reader.md): how files of an older major are read.
