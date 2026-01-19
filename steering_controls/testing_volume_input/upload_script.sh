arduino-cli compile --fqbn arduino:avr:uno ./testing_volume_input.ino
arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:avr:uno ./testing_volume_input.ino --verbose
arduino-cli monitor -p /dev/ttyACM0 -b arduino:avr:uno
