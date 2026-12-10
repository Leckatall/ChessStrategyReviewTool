---
type: specification
status: partly built
code-refs:
  csrt::application::LoadedRepertoire: ddefaa82c606
  csrt::data::FileRepertoireRepository::load: f4c6902e3ff9
  csrt::data::RepertoireJson::MAJOR: 159ca6ba0768
  csrt::data::RepertoireJson::MINOR: 64059f9ca550
  csrt::data::RepertoireJson::fromJson: f9d67ed163b8
  csrt::data::RepertoireJson::toJson: fa4e099a28f1
  csrt::domain::PositionGraph::addMove: 08446158f5c4
  csrt::domain::PositionGraph::positions: 2eb47c02d3e6
  csrt::domain::PositionGraph::reachableWithout: 6b14455caa01
  csrt::domain::PositionKey::PositionKey: 98b8f882417f
  src/data/repertoire/repertoire_json.cpp#read-results: 0e8207472b6b
  src/data/repertoire/repertoire_json.cpp#read-version: 75000bbb0671
  src/data/repertoire/repertoire_json.cpp#replay-positions: f58103e9ba29
  src/data/repertoire/repertoire_json.cpp#write-records: e39765623872
---

# Repertoire file format

A `.csrt` file carries one {term}`repertoire` between installations as a JSON document. Version
1.0 defines the document's fields, ordering and reader checks. The
[Repertoire editor](../features/repertoire-editor.md#how-a-file-becomes-active) describes when
the player opens or saves a file.

## The document

:::{depends} RepertoireJson::toJson PositionGraph::positions PositionGraph::reachableWithout PositionKey::PositionKey src/data/repertoire/repertoire_json.cpp#write-records
| Key | Type | Meaning |
| --- | --- | --- |
| `"format"` | string | Always `"csrt-repertoire"`. |
| `"version"` | object | `"major"` and `"minor"`, both non-negative integers. See [Versions](#versions). |
| `"colour"` | string | `"white"` or `"black"`, the side the repertoire is played from. |
| `"positions"` | array | One record per reachable position, including the starting position. The writer uses breadth-first order from the start, following each position's moves in recording order. |

Each position record has the following fields.

| Key | Type | Meaning |
| --- | --- | --- |
| `"key"` | string | The {term}`position key`. |
| `"moves"` | array | The recorded moves from the position, in the order they were added. Each object has a `"uci"` string containing the {term}`UCI move` and a `"target"` string containing the key of the resulting position. |
| `"snapshot"` | object, optional | The {term}`saved statistics` for this position. Omission means no statistics were saved. A snapshot with zero games records a successful result. |

A snapshot has a `"results"` object for the position and a `"moves"` array in the explorer's
order. Each snapshot move has a `"uci"` string and a `"results"` object. Both kinds of results
contain the non-negative integer game counts `"whiteWins"`, `"draws"` and `"blackWins"`.

The file is self-contained. Local paths, credentials, board history and live explorer results
stay outside the document.
:::

:::{depends} src/data/repertoire/repertoire_json.cpp#read-results
The reader derives the game total from the three counts, so the file cannot supply an
inconsistent total.
:::

## Versions

:::{depends} RepertoireJson::MAJOR RepertoireJson::MINOR RepertoireJson::toJson
The writer emits major 1, minor 0.
:::

A minor change adds only optional keys that older readers can ignore without changing the
meaning of any known key. Absence retains the earlier meaning. Any change to existing keys,
including their location, type, meaning, units or allowed values, raises the major version and
resets the minor to zero. [ADR-0008](../../adr/0008-version-the-repertoire-format-with-major-and-minor-numbers.md)
records the proposed versioning decision.

## Reading a file of another version

:::{depends} RepertoireJson::fromJson LoadedRepertoire src/data/repertoire/repertoire_json.cpp#read-version
The reader checks the format identifier before comparing versions. It reads its own major,
ignores unknown keys and reports whether the file's minor is newer. For any other major,
the reader returns an unsupported-version error.
:::

### Newer minor files

:::{planned} Open newer minor files read-only
:::

The editor opens a newer minor file read-only. Edits and autosave leave the source file alone.
**Save As** warns that the copy omits data this version cannot read. A successful copy uses
the writer's version and becomes the active, editable file. When the copy goes to a separate
file, the source retains its unknown keys. The editor's
[open questions](../features/repertoire-editor.md#open-questions) track what happens when the
chosen path targets the source file.

### Older major files

:::{planned} Migrate the first older major
:::

A separate migration component converts an older major document to the current major before
the current reader sees it. The next save writes the current version. Each major change
supplies a migration step from the preceding major. A change that loses data defines its
handling when it arises. [ADR-0009](../../adr/0009-migrate-older-repertoire-files-outside-the-reader.md)
records the proposed migration decision.

The [editor stages](../features/repertoire-editor.md#stages) track read-only opening and migration.

## Validating a file

:::{depends} FileRepertoireRepository::load RepertoireJson::fromJson PositionGraph::addMove src/data/repertoire/repertoire_json.cpp#replay-positions src/data/repertoire/repertoire_json.cpp#read-results
The repository reads by contents regardless of the filename extension. It returns an unreadable
error for file access or read failures and a wrong-format error for malformed JSON or a document
other than a repertoire. The reader distinguishes an unsupported major version from invalid
repertoire contents.

To build the graph, the reader indexes the position records by key, starts at the standard
starting position and replays each reachable position's moves in record order. It rejects a
missing record for a reached position, malformed or illegal recorded moves, and targets that
differ from the positions reached. A saved statistics entry requires non-negative whole counts
and syntactically valid UCI for each saved move. A position is visited once, so cycles
terminate. Unreachable records are omitted from the resulting repertoire, and the next save
leaves them out. The reader returns a complete repertoire or an error.

The writer produces unique position records and recorded moves. The reader performs no
duplicate checks. The validation above and the writer's round-trip tests cover files produced
by the app.
:::

## Example

:::{depends} RepertoireJson::toJson src/data/repertoire/repertoire_json.cpp#write-records
This White repertoire contains only **1.e4**, with an example snapshot's move list shortened.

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
:::

## Version history

| Version | Date | Change and effect |
| --- | --- | --- |
| 1.0 | 2026-12-09 | First version of the `.csrt` JSON format for portable local repertoires (`c1888e8`). Introduced the versioned reader and writer. |
