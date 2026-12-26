# Machine to machine: reads the temperature of Project 1 and switches the LED by itself.
# Runs anywhere, for example on the Raspberry Pi in a second terminal next to mqtt_sub.py.

import json
import paho.mqtt.client as mqtt

from settings import BROKER, PORT, USERNAME, PASSWORD, TOPIC_LED, TOPIC_TEMPERATURE

ON_AT = 30          # degrees Celsius: at 30 or more the LED goes on
OFF_AT = 29         # at 29 or less it goes off. In between nothing changes.

last_command = None


def on_connect(client, userdata, flags, reason_code, properties):
    if reason_code.is_failure:
        print("The broker refused the connection:", reason_code)
        return
    print("Connected, waiting for readings")
    client.subscribe(TOPIC_TEMPERATURE, qos=1)


def on_message(client, userdata, message):
    global last_command
    if message.retain:
        return                      # the broker's stored reading may be days old, wait for a new one

    try:
        reading = json.loads(message.payload)
        temperature = float(reading["Temp"])
    except (ValueError, KeyError, TypeError):
        print("Not a reading:", message.payload)
        return

    command = last_command
    if temperature >= ON_AT:
        command = "On"
    elif temperature <= OFF_AT:
        command = "Off"

    print("Temperature:", temperature, "LED:", command)
    if command != last_command:     # send only when something changes
        client.publish(TOPIC_LED, command, qos=1)
        last_command = command


client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2)
client.on_connect = on_connect
client.on_message = on_message

client.username_pw_set(USERNAME, PASSWORD)      # delete this line if your broker has no login
client.connect(BROKER, PORT, keepalive=60)
client.loop_forever()
