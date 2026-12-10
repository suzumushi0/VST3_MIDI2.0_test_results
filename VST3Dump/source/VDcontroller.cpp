//------------------------------------------------------------------------
// Copyright(c) 2026-11-28 suzumushi.
//------------------------------------------------------------------------

#include "VDcontroller.h"
#include "VDcids.h"

// suzumushi:
#include "base/source/fstring.h"
#include "pluginterfaces/vst/ivstmidicontrollers.h"

using namespace Steinberg;

namespace suzumushi {

//------------------------------------------------------------------------
// VST3DumpController Implementation
//------------------------------------------------------------------------
tresult PLUGIN_API VST3DumpController::initialize (FUnknown* context)
{
	// Here the Plug-in will be instantiated

	//---do not forget to call parent ------
	tresult result = EditControllerEx1::initialize (context);
	if (result != kResultOk)
	{
		return result;
	}

	// Init Note Expression Types
	auto volumeNoteExp = new Vst::RangeNoteExpressionType (
		Vst::kVolumeTypeID, 
		String ("Volume"), 
		String ("CC7"), 
		String ("dB"), 
		Vst::kNoParentUnitId, 
		1.0, 0.0, 1.0,						// initial, min, max
		0,
		2);
	volumeNoteExp->setMin (0.0);
	volumeNoteExp->setMax (100.0);
	noteExpressionTypes.addNoteExpressionType (volumeNoteExp);

	auto panNoteExp = new Vst::RangeNoteExpressionType (
		Vst::kPanTypeID, 
		String ("Pan"), 
		String ("CC10"), 
		nullptr,
		Vst::kNoParentUnitId, 
		0.5, 0.0, 1.0,						// initial, min, max
		Vst::NoteExpressionTypeInfo::kIsBipolar,
		2);
	panNoteExp->setMin (-100.0);
	panNoteExp->setMax (100.0);
	noteExpressionTypes.addNoteExpressionType (panNoteExp);

	auto tuningNoteExp = new Vst::RangeNoteExpressionType (
		Vst::kTuningTypeID, 
		String ("Tuning"), 
		String ("Tun"), 
		String ("Semitone"), 
		Vst::kNoParentUnitId, 
		0.5, 0.0, 1.0,						// initial, min, max
		Vst::NoteExpressionTypeInfo::kIsBipolar,
		2);
	tuningNoteExp->getInfo ().valueDesc.minimum = 0.3;		// while NoteExpression tuning range is +/- 10 octaves,
	tuningNoteExp->getInfo ().valueDesc.maximum = 0.7;		// MPE pitch bend range is +/- 48 semitones, so we limit the range to +/- 4 octaves
	tuningNoteExp->setMin (-10.0 * 12.0);					// semitones
	tuningNoteExp->setMax (10.0 * 12.0);					// semitones
	noteExpressionTypes.addNoteExpressionType (tuningNoteExp);

	for (int channel = 0; channel < 16; channel++) {
		for (int i = 0; i < Vst::kCountCtrlNumber; i++) {
			Vst::RangeParameter* param = new Vst::RangeParameter (STR16 ("Control"), channel * Vst::kCountCtrlNumber + i);
			parameters.addParameter (param);
		}
	}
	Vst::RangeParameter* rpn_param = new Vst::RangeParameter (STR16 ("RPN"), 4000);
	parameters.addParameter (rpn_param);
	Vst::RangeParameter* nrpn_param = new Vst::RangeParameter (STR16 ("NRPN"), 4001);
	parameters.addParameter (nrpn_param);

	return result;
}

//------------------------------------------------------------------------
tresult PLUGIN_API VST3DumpController::terminate ()
{
	// Here the Plug-in will be de-instantiated, last possibility to remove some memory!

	//---do not forget to call parent ------
	return EditControllerEx1::terminate ();
}

//------------------------------------------------------------------------
tresult PLUGIN_API VST3DumpController::setComponentState (IBStream* state)
{
	// Here you get the state of the component (Processor part)
	if (!state)
		return kResultFalse;

	return kResultOk;
}

//------------------------------------------------------------------------
tresult PLUGIN_API VST3DumpController::setState (IBStream* state)
{
	// Here you get the state of the controller

	return kResultTrue;
}

//------------------------------------------------------------------------
tresult PLUGIN_API VST3DumpController::getState (IBStream* state)
{
	// Here you are asked to deliver the state of the controller (if needed)
	// Note: the real state of your plug-in is saved in the processor

	return kResultTrue;
}

//------------------------------------------------------------------------
IPlugView* PLUGIN_API VST3DumpController::createView (FIDString name)
{
	// Here the Host wants to open your editor (if you have one)
	if (FIDStringsEqual (name, Vst::ViewType::kEditor))
	{
		// create your editor here and return a IPlugView ptr of it
        return nullptr;
	}
	return nullptr;
}

//------------------------------------------------------------------------
// suzumushi:
int32 PLUGIN_API VST3DumpController:: getNoteExpressionCount (
	int32 busIndex, 
	int16 channel)
{
	if (busIndex == 0 && channel == 0) {
		return (noteExpressionTypes.getNoteExpressionCount ());
	}
	return (0);
}

//-----------------------------------------------------------------------------
tresult PLUGIN_API VST3DumpController::getNoteExpressionInfo (
	int32 busIndex, 
	int16 channel,
	int32 noteExpressionIndex,
	Vst::NoteExpressionTypeInfo& info /*out*/)
{
	if (busIndex == 0 && channel == 0) {
		return (noteExpressionTypes.getNoteExpressionInfo (noteExpressionIndex, info));
	}
	return kResultFalse;
}

//-----------------------------------------------------------------------------
tresult PLUGIN_API VST3DumpController::getNoteExpressionStringByValue (
    int32 busIndex, 
	int16 channel, 
	Vst::NoteExpressionTypeID id,
    Vst::NoteExpressionValue valueNormalized /*in*/, 
	Vst::String128 string /*out*/)
{
	if (busIndex == 0 && channel == 0) {
		return (noteExpressionTypes.getNoteExpressionStringByValue (id, valueNormalized, string));
	}
	return kResultFalse;
}

//-----------------------------------------------------------------------------
tresult PLUGIN_API VST3DumpController::getNoteExpressionValueByString (
    int32 busIndex, 
	int16 channel, 
	Vst::NoteExpressionTypeID id, 
	const Vst::TChar* string /*in*/,
    Vst::NoteExpressionValue& valueNormalized /*out*/)
{
	if (busIndex == 0 && channel == 0) {
		return (noteExpressionTypes.getNoteExpressionValueByString (id, string, valueNormalized));
	}
	return kResultFalse;
}

//-----------------------------------------------------------------------------
tresult PLUGIN_API VST3DumpController:: getMidiControllerAssignment (
	int32 busIndex, int16 channel, Vst::CtrlNumber midiControllerNumber, Vst::ParamID& id)
{
	if (busIndex == 0 && channel < 16 && midiControllerNumber < Vst::kCountCtrlNumber) {
		id = channel * Vst::kCountCtrlNumber + midiControllerNumber;
		return kResultTrue;
	}
	return kResultFalse;
}

//-----------------------------------------------------------------------------
uint32 PLUGIN_API VST3DumpController:: getNumMidi2ControllerAssignments (Vst::BusDirections direction)
{
#ifndef INOUT
	if (direction == Vst::kInput)
		return (2);
	return (0);
#else
	return (2);
#endif
}

//-----------------------------------------------------------------------------
tresult PLUGIN_API VST3DumpController:: getMidi2ControllerAssignments (
	Vst::BusDirections direction, 
	const Vst::Midi2ControllerParamIDAssignmentList& list)
{
#ifndef INOUT
	if (direction == Vst::kInput) {
		list.map [0].pId = 4000;
		list.map [0].busIndex = 0;
		list.map [0].channel = 0;
		list.map [0].controller = Vst::Midi2Controller::create (true, 0, 0);	// RPN, bank=0, index=0

		list.map [1].pId = 4001;
		list.map [1].busIndex = 0;
		list.map [1].channel = 0;
		list.map [1].controller = Vst::Midi2Controller::create (false, 0, 0);	// NRPN, bank=0, index=0

		return kResultTrue;
	}
	return kResultFalse;
#else
	list.map [0].pId = 4000;
	list.map [0].busIndex = 0;
	list.map [0].channel = 0;
	list.map [0].controller = Vst::Midi2Controller::create (true, 0, 0);	// RPN, bank=0, index=0

	list.map [1].pId = 4001;
	list.map [1].busIndex = 0;
	list.map [1].channel = 0;
	list.map [1].controller = Vst::Midi2Controller::create (false, 0, 0);	// NRPN, bank=0, index=0

	return kResultTrue;
#endif
}

//-----------------------------------------------------------------------------
uint32 PLUGIN_API VST3DumpController:: getNumMidi1ControllerAssignments (Vst::BusDirections direction)
{
#ifndef INOUT
	if (direction == Vst::kInput)
		return (Vst::kCountCtrlNumber * 16);
	return (0);	
#else
	return (Vst::kCountCtrlNumber * 16);
#endif
}

//-----------------------------------------------------------------------------
tresult PLUGIN_API VST3DumpController:: getMidi1ControllerAssignments (
	Vst::BusDirections direction, 
	const Vst::Midi1ControllerParamIDAssignmentList& list)
{
	if (list.count < Vst::kCountCtrlNumber * 16)
		return kResultFalse;
#ifndef INOUT
	if (direction == Vst::kInput) {
		for (uint32 i = 0; i < Vst::kCountCtrlNumber * 16; i++) {
			int channel = i / Vst::kCountCtrlNumber;
			int controller = i % Vst::kCountCtrlNumber;
			list.map [i].pId = i;
			list.map [i].busIndex = 0;
			list.map [i].channel = channel;
			list.map [i].controller = controller;
		}
		return kResultTrue;
	} 
	return kResultFalse;
#else
	for (uint32 i = 0; i < Vst::kCountCtrlNumber * 16; i++) {
		int channel = i / Vst::kCountCtrlNumber;
		int controller = i % Vst::kCountCtrlNumber;
		list.map [i].pId = i;
		list.map [i].busIndex = 0;
		list.map [i].channel = channel;
		list.map [i].controller = controller;
	}
	return kResultTrue;
#endif
}
//------------------------------------------------------------------------
} // namespace suzumushi
