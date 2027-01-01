SET( MUSICLIB_SRCS
	DataTypes/minCentreMaxValue.cpp
	DataTypes/minMaxValue.cpp
	DataTypes/timeSignature.cpp
	Processors/accompanimentSequencerProcessor.cpp
	Processors/chordMapProcessor.cpp
	Processors/concatenateProcessor.cpp
	Processors/excerptProcessor.cpp
	Processors/fingeredChordsProcessor.cpp
	Processors/getChordTypesProcessor.cpp
	Processors/buildAccompanimentProcessor.cpp
	Processors/mergeProcessor.cpp
	Processors/monophonicSubtracksProcessor.cpp
	Processors/percussionMapProcessor.cpp
	Processors/quantizeProcessor.cpp
	Processors/repeatProcessor.cpp
	Processors/silenceProcessor.cpp
	Processors/splitAtPitchProcessor.cpp
	Processors/transposeProcessor.cpp
	Functions/accompanimentSequencerFunction.cpp
	Functions/appendTrackFunction.cpp
	Functions/fingeredChordsFunction.cpp
	Functions/fitToChordFunction.cpp
	Functions/getChordTypesFunction.cpp
	Functions/mapChordsFunction.cpp
	Functions/excerptFunction.cpp
	Functions/repeatFunction.cpp
	Functions/percussionMapFunction.cpp
	Functions/mergeFunction.cpp
	Functions/monophonicSubtracksFunction.cpp
	Functions/quantizeFunction.cpp
	Functions/splitAtPitchFunction.cpp
	Functions/transposeFunction.cpp
	Types/chord.cpp
	Types/chordTypeSet.cpp
	Types/genericAccompaniment.cpp
	Types/keySignature.cpp
 	Types/pitch.cpp
	Types/Tempo/tempoType.cpp
	Types/timeSignatureType.cpp
	Types/Track/TrackEvents/chordEvents.cpp
	Types/Track/TrackEvents/notePressureEvent.cpp
	Types/Track/TrackEvents/expressionEvent.cpp
	Types/Track/TrackEvents/instrumentEvent.cpp
	Types/Track/TrackEvents/keySignatureEvent.cpp
	Types/Track/TrackEvents/metronomeIntervalEvent.cpp
	Types/Track/TrackEvents/noteEvents.cpp
	Types/Track/TrackEvents/notationRateEvent.cpp
	Types/Track/TrackEvents/panEvent.cpp
	Types/Track/TrackEvents/pitchBendEvent.cpp
	Types/Track/TrackEvents/percussionEvents.cpp
	Types/Track/TrackEvents/pressureEvent.cpp
	Types/Track/TrackEvents/selectInstrumentEvent.cpp
	Types/Track/TrackEvents/sustainEvent.cpp
	Types/Track/TrackEvents/tempoEvent.cpp
	Types/Track/TrackEvents/textEvents.cpp
	Types/Track/TrackEvents/timeSignatureEvent.cpp
	Types/Track/TrackEvents/trackEvent.cpp
	Types/Track/TrackEvents/volumeEvent.cpp
	Types/Track/track.cpp
	Types/Track/trackBuilder.cpp
	Types/Track/trackType.cpp
	Types/Track/trackTypeConstructor.cpp
	Instruments/builtInInstruments.cpp
	Percussion/percussionTypeTag.cpp
	Percussion/builtInPercussionInstruments.cpp
	Percussion/percussionSetWithPitchMap.cpp
	Utilities/monophonicNoteIterator.cpp
	DataTypes/tempo.cpp
	Utilities/musicUtilities.cpp
	Utilities/trackValidator.cpp
	libRegistration.cpp
   )

ADD_LIBRARY( musicLib ${MUSICLIB_SRCS} )
TARGET_INCLUDE_DIRECTORIES( musicLib
	PUBLIC
		$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}>
		$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/Domains/Music>
		$<INSTALL_INTERFACE:include>
)
TARGET_LINK_LIBRARIES(musicLib PUBLIC BabelWiresLib)

if(BUILD_SHARED_LIBS)
	set_target_properties(musicLib PROPERTIES
		CXX_VISIBILITY_PRESET hidden
		VISIBILITY_INLINES_HIDDEN ON)
	target_compile_definitions(musicLib PRIVATE MUSICLIB_EXPORTS)
else()
	target_compile_definitions(musicLib PUBLIC MUSICLIB_STATIC)
endif()
