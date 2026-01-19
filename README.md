
# Commands to connect COM device to WSL

1. List devices

`usbipd list`

2. Share if not already shared

`usbipd bind --busid <BUSID>`

3. Attach to WSL

`usbipd wsl attach --busid=<BUSID>`

# Commands to compile/send Arduino code

1. Upload

`arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:avr:uno <sketch_folder>`
