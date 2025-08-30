avr-gcc -g -Os -mmcu=atmega328p -DF_CPU=16000000UL -c main.c -o bin/main.o
avr-gcc -g -mmcu=atmega328p -o bin/main.elf bin/main.o
@rem avr-objdump -h -S bin/demo.elf
avr-objcopy -j .text -j .data -O ihex bin/main.elf bin/main.hex
avrdude -c arduino -P COM3 -b 57600 -p atmega328p -D -U flash:w:bin/main.hex:i
