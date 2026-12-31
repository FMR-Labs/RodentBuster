
#include "RodentBusterGUI.h"
#include "IControls.h"
#include "../FMR_Library/FMR_Pedal/PedalFactory.h"

#ifdef __APPLE__
  #include "mac_assets.h"
  #define LOAD_BMP(file, data, n)     pGraphics->LoadBitmap(file, data, sizeof(data), n)
#else
  #define LOAD_BMP(file, data, n)     pGraphics->LoadBitmap(file, n)
#endif

void RodentBusterGUI::Build(iplug::igraphics::IGraphics* pGraphics, float x, float y, int slot, bool displayLed)
{
	using namespace iplug::igraphics;

	const IBitmap knobBitmap = LOAD_BMP(KNOB_FN, kKnob, 101);
	const IBitmap switchBitmap = LOAD_BMP(SWITCH_FN, kSwitch, 3);
	const IBitmap footswBitmap = LOAD_BMP(FOOTSW_FN, kFootSw, 2);
	const IBitmap boitierBitmap = LOAD_BMP(BOITIER_FN, kBoitier, 1);

	const IBitmap fondBitmap = LOAD_BMP(RODENTBUSTER_FN, kRodentBuster, 1);

	auto at = [&](const IRECT& r) { return r.GetTranslated(x, y); };

	//  x /  y     
	// 42 / 81		126 / 81	210 / 81
	// 42 / 200		126 / 200	210 / 200
	//				126 / 337
	//				126 / 415

	// 49 / 129		133 / 129	217 / 129
	// 49 / 248		133 / 248	217 / 248
	//				133 / 385
	//				133 / 463

	const IRECT boitier = at(IRECT(0, 0, 266, 535));
	const IRECT ledCtrl = at(IRECT(84, 337, 182, 435));
	const IRECT faceAvant = at(IRECT(7, 48, 259, 528));

	const IRECT gainKnob = at(IRECT(0, 80, 98, 178));
	const IRECT toneKnob = at(IRECT(84, 80, 182, 178));
	const IRECT volumeKnob = at(IRECT(165, 80, 263, 178));
	const IRECT volumeLed =  at(IRECT(145, 60, 283, 198));

	const IRECT filterSwitch = at(IRECT(0, 199, 98, 297));
	const IRECT boostSwitch = at(IRECT(165, 199, 263, 297));

	const IRECT footSwitch = at(IRECT(84, 414, 182, 512));
	const IRECT inputLed = at(IRECT(64, 394, 202, 532));
	
	pGraphics->AttachControl(new IBitmapControl(boitier, boitierBitmap));
	pGraphics->AttachControl(new ILEDControl(ledCtrl, LedRouge), slot + RdBr_kCtrlLED + kNumStartLED);
	pGraphics->AttachControl(new IBitmapControl(faceAvant, fondBitmap));

	pGraphics->AttachControl(new IBKnobControl(gainKnob, knobBitmap, slot + RdBr_kGain));
	pGraphics->AttachControl(new IBKnobControl(toneKnob, knobBitmap, slot + RdBr_kTone));
	pGraphics->AttachControl(new IBKnobControl(volumeKnob, knobBitmap, slot + RdBr_kVolume));

	pGraphics->AttachControl(new IBKnobControl(filterSwitch, switchBitmap, slot + RdBr_kFilter));
	pGraphics->AttachControl(new IBKnobControl(boostSwitch, switchBitmap, slot + RdBr_kBoost));

	if( displayLed )	pGraphics->AttachControl(new ILEDControl(inputLed, LedVerte), slot + RdBr_kCtrlInputLED + kNumStartLED);
	pGraphics->AttachControl(new IBSwitchControl(footSwitch, footswBitmap, slot + RdBr_kFootSw));
}

PEDAL_FACTORY(RodentBuster, RodentBusterDSP, RodentBusterGUI)