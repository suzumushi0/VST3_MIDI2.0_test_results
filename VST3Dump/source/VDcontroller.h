//------------------------------------------------------------------------
// Copyright(c) 2026-11-26 suzumushi.
//------------------------------------------------------------------------

#pragma once

#include "public.sdk/source/vst/vsteditcontroller.h"

// suzumushi:
#include "public.sdk/source/vst/vstnoteexpressiontypes.h"
#include "pluginterfaces/vst/ivstnoteexpression.h"
#include "pluginterfaces/vst/ivstmidimapping2.h"


namespace suzumushi {

//------------------------------------------------------------------------
//  VST3DumpController
// 
// 	suzumushi: see /VST Home/Technical Documentation/[3.0.1] Parameter MIDI Mapping
//	and / VST Home / Technical Documentation [3.8.0] Parameter MIDI Mapping 2 (MIDI 2.0 support)
//------------------------------------------------------------------------
class VST3DumpController : public Steinberg::Vst::EditControllerEx1,
	public Steinberg::Vst::INoteExpressionController,	// suzumushi
	public Steinberg::Vst::IMidiMapping,				// suzumushi
	public Steinberg::Vst::IMidiMapping2				// suzumushi
{
public:
//------------------------------------------------------------------------
	VST3DumpController () = default;
	~VST3DumpController () SMTG_OVERRIDE = default;

    // Create function
	static Steinberg::FUnknown* createInstance (void* /*context*/)
	{
		return (Steinberg::Vst::IEditController*)new VST3DumpController;
	}

	//--- from IPluginBase -----------------------------------------------
	Steinberg::tresult PLUGIN_API initialize (Steinberg::FUnknown* context) SMTG_OVERRIDE;
	Steinberg::tresult PLUGIN_API terminate () SMTG_OVERRIDE;

	//--- from EditController --------------------------------------------
	Steinberg::tresult PLUGIN_API setComponentState (Steinberg::IBStream* state) SMTG_OVERRIDE;
	Steinberg::IPlugView* PLUGIN_API createView (Steinberg::FIDString name) SMTG_OVERRIDE;
	Steinberg::tresult PLUGIN_API setState (Steinberg::IBStream* state) SMTG_OVERRIDE;
	Steinberg::tresult PLUGIN_API getState (Steinberg::IBStream* state) SMTG_OVERRIDE;

	// suzumushi
	//--- INoteExpressionController ------------------
	Steinberg::int32 PLUGIN_API getNoteExpressionCount (
		Steinberg::int32 busIndex, 
		Steinberg::int16 channel) SMTG_OVERRIDE;
	Steinberg::tresult PLUGIN_API getNoteExpressionInfo (
		Steinberg::int32 busIndex,
		Steinberg::int16 channel, 
		Steinberg::int32 noteExpressionIndex,
		Steinberg::Vst::NoteExpressionTypeInfo& info /*out*/) SMTG_OVERRIDE;
	Steinberg::tresult PLUGIN_API getNoteExpressionStringByValue (
		Steinberg::int32 busIndex, 
		Steinberg::int16 channel, 
		Steinberg::Vst::NoteExpressionTypeID id,
		Steinberg::Vst::NoteExpressionValue valueNormalized /*in*/,
		Steinberg::Vst::String128 string /*out*/) SMTG_OVERRIDE;
	Steinberg::tresult PLUGIN_API getNoteExpressionValueByString (
	    Steinberg::int32 busIndex, 
		Steinberg::int16 channel, 
		Steinberg::Vst::NoteExpressionTypeID id, 
		const Steinberg::Vst::TChar* string /*in*/,
	    Steinberg::Vst::NoteExpressionValue& valueNormalized /*out*/) SMTG_OVERRIDE;
	//---IMidiMapping---------------------------
	Steinberg::tresult PLUGIN_API getMidiControllerAssignment (
		Steinberg::int32 busIndex, 
		Steinberg::int16 channel, 
		Steinberg::Vst::CtrlNumber midiControllerNumber, 
		Steinberg::Vst::ParamID& id) SMTG_OVERRIDE;
	//--- IMidiMapping2 ------------------------------
	Steinberg::uint32 PLUGIN_API getNumMidi2ControllerAssignments (Steinberg::Vst::BusDirections direction) SMTG_OVERRIDE;
	Steinberg::tresult PLUGIN_API getMidi2ControllerAssignments (
		Steinberg::Vst::BusDirections direction, 
		const Steinberg::Vst::Midi2ControllerParamIDAssignmentList& list) SMTG_OVERRIDE;
	Steinberg::uint32 PLUGIN_API getNumMidi1ControllerAssignments (Steinberg::Vst::BusDirections direction) SMTG_OVERRIDE;
	Steinberg::tresult PLUGIN_API getMidi1ControllerAssignments (
		Steinberg::Vst::BusDirections direction, 
		const Steinberg::Vst::Midi1ControllerParamIDAssignmentList& list) SMTG_OVERRIDE;

 	//---Interface---------
	// suzumushi
	OBJ_METHODS (VST3DumpController, EditControllerEx1)
	DEFINE_INTERFACES
		// suzumushi
        DEF_INTERFACE (INoteExpressionController)
		DEF_INTERFACE (IMidiMapping)
		DEF_INTERFACE (IMidiMapping2)
		END_DEFINE_INTERFACES (EditController)
    DELEGATE_REFCOUNT (EditController)

//------------------------------------------------------------------------
protected:
	//suzumushi
	Steinberg::Vst::NoteExpressionTypeContainer noteExpressionTypes;
};

//------------------------------------------------------------------------
} // namespace suzumushi
