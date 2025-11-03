#ifndef __SEEK_BUTTON_STATE_H__
#define __SEEK_BUTTON_STATE_H__

#include "SeekState.h"

struct SeekButtonState {
    SeekState state = SeekState::IDLE;
    unsigned long pressStart = 0;
    unsigned long lastRepeat = 0;
};

#endif
