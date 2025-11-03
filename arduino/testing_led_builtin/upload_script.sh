arduino-cli compile --fqbn arduino:avr:uno testing_led_builtin.ino
arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:avr:uno testing_led_builtin.ino --verbose
