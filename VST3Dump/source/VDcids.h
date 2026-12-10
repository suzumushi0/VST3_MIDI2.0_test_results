//------------------------------------------------------------------------
// Copyright(c) 2026-11-25 suzumushi.
//------------------------------------------------------------------------

#pragma once

#include "pluginterfaces/base/funknown.h"
#include "pluginterfaces/vst/vsttypes.h"

namespace suzumushi {
//------------------------------------------------------------------------
static const Steinberg::FUID kVST3DumpProcessorUID (0x49C17E02, 0x030F5F49, 0xB2BF4403, 0x7E01A9DB);
static const Steinberg::FUID kVST3DumpControllerUID (0x4C905CAC, 0xCCD75136, 0x8EE96FCA, 0x643304F0);

#define VST3DumpVST3Category "Fx|Instrument"

//------------------------------------------------------------------------
} // namespace suzumushi
