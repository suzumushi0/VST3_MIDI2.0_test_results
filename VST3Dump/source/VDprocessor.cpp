//------------------------------------------------------------------------
// Copyright(c) 2026-11-26 suzumushi.
//------------------------------------------------------------------------

#include "VDprocessor.h"
#include "VDcids.h"

#include "base/source/fstreamer.h"
#include "pluginterfaces/vst/ivstparameterchanges.h"

// suzumushi
#include "pluginterfaces/vst/ivstevents.h"
#include "pluginterfaces/vst/ivstmidicontrollers.h"
#include "pluginterfaces/vst/ivstprocesscontext.h"
// for STR16 conversion
#include "public.sdk/source/vst/utility/stringconvert.h"
#include "public.sdk/source/common/commonstringconvert.h"

using namespace Steinberg;

namespace suzumushi {
//------------------------------------------------------------------------
// VST3DumpProcessor
//------------------------------------------------------------------------
VST3DumpProcessor::VST3DumpProcessor ()
{
	//--- set the wanted controller for our processor
	setControllerClass (kVST3DumpControllerUID);
}

//------------------------------------------------------------------------
VST3DumpProcessor::~VST3DumpProcessor ()
{}

//------------------------------------------------------------------------
tresult PLUGIN_API VST3DumpProcessor::initialize (FUnknown* context)
{
	// Here the Plug-in will be instantiated
	
	//---always initialize the parent-------
	tresult result = AudioEffect::initialize (context);
	// if everything Ok, continue
	if (result != kResultOk)
	{
		return result;
	}

	//--- create Audio IO ------
	addAudioOutput (STR16 ("Stereo Out"), Steinberg::Vst::SpeakerArr::kStereo);

	/* If you don't need an event bus, you can remove the next line */
	addEventInput (STR16 ("Event In"));
	addEventOutput (STR16 ("Event Out"));

	// suzumushi:
	fp = fopen ("c:\\users\\yourname\\desktop\\VST3Dump.txt", "w");

	return kResultOk;
}

//------------------------------------------------------------------------
tresult PLUGIN_API VST3DumpProcessor::terminate ()
{
	// Here the Plug-in will be de-instantiated, last possibility to remove some memory!

	// suzumushi:
	fclose (fp);	

	//---do not forget to call parent ------
	return AudioEffect::terminate ();
}

//------------------------------------------------------------------------
tresult PLUGIN_API VST3DumpProcessor::setActive (TBool state)
{
	//--- called when the Plug-in is enable/disable (On/Off) -----
	return AudioEffect::setActive (state);
}

//------------------------------------------------------------------------
tresult PLUGIN_API VST3DumpProcessor::process (Vst::ProcessData& data)
{
	// data.numOutputs == 0 mean parameters update only
	if (data.numOutputs == 0) {
		return kResultOk;
	}
	// Speaker arrangements (stereo out are required) check.
	if (data.outputs[0].numChannels < 2) {
		return kResultOk;
	}
	Vst::Sample32* out32_L = data.outputs [0].channelBuffers32 [0];
	Vst::Sample32* out32_R = data.outputs [0].channelBuffers32 [1];
	data.outputs[0].silenceFlags = 0b11;
	for (int32 i = 0; i < data.numSamples; i++)
		*out32_L++ = *out32_R++ = 0.0;

	if (data.inputEvents != nullptr && data.outputEvents != nullptr) {
		int32 numEvents = data.inputEvents->getEventCount ();
		for (int i = 0; i < numEvents; i++) {
			Vst::Event Event;
			if (data.inputEvents->getEvent (i, Event) == kResultOk) {
				fprintf (fp, "Count %d: type=%d, busIndex=%d, sampleOffset=%d, ppqPosition=%f, flags=%d\n", 
					i, Event.type, Event.busIndex, Event.sampleOffset, Event.ppqPosition, Event.flags);
				switch (Event.type) {
					case Vst::Event::kNoteOnEvent:
						fprintf (fp, " NoteOn: channel=%d, pitch=%d, tuning=%f, velocity=%f, length=%d, noteId=%d\n",
							Event.noteOn.channel + 1, Event.noteOn.pitch, Event.noteOn.tuning, Event.noteOn.velocity,
							Event.noteOn.length, Event.noteOn.noteId);
						break;
					case Vst::Event::kNoteOffEvent:
						fprintf (fp, " NoteOff: channel=%d, pitch=%d, velocity=%f, noteId=%d, tuning=%f\n",
							Event.noteOff.channel + 1, Event.noteOff.pitch, Event.noteOff.velocity,
							Event.noteOff.noteId, Event.noteOff.tuning);
						break;
					case Vst::Event::kDataEvent:
						fprintf (fp, " Data: size=%d, type=%d", Event.data.size, Event.data.type);
						for (int j = 0; j < Event.data.size; j++) {
							fprintf (fp, " %02X", Event.data.bytes [j]);
						}
						fprintf (fp, "\n");
						break;
					case Vst::Event::kPolyPressureEvent:
						fprintf (fp, " PolyPressure: channel=%d, pitch=%d, pressure=%f, noteId=%d\n",
							Event.polyPressure.channel + 1, Event.polyPressure.pitch, Event.polyPressure.pressure,
							Event.polyPressure.noteId);
						break;
					case Vst::Event::kNoteExpressionValueEvent:
						fprintf (fp, " NoteExpressionValue: typeId=%d, noteId=%d, value=%f\n",
							Event.noteExpressionValue.typeId,
							Event.noteExpressionValue.noteId, Event.noteExpressionValue.value);
						break;
					case Vst::Event::kNoteExpressionTextEvent:
						fprintf (fp, " NoteExpressionText: typeId=%d, noteId=%d, textLen=%d, text=%s\n",
							Event.noteExpressionText.typeId, Event.noteExpressionText.noteId, 
							Event.noteExpressionText.textLen, Vst::StringConvert::convert (Event.noteExpressionText.text));
						break;
					case Vst::Event::kNoteExpressionIntValueEvent:
						fprintf (fp, " NoteExpressionIntValue: typeId=%d, noteId=%d, value=%llu\n",
							Event.noteExpressionIntValue.typeId, Event.noteExpressionIntValue.noteId,
							Event.noteExpressionIntValue.value);
						break;
					case Vst::Event::kChordEvent:
						fprintf (fp, " Chord: root=%d, bassNote=%d, mask=%d, textLen=%d, text=%s\n",
							Event.chord.root, Event.chord.bassNote, Event.chord.mask,
							Event.chord.textLen, Vst::StringConvert::convert (Event.chord.text));
						break;
					case Vst::Event::kScaleEvent:
						fprintf (fp, " Scale: root=%d, mask=%d, textLen=%d, text=%s\n",
							Event.scale.root, Event.scale.mask, Event.scale.textLen, Vst::StringConvert::convert (Event.scale.text));
						break;
					case Vst::Event::kLegacyMIDICCOutEvent:
						fprintf (fp, " LegacyMIDICCOut: controlNumber=%d, channel=%d, value=%d, value2=%d\n",
							Event.midiCCOut.controlNumber, Event.midiCCOut.channel + 1,
							Event.midiCCOut.value, Event.midiCCOut.value2);
						break;
					default:
						fprintf (fp, " Unknown event type: %d\n", Event.type);
				}
				fflush (fp);
			}
		}

	    if (data.inputParameterChanges) {
		    int32 numParamsChanged = data.inputParameterChanges->getParameterCount ();
			 for (int32 index = 0; index < numParamsChanged; index++) {
			    if (auto* paramQueue = data.inputParameterChanges->getParameterData (index)) {
					int32 parameterId = paramQueue->getParameterId ();
					int32 numPoints = paramQueue->getPointCount ();
					for (int i = 0; i < numPoints; i++) {
						Vst::ParamValue value;
						int32 sampleOffset;
						if (paramQueue->getPoint (i, sampleOffset, value) == kResultTrue) {
							if (parameterId < 16 * Vst::kCountCtrlNumber) {
								int16 channel = parameterId / Vst::kCountCtrlNumber + 1;
								int16 contollerNumber = parameterId % Vst::kCountCtrlNumber;
								if (contollerNumber < Vst::kCountCtrlNumber - 2) {
									fprintf (fp, "MIDI CC, controller=%d, channel=%d, sampleOffset=%d, value=%f\n", contollerNumber, channel, sampleOffset, value);
								} else if (contollerNumber == Vst::kCountCtrlNumber - 2) {
									fprintf (fp, "Aftertouch, channel=%d, sampleOffset=%d, value=%f\n", channel, sampleOffset, value);
								} else if (contollerNumber == Vst::kCountCtrlNumber - 1) {
									fprintf (fp, "Pitch Bend, channel=%d, sampleOffset=%d, value=%f\n", channel, sampleOffset, value);
								}
							} else if (parameterId == 4000) {
								fprintf (fp, "RPN, channel=1, sampleOffset=%d, value=%f\n", sampleOffset, value);
#ifdef INOUT
								if (data.outputParameterChanges) {
									int32 q_index = 0;		// paramQueue index
									int32 p_index = 0;		// parameter index
									int32 p_offset = 0;		// parameter offset
									Steinberg::Vst::IParamValueQueue* paramQueue = data.outputParameterChanges->addParameterData (parameterId, q_index);
									if (paramQueue)
										paramQueue->addPoint (p_offset, value, p_index);
									fprintf (fp, "RPN parameter out\n");
								}
#endif
							} else if (parameterId == 4001) {
								fprintf (fp, "NRPN, channel=1, sampleOffset=%d, value=%f\n", sampleOffset, value);
							} else {
								fprintf (fp, "Unknown parameter ID=%d, sampleOffset=%d, value=%f\n", parameterId, sampleOffset, value);
							}
							fflush (fp);
						}
					}
				}
			}
		}
	}

	return kResultOk;
}

//------------------------------------------------------------------------
tresult PLUGIN_API VST3DumpProcessor::setupProcessing (Vst::ProcessSetup& newSetup)
{
	//--- called before any processing ----
	return AudioEffect::setupProcessing (newSetup);
}

//------------------------------------------------------------------------
tresult PLUGIN_API VST3DumpProcessor::canProcessSampleSize (int32 symbolicSampleSize)
{
	// by default kSample32 is supported
	if (symbolicSampleSize == Vst::kSample32)
		return kResultTrue;

	// disable the following comment if your processing support kSample64
	/* if (symbolicSampleSize == Vst::kSample64)
		return kResultTrue; */

	return kResultFalse;
}

//------------------------------------------------------------------------
tresult PLUGIN_API VST3DumpProcessor::setState (IBStream* state)
{
	// called when we load a preset, the model has to be reloaded
	IBStreamer streamer (state, kLittleEndian);
	
	return kResultOk;
}

//------------------------------------------------------------------------
tresult PLUGIN_API VST3DumpProcessor::getState (IBStream* state)
{
	// here we need to save the model
	IBStreamer streamer (state, kLittleEndian);

	return kResultOk;
}

//------------------------------------------------------------------------
} // namespace suzumushi
