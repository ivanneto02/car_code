#include "VolumeState.h"
#include "VolumeButtonState.h"
#include "SeekState.h"
#include "SeekButtonState.h"
#include "PotentiometerControl.h"

// Setup function prototypes
int readVolumeUpButton();
int readVolumeDownButton();
int readSeekUpButton();
int readSeekDownButton();
void handleVolumeUpButtonPressed();
void handleVolumeDownButtonPressed();
void handleSeekUpButtonPressed();
void handleSeekDownButtonPressed();

VolumeButtonState volumeUpState;
VolumeButtonState volumeDownState;
SeekButtonState seekUpState;
SeekButtonState seekDownState;

void setup() {
	// simulated volume buttons
	pinMode(2, INPUT_PULLUP);
	pinMode(3, INPUT_PULLUP);
	pinMode(4, INPUT_PULLUP);
	pinMode(5, INPUT_PULLUP);
	pinMode(LED_BUILTIN, OUTPUT);
	Serial.begin(9600);

	// set resistances[8] variable
	setResistances();

	// TODO: maybe setup VolumeStateMachine here?
}

void loop() {

	/* Setup button variables */
	int volumeUpPressed = readVolumeUpButton();
	int volumeDownPressed = readVolumeDownButton();
	int seekUpPressed = readSeekUpButton();
	int seekDownPressed = readSeekDownButton();

	// Serial.println(volumeUpPressed);

	// int seekUpPressed = readSeekUpButton();
	// int seekDownPressed = readSeekDownButton();

	// TODO: put state machine updating here
	updateVolumeStateMachine(volumeUpPressed, true, volumeUpState);
	updateVolumeStateMachine(volumeDownPressed, false, volumeDownState);

	updateSeekStateMachine(seekUpPressed, true, seekUpState);
	updateSeekStateMachine(seekDownPressed, false, seekDownState);

	delay(100);
}

int readVolumeUpButton() {
	return digitalRead(2) == LOW;
}

int readVolumeDownButton() {
	return digitalRead(3) == LOW;
}

int readSeekUpButton() {
	return digitalRead(4) == LOW;
}

int readSeekDownButton() {
	return digitalRead(5) == LOW;
}

