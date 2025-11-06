#ifndef __VOLUME_STATE_H__
#define __VOLUME_STATE_H__

/*
Idle state is waiting
pressed detects when a single press has been made, moves on to wait for double
held detects when we are holding the button
wait for double either detects a double press, or moves on to held
*/
enum class VolumeState {
    IDLE,
    PRESSED,
    HELD,
};

#endif
