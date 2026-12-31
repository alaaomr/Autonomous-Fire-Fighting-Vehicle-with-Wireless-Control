# Automatic Fire Fighting Robot

A small robot car that detects a flame with IR sensors and turns on a water pump by itself. A person can also drive it over WiFi, to bring it close to a fire without going near it.

Built by a team of three in 12 weeks for the ECE 321 Project-Based Learning course at E-JUST (May 2025).

![Wiring of the robot: Arduino Uno, ESP8266, L298N motor driver, relay, flame sensors and DHT11](images/wiring.png)

## The problem

Fires in warehouses, factories and damaged buildings put firefighters at risk of extreme heat, toxic smoke and collapse. Traditional firefighting still needs people to walk into these places. A robot that goes in first can keep them further away.

## How it works

The robot has two parts that work separately.

### 1. Fire detection and pump (Arduino Uno)

This part needs no network and no operator.

1. **Detect:** three IR flame sensors (front, left and right) are read every 2 seconds.
2. **Decide:** if any sensor reads below the threshold (500), the Arduino treats it as a flame.
3. **Suppress:** a relay turns on the water pump, and it stays on until the flame is gone.
4. **Monitor:** a DHT11 sensor measures temperature and humidity, and the readings are printed over serial.

Code: [`arduino/fire_detector`](arduino/fire_detector/fire_detector.ino)

### 2. Driving over WiFi (ESP8266)

The robot doesn't find its own way, so a person drives it from a phone. The ESP8266 receives the commands and controls the motors through an L298N driver. If it can't join a WiFi network, it creates its own.

![Phone app with the driving buttons](images/remote-app.png)

| Command | Action |
|---|---|
| `F` `B` `L` `R` | forward, backward, left, right |
| `G` `I` `H` `J` | forward left, forward right, backward left, backward right |
| `S` | stop |
| `V` | horn |
| `W` / `w` | light on / off |
| `0` to `9`, `q` | speed, from slow to full |

Commands are sent as `http://<robot address>/?State=F`.

Code: [`esp8266/wifi_remote`](esp8266/wifi_remote/wifi_remote.ino)

### Dashboard prototype

[`dashboard/index.html`](dashboard/index.html) is a design for a monitoring page. It runs on simulated values and isn't connected to the robot yet. Download it and open it in a browser to try it.

## Components

| Component | Role |
|---|---|
| Arduino Uno | reads the sensors and controls the pump |
| ESP8266 NodeMCU | WiFi and driving |
| 3 IR flame sensors (760 to 1100 nm) | detect a flame about 1 to 2 m away |
| Relay and submersible pump | spray the water |
| L298N driver and DC motors | move the car |
| DHT11 | temperature and humidity |

## Run it

1. Wire the parts as in the diagram above.
2. In the Arduino IDE, install the **DHT sensor library** and the **ESP8266 board package**.
3. Upload `fire_detector.ino` to the Arduino Uno.
4. Put your WiFi name and password in `wifi_remote.ino`, then upload it to the NodeMCU.
5. Set `threshold` for your own sensors and room light before testing with a real flame.

## Limits and next steps

- The pump works automatically, but the driving is manual.
- The pump starts for a flame on any side. It doesn't aim at it.
- The dashboard still has to be connected to the real sensors.

## Inspiration

We were inspired by Japan's work on robots for disaster response: the Tokyo Fire Department's robots, FRIGO-M, Toshiba's quadruped robot and Panasonic's hose-laying robot. Ours is a small, low-cost prototype of the same idea.

## Documents

- [Full report](docs/Full%20Report.pdf)
- [Final presentation](docs/Final%20Presentation.pptx)

## Team

Alaa Hamed, Hagar Emadeldin Emara and Rawan Mansour Abdelrahman

Supervised by Prof. Adel Bedair and Dr. Moataz Abdelwahab
