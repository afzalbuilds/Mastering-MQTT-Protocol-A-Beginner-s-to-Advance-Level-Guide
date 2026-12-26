# Runs on the Raspberry Pi. Switches the LED when a command arrives by MQTT.
# Needs paho-mqtt 2.x and gpiozero, see README.md. Wiring: see blink.py.

import paho.mqtt.client as mqtt
from gpiozero import LED

from settings import BROKER, PORT, USERNAME, PASSWORD, TOPIC_LED, TOPIC_LED_STATE

led = LED(18)       # GPIO 18 = physical pin 12


def report_state(client):
    state = "On" if led.is_lit else "Off"
    client.publish(TOPIC_LED_STATE, state, qos=1, retain=True)


def on_connect(client, userdata, flags, reason_code, properties):
    if reason_code.is_failure:
        print("The broker refused the connection:", reason_code)
        return
    print("Connected, waiting for commands")
    client.subscribe(TOPIC_LED, qos=1)      # here, so it is renewed after every reconnect
    report_state(client)


def on_message(client, userdata, message):
    command = message.payload.decode("utf-8", errors="replace")
    print("Message received:", command)
    if command == "On":
        led.on()
    elif command == "Off":
        led.off()
    else:
        print("Unknown command, the LED stays as it is")
    report_state(client)


client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2)
client.on_connect = on_connect
client.on_message = on_message

client.username_pw_set(USERNAME, PASSWORD)      # delete this line if your broker has no login
client.will_set(TOPIC_LED_STATE, "Offline", qos=1, retain=True)     # sent by the broker if this program disappears

client.connect(BROKER, PORT, keepalive=60)
client.loop_forever()                           # reconnects by itself. Stop with Ctrl+C.
