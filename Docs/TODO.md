Also see [TODO.md in BabelWires](https://github.com/Malcohol/BabelWires/blob/main/TODO.md)

BabelWires-Music:
* Consider using quater-note as the basic duration unit rather than whole notes.
* Track's cache is not thread-safe.
* Support other formats
* Improved handling of event truncation, to allow events to traverse looped boundaries.
  - Use new group events to denote truncated end and start. 
  - When truncated end meets truncated start, act as though event was not truncated.
* TrackEvent::Category should be an identifier.
* Consider changing how durations are stored:
  - Could tracks carry a common-denominator and have notes just carry the nominators?
  - (e.g. like MIDI tracks)
* Consider changing the unit of duration.
* TrackBuilder: Make the same-time processing stricter, so merging tracks produces a more consistent result. 
  - Same-time handling will always be tricky and some loss of ordering-information is expected. If a program change occurs at the same time as a note, it matters whether it gets processed ahead of the note or not. We can lose some of that ordering during SMF import, so I hypothesize it's better to accept that reality and make things predicable.
  - Proposal: is it meaningful to organize simultaneous events so they strictly occur in the following sequence?
    1. Enclosed events whose end event is simultaneous
    2. end events
    3. non-group events
    4. enclosed events with no simultaneous start or end event.
    5. start events
    6. Enclosed events whose start event is simultaneous 
* BuildInPercussionInstruments should provide a set of unknown instruments like melodic instruments.
* Further deduplicate the built in instruments.

Seq2tape:
* Add another text field: info.
* Test Multichannel input and output
* Consider implementing basic WAV support myself, so project works without libsnd.
* FileAudioSource and FileAudioDest assert on libsnd errors.
  - If these can be data or use-case derived errors, the methods should instead return a result.
  - Consequently, the sample and wave reader APIs should also use result.

SMF
* Time signature
* Instruments
* Support Standard MIDI event types
* Yamaha XF chords
* Support Format 2 files.
* Test non-default channels switching to percussion (e.g. channel 11 in GM2).

Processors:
* First note, last note - Can be combined with the excerpt processor (and possibly quantize) to trim a track.
* Split by event category - Build a record of tracks by category
  - Would need category to be an identifier (see above)
  - Record type constructors (See BabelWires PR) OR registry of categories.

