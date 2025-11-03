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

// TODO: for now they will just print to the console
void handleVolumeUpButtonShortPress() {
	Serial.println("VOLUME | UP | SHORT PRESS");
}

void handleVolumeUpButtonDoublePress() {
	Serial.println("VOLUME | UP | DOUBLE PRESS");
}

void handleVolumeUpButtonHeld() {
	Serial.println("VOLUME | UP | HELD");
}

void handleVolumeDownButtonShortPress() {
	Serial.println("VOLUME | DOWN | SHORT PRESS");
}

void handleVolumeDownButtonDoublePress() {
	Serial.println("VOLUME | DOWN | DOUBLE PRESS");
}

void handleVolumeDownButtonHeld() {
	Serial.println("VOLUME | DOWN | HELD");
}

void handleSeekUpButtonShortPress() {
	Serial.println("SEEK | UP | SHORT PRESS");
}

void handleSeekUpButtonDoublePress() {
	Serial.println("SEEK | UP | DOUBLE PRESS");
}

void handleSeekUpButtonHeld() {
	Serial.println("SEEK | UP | HELD");
}

void handleSeekDownButtonShortPress() {
	Serial.println("SEEK | DOWN | SHORT PRESS");
}

void handleSeekDownButtonDoublePress() {
	Serial.println("SEEK | DOWN | DOUBLE PRESS");
}

void handleSeekDownButtonHeld() {
	Serial.println("SEEK | DOWN | HELD");
}

