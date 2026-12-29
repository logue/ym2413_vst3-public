#pragma once

#include "public.sdk/source/vst/vsteditcontroller.h"
#include "pluginterfaces/vst/ivstmidicontrollers.h"
#include "vstgui/plugin-bindings/vst3editor.h"

namespace Steinberg::Vst {
class Vst2413RController final : public EditController, public IMidiMapping {
public:
    static FUnknown* createInstance (void*) { return static_cast<IEditController*> (new Vst2413RController); }
    tresult PLUGIN_API initialize (FUnknown* context) SMTG_OVERRIDE;
    tresult PLUGIN_API setComponentState (IBStream*) SMTG_OVERRIDE { return kResultOk; }
    IPlugView* PLUGIN_API createView (const char* name) SMTG_OVERRIDE;
    tresult PLUGIN_API getMidiControllerAssignment (int32 busIndex, int16 channel,
                                                    CtrlNumber midiControllerNumber,
                                                    ParamID& id) SMTG_OVERRIDE;

    OBJ_METHODS (Vst2413RController, EditController)
    DEFINE_INTERFACES
        DEF_INTERFACE (IMidiMapping)
    END_DEFINE_INTERFACES (EditController)
    REFCOUNT_METHODS (EditController)
};
}
