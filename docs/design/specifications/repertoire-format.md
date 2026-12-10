---
code-refs:
  csrt::data::FileRepertoireRepository: 6b3837f0d910
  csrt::data::LichessExplorerParser::parseStats: 1d6d287437bf
  csrt::data::RepertoireJson: '566951284124'
  csrt::data::RepertoireJson::fromJson: f9d67ed163b8
  csrt::data::RepertoireJson::toJson: fa4e099a28f1
  csrt::domain::Colour: 4d449f12b6b6
  csrt::domain::MoveData: f017445a4824
  csrt::domain::PositionGraph: b089d69b1185
  csrt::domain::PositionGraph::Edge: 9a3acef6089c
  csrt::domain::PositionGraph::Node: 4dc601e8b49a
  csrt::domain::PositionGraph::addMove: 08446158f5c4
  csrt::domain::PositionGraph::positions: 2eb47c02d3e6
  csrt::domain::PositionKey: 63b7677b306e
  csrt::domain::PositionKey::value: a1c2e1404c71
  csrt::domain::PositionMoves: f3ecbab08ee1
  csrt::domain::PositionStats: a8e107ad81b7
  csrt::domain::Repertoire: 95e19bf7c5d7
  src/data/repertoire/repertoire_json.cpp#read-results: 0e8207472b6b
  src/data/repertoire/repertoire_json.cpp#read-version: 75000bbb0671
  src/data/repertoire/repertoire_json.cpp#replay-positions: f58103e9ba29
  src/data/repertoire/repertoire_json.cpp#write-records: e39765623872
---

# Repertoire file format

::::{note}
**Status: partly built**

:::{depends} RepertoireJson FileRepertoireRepository
{cref}`RepertoireJson` reads and writes major version 1 of the format, and
{cref}`FileRepertoireRepository` stores the document in a file. Nothing in the app opens or saves
a repertoire yet, so the read-only handling of a newer minor version and **Save As** are
proposed. There is no migration class, because no older major version exists.
:::
::::

A repertoire is saved as a `.csrt` file holding one JSON document. The
[Repertoire editor](../features/repertoire-editor.md) describes when the file is opened, saved and
replaced. This page describes what the file contains, how its version changes and how a file of
another version is read.

## The document

:::{depends} Repertoire Colour PositionGraph PositionGraph::Node PositionGraph::Edge PositionKey PositionMoves PositionStats MoveData RepertoireJson::toJson src/data/repertoire/repertoire_json.cpp#write-records
A file for White whose only line is **1.e4** looks like this, with the snapshot's move list
shortened:

```json
{
  "format": "csrt-repertoire",
  "version": { "major": 1, "minor": 0 },
  "colour": "white",
  "positions": [
    {
      "key": "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq -",
      "moves": [
        { "uci": "e2e4", "target": "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq -" }
      ],
      "snapshot": {
        "results": { "whiteWins": 1000, "draws": 900, "blackWins": 800 },
        "moves": [
          { "uci": "e2e4", "results": { "whiteWins": 450, "draws": 380, "blackWins": 370 } }
        ]
      }
    },
    {
      "key": "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq -",
      "moves": []
    }
  ]
}
```

| Key | Type | Meaning |
| --- | --- | --- |
| `"format"` | string | Always `"csrt-repertoire"`. Identifies the document as a repertoire. |
| `"version"` | object | The format version: `"major"` and `"minor"`, both non-negative integers. See [Versions](#versions). |
| `"colour"` | string | `"white"` or `"black"`: the side the repertoire is played from. |
| `"positions"` | array | One record per position in the repertoire, the starting position included, in the order {cref}`PositionGraph::positions` lists them. |

Each position record holds:

| Key | Type | Meaning |
| --- | --- | --- |
| `"key"` | string | The position's key: the first four fields of its FEN, as {cref}`PositionKey::value` gives them. |
| `"moves"` | array | The recorded moves from this position, in the order they were added. Each is an object with `"uci"`, the move in UCI notation, and `"target"`, the key of the position it reaches. |
| `"snapshot"` | object, optional | The opening explorer's results saved for this position. Absent when none was saved, which differs from a snapshot of a position with no games. |

A snapshot holds `"results"`, the results of every game that reached the position, and `"moves"`,
the moves played from it in the explorer's order, each with its `"uci"` and `"results"`. A
`"results"` object holds `"whiteWins"`, `"draws"` and `"blackWins"` as non-negative integers.
:::

:::{depends} LichessExplorerParser::parseStats PositionStats src/data/repertoire/repertoire_json.cpp#read-results
The file stores no game total. The reader computes it as the sum of the three counts, as the
explorer parser does for a Lichess reply, so a file cannot hold a total that disagrees with them.
:::

The file holds no local path, credentials, navigation history or explorer cache, so it can be
copied to another installation on its own.

## Versions

The version has two parts, and every change to the format raises one of them.

- A **minor** change only adds keys. Every key it adds is optional and safe to ignore: a reader
  that doesn't know the key reads every other key with unchanged meaning, and a file without the
  key means what it meant before the key existed.
- A **major** change is any other change: removing a key, moving it to another place in the
  document, or changing an existing key's meaning, type, units or allowed values. A new colour
  value or a switch from UCI to another move notation is major, even though no key moves.

A major change resets the minor number to 0. [ADR-0008](../../adr/0008-version-the-repertoire-format-with-major-and-minor-numbers.md)
records the choice of these two numbers.

## Reading a file of another version

:::{depends} RepertoireJson::fromJson src/data/repertoire/repertoire_json.cpp#read-version
The reader checks `"format"` first, so a JSON file that isn't a repertoire is reported as such
rather than as an unsupported version. It then compares the file's version with the newest it
knows.
:::

| File's version | What the app does |
| --- | --- |
| Same major, same or older minor | Reads it. A key the file's minor predates takes the meaning the file had without it. The next save records the app's own version. |
| Same major, newer minor | Opens it read-only and ignores the keys it doesn't know. No edit or autosave writes to it. |
| Older major | Migrates it automatically, then reads it as the current major. The next save overwrites the file in the current version. |
| Newer major | Refuses to open it. |

The reader ignores keys it doesn't know, whatever the file's version.

**Save As** stays available for a read-only file. Before writing, it warns in one line that the
copy leaves out data this version can't read. The copy records the app's own version and becomes
the active, editable file, as after any Save As. The original keeps the keys only a newer version
understands.

A separate migration class turns a document of an older major into one of the current major,
so the reader handles the current major only
([ADR-0009](../../adr/0009-migrate-older-repertoire-files-outside-the-reader.md)). A migration
that would lose data from the older version needs its own handling, designed when such a
migration first arises.

## Validating a file

:::{depends} PositionGraph::addMove src/data/repertoire/repertoire_json.cpp#replay-positions src/data/repertoire/repertoire_json.cpp#read-results
After the version and colour, the reader starts at the standard starting position and replays
each reachable position's moves, in the file's order, through {cref}`PositionGraph::addMove`.
It rejects move text that isn't UCI, an illegal move, a declared target that differs from the
position the move reaches, a reached position with no record, and a count that isn't a
non-negative whole number. It visits each position once, so a cycle ends the walk. Records that
no move reaches are ignored, and the next save leaves them out. The reader returns a complete
repertoire or an error, never part of one.
:::

The reader doesn't look for duplicate records or moves, or otherwise guard against a file edited
by hand: the app's writer can't produce them, and its round-trip tests check what it writes.

The `.csrt` extension helps the file picker find repertoires. The reader validates the contents
whatever the file is called.
