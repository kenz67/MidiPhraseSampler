#ifndef STATE_LED_H
#define STATE_LED_H

#include <FastLED.h>
#include "LooperStates.h"

namespace StateLedColors {

inline CRGB forState(LooperStates state) {
    switch (state) {
    case LooperStates::Recording:
        return CRGB::Red;
    case LooperStates::Playing:
    case LooperStates::Paused:
        return CRGB::Green;
    case LooperStates::Empty:
    default:
        return CRGB::Black;
    }
}

}

namespace StateLed {
    void showState(CRGB& led, LooperStates state, bool on = true);
}

#endif
