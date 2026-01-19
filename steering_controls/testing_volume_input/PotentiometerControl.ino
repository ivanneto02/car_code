#include "PotentiometerControl.h"

// TODO: press functions, potentiometer takes care of head unit
void handleVolumeUpButtonShortPress();
void handleVolumeUpButtonHeld();
void handleVolumeUpButtonDoublePress();
void handleVolumeDownButtonShortPress();
void handleVolumeDownButtonHeld();
void handleVolumeDownButtonDoublePress();

void handleSeekUpButtonShortPress();
void handleSeekUpButtonHeld();
void handleSeekUpButtonDoublePress();
void handleSeekDownButtonHeld();
void handleSeekDownButtonShortPress();
void handleSeekDownButtonDoublePress();

// track of variables to write and read
const uint8_t UD = 8; // 	D8  --> up down
const uint8_t INC = 9; // D9  --> Increment
const uint8_t CS = 10; // D10 --> chip state
const uint8_t RW = A0; // A0 --> digital wiper arm, reads resistance
const long double MAX_RESISTANCE = 100000.0; // TODO: change if using different digiPot

const int RESISTANCE_COUNT = 8;
const int RESISTANCE_TOLERANCE = 1500; // for checking if we are at the right resistance
const int HIGHER_RESISTANCE_TOLERANCE = 3500; // in case lower resistance tolerance fails

enum {
	VOLUME_UP_SHORT_PRESS,
	VOLUME_UP_HELD,
	VOLUME_DOWN_SHORT_PRESS,
	VOLUME_DOWN_HELD,
	SEEK_UP_SHORT_PRESS,
	SEEK_UP_HELD,
	SEEK_DOWN_SHORT_PRESS,
	SEEK_DOWN_HELD,
};

void resetDigiPotPosition() {
	// set wiper to lowest position
	for (int i = 0; i < 100; i++) {
		moveWiperArm(false); // move down
	}
}

void setResistances() {
	// set resistance values
	for (int i = 0; i < RESISTANCE_COUNT; i++) {
		// separate into 1 out of RESISTANCE_COUNT different resistances
		resistances[i] = ( (i*1.0)/ RESISTANCE_COUNT ) * MAX_RESISTANCE;
	}

	for (int i = 0; i < RESISTANCE_COUNT; i++) {
		// separate into 1 out of RESISTANCE_COUNT different resistances
		Serial.print(resistances[i], 2);
		Serial.print(" ");
	}
	Serial.println();
}

/* Moves wiper arm once in the current direction, flips if needed */
void moveWiperArm(bool up) {
	if (up) { digitalWrite(UD, HIGH); }
	else { digitalWrite(UD, LOW); }

	digitalWrite(CS, LOW); // unlock arm
	delayMicroseconds(5); // small wait for CS to be fully LOW

	// single increase or decrease of RW
	digitalWrite(INC, LOW);
	delayMicroseconds(5); // needs to detect clean edge
	digitalWrite(INC, HIGH);
	delayMicroseconds(5); // another small wait before locking

	digitalWrite(CS, HIGH); // lock arm
	delay(2);
}

/* Finds and sets correct digiPot wiper position, returns resistance */
double findOutputResistance(int target) {

	// set how many steps we need to take
	int steps = (int)(( target/8.0) * 100);
	double resistance = 0;

	// assume starting position, we start at 0, because
	// we always reset digiPot on every button press
	for (int position = 0; position < steps; position++) {
		moveWiperArm(true); // moving up once
	}

	return ( steps / 100.0 ) * MAX_RESISTANCE;
}

// TODO: for now they will just print to the console
void handleVolumeUpButtonShortPress() {
	resetDigiPotPosition();
	double res = findOutputResistance(VOLUME_UP_SHORT_PRESS);
	Serial.print("VOLUME | UP | SHORT PRESS | ");
	Serial.println(res, 2); // eventually instead of printing we'll output to the head unit somehow
}

// unused
void handleVolumeUpButtonDoublePress() {
	Serial.println("VOLUME | UP | DOUBLE PRESS");
}

void handleVolumeUpButtonHeld() {
	resetDigiPotPosition();
	double res = findOutputResistance(VOLUME_UP_HELD);
	Serial.print("VOLUME | UP | HELD | ");
	Serial.println(res, 2); // eventually instead of printing we'll output to the head unit somehow
}

void handleVolumeDownButtonShortPress() {
	resetDigiPotPosition();
	double res = findOutputResistance(VOLUME_DOWN_SHORT_PRESS);
	Serial.print("VOLUME | DOWN | SHORT PRESS | ");
	Serial.println(res, 2); // eventually instead of printing we'll output to the head unit somehow
}

// unused
void handleVolumeDownButtonDoublePress() {
	Serial.println("VOLUME | DOWN | DOUBLE PRESS");
}

void handleVolumeDownButtonHeld() {
	resetDigiPotPosition();
	double res = findOutputResistance(VOLUME_DOWN_HELD);
	Serial.print("VOLUME | DOWN | HELD | ");
	Serial.println(res, 2); // eventually instead of printing we'll output to the head unit somehow
}

void handleSeekUpButtonShortPress() {
	resetDigiPotPosition();
	double res = findOutputResistance(SEEK_UP_SHORT_PRESS);
	Serial.print("SEEK | UP | SHORT PRESS | ");
	Serial.println(res, 2); // eventually instead of printing we'll output to the head unit somehow
}

// unused
void handleSeekUpButtonDoublePress() {
	Serial.println("SEEK | UP | DOUBLE PRESS");
}

void handleSeekUpButtonHeld() {
	resetDigiPotPosition();
	double res = findOutputResistance(SEEK_UP_HELD);
	Serial.print("SEEK | UP | HELD | ");
	Serial.println(res, 2); // eventually instead of printing we'll output to the head unit somehow
}

// unused
void handleSeekDownButtonShortPress() {
	resetDigiPotPosition();
	double res = findOutputResistance(SEEK_DOWN_SHORT_PRESS);
	Serial.print("SEEK | DOWN | SHORT PRESS | ");
	Serial.println(res, 2); // eventually instead of printing we'll output to the head unit somehow
}

// unused
void handleSeekDownButtonDoublePress() {
	Serial.println("SEEK | DOWN | DOUBLE PRESS");
}

void handleSeekDownButtonHeld() {
	resetDigiPotPosition();
	double res = findOutputResistance(SEEK_DOWN_HELD);
	Serial.print("SEEK | DOWN | HELD | ");
	Serial.println(res, 2); // eventually instead of printing we'll output to the head unit somehow
}

