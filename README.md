# FYP – Parking Space Detection

A final-year project that detects whether parking spaces are **occupied or available** using ultrasonic distance sensors, sends the readings to the cloud over Wi-Fi, and shows the live status on a web dashboard.

- Demo video: https://drive.google.com/drive/folders/1lXU6MoaRs9kxEOBBFsZksH0m7dhqGD8S?usp=sharing

## Overview

Finding a free parking space wastes time. This prototype monitors individual parking spots with low-cost sensors and publishes each spot's status in real time, so a driver (or an operator) can see how many spaces are free without walking the floor.

The system has three parts:

1. **Sensor node (Arduino, C++)** – measures the distance above each parking spot, decides whether it is occupied, and lights an LED for each spot.
2. **Cloud database (Firebase Realtime Database)** – receives the readings over Wi-Fi through the Firebase REST/SDK interface and pushes changes to every connected client.
3. **Web dashboard (HTML + JavaScript)** – subscribes to the database and shows total, occupied and available spots, plus the last update time of each spot.

## System architecture

```text
Ultrasonic sensors (3 spots)
        |
        v
Arduino board  --Wi-Fi-->  Firebase Realtime Database  --live updates-->  Web dashboard
 (C++ firmware)            (/Floor1/Reading1 ...)                          (Firebase JavaScript SDK)
        |
        +--> LED per spot (local indicator)
```

## How the detection works

1. For each sensor, the firmware sends a 10 µs trigger pulse and measures the echo time with `pulseIn`.
2. The echo time is converted to distance in centimetres: `distance = duration * 0.034 / 2`.
3. If the distance is **15 cm or less**, the spot is marked **occupied**. A timeout or no echo (distance recorded as -1) is treated as not occupied.
4. The LED for that spot is turned on when the spot is available and off when it is occupied.
5. The firmware only writes to Firebase when a spot's status changes, plus one full sync at start-up. This reduces the number of database writes.
6. The loop repeats about once per second.

The occupancy threshold is a single value (`occupancyThreshold`), so it can be adjusted for a different mounting height or vehicle size.

## Data model

Each reading is stored under a floor and a reading number, for example `/Floor1/Reading1`:

| Field | Type | Meaning |
|---|---|---|
| `Distance` | integer | Measured distance in cm (-1 if no echo was received) |
| `Occupied` | boolean | `true` when the distance is within the threshold |
| `FloorID` | integer | Floor number |
| `SpotID` | integer | Parking spot number on that floor |
| `Time` | string | Time of the update, synchronised from an NTP server (UTC+8, Hong Kong time) |

## Web dashboard

The dashboard uses the Firebase JavaScript SDK and listens to the database with a live subscription (`onValue`), so the page updates without a manual refresh. It:

- loops through every floor and reading in the database;
- counts total, occupied and available spots;
- shows each spot with a colour-coded status (red for occupied, green for available) and its last updated time;
- shows a connection or database error message if the data cannot be loaded.

## Hardware

- Wi-Fi-capable Arduino-compatible board
- 3 ultrasonic distance sensors (trigger and echo pins)
- 3 LEDs, one per parking spot
- Wi-Fi network with internet access

## Technologies

| Area | Tools |
|---|---|
| Embedded | Arduino, C++, ultrasonic sensing, Wi-Fi, NTP client |
| Cloud / API | Firebase Realtime Database |
| Web | HTML, CSS, JavaScript (Firebase JavaScript SDK) |
| Tooling | Vite, React, TypeScript, ESLint (project scaffold in this repository) |

## Repository status

- `src/`, `index.html`, `vite.config.ts` and the TypeScript/ESLint configuration are the **Vite + React + TypeScript scaffold**. The `App.tsx` page is still the default starter page.
- The working sensor firmware and the dashboard described above were developed separately and are **not yet included in this repository**.
- `GEMINI.md` is a generic AI-assistant guideline file created by the Firebase Studio environment. It does not describe a trained model; this project does **not** use machine learning or computer vision. Detection is based on a distance threshold from ultrasonic sensors.

## Getting started

### Run the React scaffold

```bash
git clone https://github.com/ac0915/FYP_ParkingSpotDetection.git
cd FYP_ParkingSpotDetection
npm install
npm run dev
```

Open the address shown in the terminal (usually `http://localhost:5173`).

### Build for production

```bash
npm run build
```

The output is written to the `dist` folder.

### Configure the sensor node and dashboard

Create your own Firebase project and Realtime Database, then store the following values in a private configuration file that is **not committed to Git**:

- Wi-Fi network name and password
- Firebase database host and authentication key
- Firebase web app configuration for the dashboard

Never publish real keys or Wi-Fi credentials in a public repository. Restrict database access with Firebase security rules.

## Limitations and future work

- Uses a fixed distance threshold, so a very low vehicle, an object on the spot or sensor noise can give wrong results.
- Tested with a small prototype of three spots on one floor.
- The dashboard has no login, and database rules should be tightened before real-world use.
- Possible improvements: smoothing readings over several samples, adding more floors, storing occupancy history, sending alerts, and moving the dashboard into the React app.

## Demo

Watch the demo: https://drive.google.com/drive/folders/1lXU6MoaRs9kxEOBBFsZksH0m7dhqGD8S?usp=sharing

## License

Created as a Final Year Project and provided as-is for educational purposes.
