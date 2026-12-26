# Fill in your own values here. Never share this file or upload it to GitHub.
# (Do not rename it to secrets.py: Python has its own module with that name.)

BROKER = "YOUR_BROKER_ADDRESS"        # IP address or name of your Mosquitto broker
PORT = 1883                           # plain MQTT, for your home network only

USERNAME = "YOUR_MQTT_USER"           # from the password file you made in Section 6
PASSWORD = "YOUR_MQTT_PASSWORD"

TOPIC_LED = "/afzal-home/room/led"                  # commands: On or Off
TOPIC_LED_STATE = "/afzal-home/room/led/state"      # what the LED really does
TOPIC_TEMPERATURE = "/afzal-home/room/temperature"  # readings from Project 1
