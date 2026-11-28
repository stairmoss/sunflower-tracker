FQBN ?= arduino:avr:uno
PORT ?= /dev/ttyACM0
BAUD ?= 9600

.PHONY: boards compile upload monitor

boards:
	arduino-cli board list

compile:
	arduino-cli compile --fqbn $(FQBN) .

upload: compile
	arduino-cli upload -p $(PORT) --fqbn $(FQBN) .

monitor:
	arduino-cli monitor -p $(PORT) --config baudrate=$(BAUD)
