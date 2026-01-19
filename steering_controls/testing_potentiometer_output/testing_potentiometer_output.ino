// track of variables to write and read
const uint8_t UD = 8; // 	D8  --> up down
const uint8_t INC = 9; // D9  --> Increment
const uint8_t CS = 10; // D10 --> chip state

const uint8_t RW = A0; // A0 --> digital wiper arm, reads resistance

const long double MAX_RESISTANCE = 100000.0;

bool goingUp;
int position;

void setup() {

	// Setup digital inputs
	pinMode(UD, OUTPUT); // U/D
	pinMode(INC, OUTPUT); // INC
	pinMode(CS, OUTPUT); // CS

	// default CS, UD, INC states
	digitalWrite(CS, HIGH);
	digitalWrite(UD, HIGH);
	digitalWrite(INC, HIGH);

	// set wiper to lowest position
	for (int i = 0; i < 100; i++) {
		moveWiperArm(false); // move down
		delay(2);
	}

	goingUp = true; // whether UD is set to HIGH or LOW
	position = 0; // wiper position (0 - 99)

	delay(1000);

	// setup serial for looking at output
	Serial.begin(9600);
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
}

void loop() {

	// moving up or down
	moveWiperArm(goingUp);

	// add or remove to and from position
	if (goingUp) { position++; }
	else { position--; }

	if (position >= 99) { goingUp = false; }
	if (position <= 0 ) { goingUp = true; }
	
	int analogReading = analogRead(RW);
	float voltage = (analogReading / 1023.0) * 5.0; // 5V, 1023 max
	double rHigh = (position / 99.0) * MAX_RESISTANCE;
	double rLow = MAX_RESISTANCE - rLow;

	Serial.print("Position: ");
	Serial.print(position);
	Serial.print(" | Voltage: ");
	Serial.print(voltage, 2);
	Serial.print(" | RL-RW: ");
	Serial.print(rLow, 2);
	Serial.print(" | RH-RW: ");
	Serial.print(rHigh, 2);
	Serial.print(" | analogRead: ");
	Serial.println(analogReading, 2);

	// small delay between updates
	delay(1000);
}
