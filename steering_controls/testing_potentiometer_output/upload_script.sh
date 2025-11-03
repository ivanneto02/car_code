arduino-cli compile --fqbn arduino:avr:uno ./testing_potentiometer_output.ino
arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:avr:uno ./testing_potentiometer_output.ino --verbose
arduino-cli monitor -p /dev/ttyACM0 -b arduino:avr:uno
