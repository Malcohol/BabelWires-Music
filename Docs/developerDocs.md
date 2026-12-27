# The Music Domain

Support for representing, loading and saving of Music sequence data.

## Project Structure

* `Music/MusicLib` - Music sequence data types and processing.
* `Music/MusicLibUi` - UI extensions for Music types
* `Music/Plugins` - Plugins providing support for specific music sequence formats
* `Music/Plugins/Smf` - Support for Standard MIDI files
* `Music/Plugins/Smf/Smf` - The SMF plugin defines source and target file format support for SMF files
* `Music/Plugins/Smf/Tests` - Unit tests for the SMF plugin
* `Music/Plugins/TestPlugin` - Some data structures useful for manual testing or unit tests
* `Music/Tests` - Unit tests for MusicLib and utilities to help with testing

## Representation of data

When loading or saving, the aim is to capture the _musical semantics_ of the data in a source file. We try to preserve as much semantic detail as possible so, for example, we choose types that have enough precision to represent source data accurately. We don't try to preserve non-semantic detail so, for example, if there were two equivalent ways of storing data in a file that had no musical significance, we would not attempt to preserve the particular way it was stored. A consequence is that files are not expected to round-trip through BabelWires with perfect fidelity.

It may not always be clear whether some data is semantically significant or not. The approach taken is to ask whether a user would actually care. 

Example of preserving data: The track structuring in SMF format 1 files could have been collapsed to a representation of the events on just the 16 MIDI channels (ignoring ports). However, we believe the track structure is deliberate and important to the user.

Example of discarding data: We don't record percussion bank selections. Instead, percussion events record their instrument. We believe the important thing here is the set of percussion instruments, not the precise bank that contains them.

## Instruments

There are large enums of built-in melodic and percussion instruments, defined using the GM, GM2, GS and XG instrument sets (see buildInInstrumentList.hpp and builtInPercussionInstruments.hpp). The lists have been partially deduplicated, i.e. entries in the GM2, GS and XG standard are sometimes mapped to the same instrument in BabelWires. Note that further deduplication is planned.

To the extent possible, plugins should make use of the built-in instruments. The choice of instrument should be based on semantics. For example, a "Grand Piano" voice from a dated low-budget synthesizer might sound more like the "Bright Acoustic Piano" of a modern high-end synthesizer, but the default choice in BabelWires should nevertheless be "Acoustic Grand Piano". When there is no good semantic match, a plugin can define its own instruments for use in addition to the built-in instruments.

For cases where a format or source file can include instrument information but the instrument isn't specified (e.g. a program change message in a non-General-MIDI Standard MIDI File), a set of "unknown instruments" is provided (see the UnknownInstruments enum).

## TODOs

See Domains/Music/Docs/TODO.md.
