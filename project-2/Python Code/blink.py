# Blink an LED: one second on, one second off. Stop with Ctrl+C.
#
# Wiring: GPIO 18 (physical pin 12) -> 330 ohm resistor -> long leg of the LED
#         short leg of the LED      -> ground (physical pin 6)

from time import sleep
from gpiozero import LED

led = LED(18)       # the GPIO number, not the position on the header

while True:
    led.on()        # 3.3 volts on the pin
    sleep(1)
    led.off()       # 0 volts
    sleep(1)
