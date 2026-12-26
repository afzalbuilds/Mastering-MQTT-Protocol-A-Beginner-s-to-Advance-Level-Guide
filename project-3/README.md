# Project 3: store and show your sensor data

```
sensor  ->  Mosquitto  ->  Node-RED  ->  InfluxDB  ->  Grafana
```

You need Docker Desktop (Windows, Mac) or Docker with the Compose plugin (Linux), Python 3, and the `mosquitto_pub` command from Section 2. You don't need a board.

| File | What it is |
|---|---|
| `compose.yaml` | Starts the four programs |
| `.env.example` | The passwords. Copy it to `.env` and write your own ones |
| `mosquitto/mosquitto.conf` | Settings of the broker |
| `sensor/virtual_sensor.py` | Sends values like the board of Project 1 |
| `sensor/settings.py` | Broker address, user and password for the virtual sensor |
| `node-red/flow.json` | The finished flow, to import |
| `grafana/dashboard.json` | The finished dashboard, to import |

## Start

1. Copy `.env.example` to `.env` and write your own passwords. Letters and digits only. On a Mac, the Finder hides files that begin with a dot: press Command + Shift + . to see them, or type `open -e .env` in the terminal.
2. `docker compose up -d --build`. The first start downloads about 830 MB and needs about 3.4 GB on your disk.
3. Write the same user and password into `sensor/settings.py`, then start `python3 virtual_sensor.py` in the folder `sensor` (on Windows `python virtual_sensor.py`). With `--hot`, the room is always warmer than 30 degrees, to test the warning.

| Program | Address | Login |
|---|---|---|
| Node-RED | http://localhost:1880 | none, only this computer can open it |
| InfluxDB | http://localhost:8086 | `INFLUXDB_USER` and `INFLUXDB_PASSWORD` |
| Grafana | http://localhost:3000 | `GRAFANA_USER` and `GRAFANA_PASSWORD` |
| Broker | port 1884 | `MQTT_USER` and `MQTT_PASSWORD` |

Port 1883 stays free for your own Mosquitto.

At the first start, Node-RED asks about update notifications and offers a tour. You can close both. The white box with a warning about a volume is not a problem here, because `compose.yaml` already uses volumes. You can delete it.

## Import the finished flow

If you already built your own flow, delete it first. Otherwise both run, and every value is saved twice.

In Node-RED: menu, Import, choose `node-red/flow.json`. Passwords are never inside this file. So open the block "Room", then the broker, and write the user and password. Open the block "Save", then the server, and paste `INFLUXDB_TOKEN`. Then press Deploy.

Inside Docker, the programs find each other by name. So the broker is `broker` with port 1883, and the database is `http://influxdb:8086`, not `localhost`.

## Import the finished dashboard

In Grafana, add a data source first: InfluxDB, query language Flux, URL `http://influxdb:8086`, organization `home`, your token, default bucket `sensors`. Then import `grafana/dashboard.json` and choose this data source.

## Use your real board

Change the broker address to your computer, the port to 1884, and the user and password to the ones from `.env`. The topic stays the same. This broker has no TLS, so use it in your home network only.

## Stop

- `docker compose down` stops everything. Your values stay.
- `docker compose down -v` also deletes all stored values.

## When something does not work

- **`port is already allocated`:** another program uses this port. Change the first number in `compose.yaml`, for example `"1885:1883"`.
- **The sensor says `Not sent`:** compare user and password in `.env` and `sensor/settings.py`.
- **You changed a password in `.env`:** for the broker, `docker compose up -d` is enough. InfluxDB and Grafana read these values only at their first start. Change the password of Grafana on its web page. For InfluxDB, type `docker compose exec influxdb influx user password --name admin --password NEW_PASSWORD`, with the name from `INFLUXDB_USER`.
- **Node-RED shows no values:** the block "Room" must say "connected".
- **Node-RED shows `unauthorized access`:** the token in the block "Save" is wrong.
- **Node-RED shows `ECONNREFUSED`:** the address of the database is wrong. Node-RED writes `localhost` there first. It must be `http://influxdb:8086`, with version 2.0. After every change, press Deploy.
- **Grafana shows `No data`:** choose a longer time at the top, for example the last 2 days.
- **`field type conflict`:** a message had a text or true/false in place of a number. The database refuses it.
