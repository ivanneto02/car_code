#ifndef __VOLUME_BUTTON_STATE_H__
#define __VOLUME_BUTTON_STATE_H__

#include "VolumeState.h"

struct VolumeButtonState {
    VolumeState state = VolumeState::IDLE;
    unsigned long pressStart = 0;
    unsigned long lastRepeat = 0;
};

#endif
