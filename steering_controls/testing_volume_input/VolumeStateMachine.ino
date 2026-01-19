#include "VolumeState.h"
#include "VolumeButtonState.h"

/* Each state's code */
void volumeStateMachineIDLE(int, bool, int, VolumeButtonState&);
void volumeStateMachinePRESSED(int, bool, int, VolumeButtonState&);
void volumeStateMachineHELD(int, bool, int, VolumeButtonState&);

void updateStateMachine(int, bool, VolumeButtonState&);

int volumeShortPressDuration = 1000;

/* Machine updates volume based on state */
void updateVolumeStateMachine(int pressed, bool isUpButton, VolumeButtonState& button) {
	unsigned long now = millis();
	switch (button.state) {
		case VolumeState::IDLE:
			volumeStateMachineIDLE(pressed, isUpButton, now, button);
			break;
		case VolumeState::PRESSED:
			volumeStateMachinePRESSED(pressed, isUpButton, now, button);
			break;
		case VolumeState::HELD:
			volumeStateMachineHELD(pressed, isUpButton, now, button);
			break;
		default:
			Serial.println("GETTING TO DEFAULT STATE ON VOLUME STATE MACHINE CHECK YOUR CODE");
			break;
	}
}

/* Detects a button press and moves on to pressed */
void volumeStateMachineIDLE(int pressed, bool isUpButton, unsigned long now, VolumeButtonState& button) {
	if (pressed) {
			// Serial.println("IDLE");
			button.state = VolumeState::PRESSED;
			button.pressStart = now;
			button.lastRepeat = now;
	}
}

/* Detects short presses, or moves to wait for double */
void volumeStateMachinePRESSED(int pressed, bool isUpButton, unsigned long now, VolumeButtonState& button) {
	// Serial.println("PRESSED");
	if (!pressed) {
		unsigned long duration = now - button.pressStart;

		/* If we immediately stop pressing within a given duration, it's a short press */
		if (duration < volumeShortPressDuration) {
			if (isUpButton) { handleVolumeUpButtonShortPress(); }
			else { handleVolumeDownButtonShortPress(); }
			button.state = VolumeState::IDLE;
		}
		button.state = VolumeState::IDLE;
	}
	else { // if we detect holding
		unsigned long duration = now - button.pressStart;

		/* detects holding button for more than 1 second */
		if (duration > 1000) {
			button.state = VolumeState::HELD;
		}
	}
}

/* Executes HELD state code and just moves back to idle */
void volumeStateMachineHELD(int pressed, bool isUpButton, unsigned long now, VolumeButtonState& button) {
	// Serial.println("HELD");
	if (isUpButton) { handleVolumeUpButtonHeld(); }
	else { handleVolumeDownButtonHeld(); }

	/* Always just move back to idle, should give way for potentially multiple held presses */
	if (!pressed) {
		button.state = VolumeState::IDLE;
	}
	else {
		button.state = VolumeState::PRESSED;
	}
}
