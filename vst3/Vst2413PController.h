#pragma once

#include "public.sdk/source/vst/vsteditcontroller.h"
#include "pluginterfaces/vst/ivstmidicontrollers.h"
#include "vstgui/plugin-bindings/vst3editor.h"

namespace Steinberg::Vst {
class Vst2413PController final : public EditControllerEx1, public IMidiMapping {
public:
    static FUnknown* createInstance (void*) { return static_cast<IEditController*> (new Vst2413PController); }
    tresult PLUGIN_API initialize (FUnknown* context) SMTG_OVERRIDE;
    tresult PLUGIN_API setComponentState (IBStream* state) SMTG_OVERRIDE;
    tresult PLUGIN_API getParamStringByValue (ParamID tag, ParamValue value,
                                               String128 string) SMTG_OVERRIDE;
    tresult PLUGIN_API getParamValueByString (ParamID tag, TChar* string,
                                               ParamValue& value) SMTG_OVERRIDE;
    IPlugView* PLUGIN_API createView (const char* name) SMTG_OVERRIDE;
    // Routes MIDI program changes to the program list.
    tresult PLUGIN_API getUnitByBus (MediaType type, BusDirection dir, int32 busIndex, int32 channel,
                                     UnitID& unitId) SMTG_OVERRIDE;
    tresult PLUGIN_API getMidiControllerAssignment (int32 busIndex, int16 channel,
                                                    CtrlNumber midiControllerNumber,
                                                    ParamID& id) SMTG_OVERRIDE;

    OBJ_METHODS (Vst2413PController, EditControllerEx1)
    DEFINE_INTERFACES
        DEF_INTERFACE (IMidiMapping)
    END_DEFINE_INTERFACES (EditControllerEx1)
    REFCOUNT_METHODS (EditControllerEx1)
};
}
