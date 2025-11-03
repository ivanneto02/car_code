arduino-cli compile --fqbn arduino:avr:uno ./testing_ttl_to_lin_bus_converter.ino
arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:avr:uno ./testing_ttl_to_lin_bus_converter.ino --verbose
arduino-cli monitor -p /dev/ttyACM0 -b arduino:avr:uno
