# A virtual sensor: sends temperature and humidity like the board of Project 1, but needs no hardware.
# It uses the command mosquitto_pub that you already know, so there is nothing to install.
#
#   python3 virtual_sensor.py          a normal room, warm in the afternoon and cool in the night
#   python3 virtual_sensor.py --hot    more than 30 degrees, to test the warning
#
# Stop it with Ctrl+C.

import json
import math
import random
import shutil
import subprocess
import sys
import time

from settings import BROKER, PORT, USERNAME, PASSWORD, TOPIC

SEND_EVERY = 5                      # seconds
HOT = "--hot" in sys.argv

PROGRAM = shutil.which("mosquitto_pub") or shutil.which("mosquitto_pub", path=r"C:\Program Files\mosquitto")
if PROGRAM is None:
    sys.exit("mosquitto_pub was not found. Install Mosquitto first, see Section 2.")


def room_now(drift):
    """The room is warmest at 3 in the afternoon and coolest at 3 in the night."""
    now = time.localtime()
    hour = now.tm_hour + now.tm_min / 60 + now.tm_sec / 3600
    day = math.cos((hour - 15) / 24 * 2 * math.pi)          # 1 at 15:00, -1 at 03:00
    temperature = 22.5 + 2.5 * day + drift + (12 if HOT else 0)
    humidity = 48 - 6 * day - 2 * drift
    return round(temperature + random.gauss(0, 0.05), 1), round(humidity + random.gauss(0, 0.2), 1)


def publish(message):
    """The same command as in the terminal. Returns True when the broker has the message."""
    result = subprocess.run([PROGRAM, "-h", BROKER, "-p", str(PORT), "-u", USERNAME, "-P", PASSWORD,
                             "-t", TOPIC, "-q", "1", "-m", message])
    return result.returncode == 0


print("Sending to", TOPIC, "- stop with Ctrl+C")
drift = 0.0
try:
    while True:
        drift = max(-1.0, min(1.0, drift * 0.995 + random.gauss(0, 0.03)))    # small slow changes, like an open door
        temperature, humidity = room_now(drift)
        message = json.dumps({"Temp": temperature, "Hum": humidity})
        print(message if publish(message) else "Not sent. Is the broker running, and is the password right?")
        time.sleep(SEND_EVERY)
except KeyboardInterrupt:
    print("Stopped")
