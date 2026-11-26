# FYP – Parking Space Detection (Ultrasonic + Firebase)

A final-year project that detects whether parking spaces are **occupied or available** using ultrasonic distance sensors, sends the readings to the cloud over Wi-Fi, and shows the live status on a web dashboard.

- Demo video: https://drive.google.com/drive/folders/1lXU6MoaRs9kxEOBBFsZksH0m7dhqGD8S?usp=sharing

## Overview

Finding a free parking space wastes time. This prototype monitors three parking spots with low-cost sensors and publishes each spot's status in real time, so a driver (or an operator) can see how many spaces are free without walking the floor.

The system has three parts:

1. **Sensor node (Arduino, C++)** – measures the distance above each parking spot, decides whether it is occupied, and lights an LED for each spot.
2. **Cloud database (Firebase Realtime Database)** – receives the readings over Wi-Fi and pushes changes to every connected client.
3. **Web dashboard (HTML + JavaScript)** – subscribes to the database and shows total, occupied and available spots, plus the last update time of each spot.

## System architecture

```text
Ultrasonic sensors (3 spots)
        |
        v
Arduino UNO R4 WiFi  --Wi-Fi-->  Firebase Realtime Database  --live updates-->  Web dashboard
   (C++ sketch)                  (/Floor1/Reading1 ...)                          (Firebase JavaScript SDK)
        |
        +--> LED per spot (local indicator)
```

## How the detection works

1. For each sensor, the sketch sends a 10 µs trigger pulse and measures the echo time with `pulseIn` (30 ms timeout).
2. The echo time is converted to distance in centimetres: `distance = duration * 0.034 / 2`. If no echo is received, the distance is set to -1.
3. If the distance is greater than 0 and **15 cm or less** (`occupancyThreshold = 15`), the spot is marked **occupied**. A timeout or no echo is treated as not occupied.
4. The LED pin for that spot is set LOW when the spot is occupied and HIGH when it is available.
5. On the first pass, and whenever a spot's occupied status changes, the sketch writes to Firebase. This reduces the number of database writes.
6. The loop repeats about once per second.

## Data model

Each reading is stored under a floor and a reading number, from `/Floor1/Reading1` to `/Floor1/Reading3`:

| Field | Type | Meaning |
|---|---|---|
| `Distance` | integer | Measured distance in cm (-1 if no echo was received) |
| `Occupied` | boolean | `true` when the distance is within the threshold |
| `FloorID` | integer | Floor number (1) |
| `SpotID` | integer | Parking spot number (1 to 3) |
| `Time` | string | Time of the update from an NTP server (`pool.ntp.org`, UTC+8) |

## Pin configuration

| Spot | Trig pin | Echo pin | LED pin |
|------|----------|----------|---------|
| 1 | 7 | 8 | 11 |
| 2 | 5 | 6 | 10 |
| 3 | 3 | 4 | 9 |

## Web dashboard

The dashboard (`web/index.html`) uses the Firebase JavaScript SDK 12.6.0 and listens to the database root with `onValue`, so the page updates without a manual refresh. It:

- loops through every floor and reading in the database;
- counts total, occupied and available spots;
- shows each spot with a colour-coded status (red for occupied, green for available) and its last updated time;
- shows a database or script error message if the data cannot be loaded.

## Hardware

- Arduino UNO R4 WiFi (the sketch uses the `WiFiS3` library)
- 3 ultrasonic distance sensors (trigger and echo pins)
- 3 LEDs, one per parking spot
- Wi-Fi network with internet access

## Libraries used by the sketch

- `WiFiS3`
- `Firebase`
- `NTPClient`
- `WiFiUdp`

## Technologies

| Area | Tools |
|---|---|
| Embedded | Arduino, C++, ultrasonic sensing, Wi-Fi, NTP client |
| Cloud / API | Firebase Realtime Database |
| Web | HTML, CSS, JavaScript (Firebase JavaScript SDK) |

## Repository structure

```text
arduino/FYP_arduino/FYP_arduino.ino            Sensor sketch
arduino/FYP_arduino/arduino_secrets.h.example  Template for Wi-Fi and Firebase values
web/index.html                                 Live dashboard
web/firebase-config.example.js                 Template for the dashboard's Firebase settings
```

The Vite + React files in the repository root (`src/`, `package.json`, `vite.config.ts` and related configuration) are an unused project scaffold and are not part of the working system. `GEMINI.md` is a generic AI-assistant guideline file. This project does **not** use machine learning or computer vision; detection is based on a distance threshold from the ultrasonic sensors.

## Keeping secrets out of Git

Private values are kept in two files that are listed in `.gitignore` and never committed:

- `arduino/FYP_arduino/arduino_secrets.h` – Wi-Fi name and password, Firebase host and credential.
- `web/firebase-config.js` – Firebase web app settings for the dashboard.

Only the `.example` templates are stored in the repository.

## Setup

1. Copy `arduino/FYP_arduino/arduino_secrets.h.example` to `arduino/FYP_arduino/arduino_secrets.h` and fill in your own Wi-Fi and Firebase values.
2. Open `arduino/FYP_arduino/FYP_arduino.ino` in the Arduino IDE, install the libraries above, and upload the sketch to the board.
3. Copy `web/firebase-config.example.js` to `web/firebase-config.js` and fill in your Firebase web app values.
4. Open `web/index.html` in a browser. It loads the Firebase SDK from the internet.

Restrict database access with Firebase security rules before using this outside a demo.

## Limitations and future work

- Uses a fixed distance threshold, so a very low vehicle, an object on the spot or sensor noise can give wrong results.
- Tested with a small prototype of three spots on one floor.
- The dashboard has no login, and database rules should be tightened before real-world use.
- Possible improvements: smoothing readings over several samples, adding more floors, storing occupancy history, sending alerts, and a React version of the dashboard.

## Demo

Watch the demo: https://drive.google.com/drive/folders/1lXU6MoaRs9kxEOBBFsZksH0m7dhqGD8S?usp=sharing

## License

Created as a Final Year Project and provided as-is for educational purposes.
