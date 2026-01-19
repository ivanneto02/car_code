#include "SeekState.h"
#include "SeekButtonState.h"

/* Each state's code */
void seekStateMachineIDLE(int, bool, int, SeekButtonState&);
void seekStateMachinePRESSED(int, bool, int, SeekButtonState&);
void seekStateMachineHELD(int, bool, int, SeekButtonState&);

void updateStateMachine(int, bool, SeekButtonState&);

int seekShortPressDuration = 1000;

/* Machine updates seek based on state */
void updateSeekStateMachine(int pressed, bool isUpButton, SeekButtonState& button) {
	unsigned long now = millis();
	switch (button.state) {
		case SeekState::IDLE:
			seekStateMachineIDLE(pressed, isUpButton, now, button);
			break;
		case SeekState::PRESSED:
			seekStateMachinePRESSED(pressed, isUpButton, now, button);
			break;
		case SeekState::HELD:
			seekStateMachineHELD(pressed, isUpButton, now, button);
			break;
		default:
			Serial.println("GETTING TO DEFAULT STATE ON seek STATE MACHINE CHECK YOUR CODE");
			break;
	}
}

/* Detects a button press and moves on to pressed */
void seekStateMachineIDLE(int pressed, bool isUpButton, unsigned long now, SeekButtonState& button) {
	if (pressed) {
			// Serial.println("IDLE");
			button.state = SeekState::PRESSED;
			button.pressStart = now;
			button.lastRepeat = now;
	}
}

/* Detects short presses, or moves to wait for double */
void seekStateMachinePRESSED(int pressed, bool isUpButton, unsigned long now, SeekButtonState& button) {
	// Serial.println("PRESSED");
	if (!pressed) {
		unsigned long duration = now - button.pressStart;

		/* If we immediately stop pressing within a given duration, it's a short press */
		if (duration < seekShortPressDuration) {
			if (isUpButton) { handleSeekUpButtonShortPress(); }
			else { handleSeekDownButtonShortPress(); }
			button.state = SeekState::IDLE;
		}
		button.state = SeekState::IDLE;
	}
	else { // if we detect holding
		unsigned long duration = now - button.pressStart;

		/* detects holding button for more than 1 second */
		if (duration > 1000) {
			button.state = SeekState::HELD;
		}
	}
}

/* Executes HELD state code and just moves back to idle */
void seekStateMachineHELD(int pressed, bool isUpButton, unsigned long now, SeekButtonState& button) {
	// Serial.println("HELD");
	if (isUpButton) { handleSeekUpButtonHeld(); }
	else { handleSeekDownButtonHeld(); }

	/* Always just move back to idle, should give way for potentially multiple held presses */
	if (!pressed) {
		button.state = SeekState::IDLE;
	}
	else {
		button.state = SeekState::PRESSED;
	}
}
