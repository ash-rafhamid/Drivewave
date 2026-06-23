# RoboCar - WiFi Controlled Robot Car

Control a robot car from your phone browser using WiFi. No app needed!

---

## What You Need

| Part | What it does |
|------|-------------|
| ESP32 | The brain of the car |
| L298N Motor Driver | Controls the motors |
| 2x DC Motors | Makes the car move |
| Battery (7-12V) | Powers everything |
| Jumper wires | Connects everything together |

---

## Wiring

### Power
| Wire | From | To |
|------|------|----|
| Red | Battery + | Motor Driver VCC |
| Black | Battery - | Motor Driver GND |
| Jumper | Motor Driver 5V | ESP32 VIN |
| Jumper | Motor Driver GND | ESP32 GND |

### Motors
| Motor | Connect to |
|-------|-----------|
| Left Motor | OUT1 and OUT2 on motor driver |
| Right Motor | OUT3 and OUT4 on motor driver |

### ESP32 to Motor Driver
| ESP32 Pin | Motor Driver Pin |
|-----------|-----------------|
| GPIO 5 | IN1 |
| GPIO 17 | IN2 |
| GPIO 19 | IN3 |
| GPIO 18 | IN4 |

> Leave the black jumper caps on ENA and ENB — do not remove them!

---

## How to Upload the Code

1. Connect ESP32 to your PC with a USB cable
2. Open Arduino IDE
3. Select board: **ESP32 Dev Module**
4. Select the correct COM port
5. Upload the code

---

## How to Control the Car

1. Power on the car (connect the battery)
2. On your phone, go to **WiFi settings**
3. Connect to **"RoboCar"**
4. Password: **12345678**
5. Open Chrome and go to: **192.168.4.1**
6. Use the buttons on the page to drive!

---

## Controls

| Button | Action |
|--------|--------|
| FWD | Go forward |
| BACK | Go backward |
| LEFT | Turn left |
| RIGHT | Turn right |
| STOP | Stop |
