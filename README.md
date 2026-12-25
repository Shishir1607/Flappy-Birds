# 🕹️ Flappy Bird on ESP32 with OLED

## 🔍 Project Overview

This project is a **Flappy Bird clone** built using an **ESP32**, a **128×64 SSD1306 OLED display**, and a push button.
The game mimics the classic Flappy Bird mechanics — the bird is affected by gravity and can be controlled with button presses to avoid pipes.

---

![Browser demo of the game on a drawn ESP32 board](images/demo.webp)

*Browser demo, using the same numbers as the ESP32 code.* **[Play it](https://shishir1607.github.io/#projects/flappy)**

---

## ⚡ Features

* 🎮 **Playable Flappy Bird clone** on a small OLED screen
* 🐦 Bird physics with gravity and flap strength
* 🏗️ Procedural **pipe generation with random gaps**
* 📟 Smooth rendering at **30 FPS** using Adafruit GFX library
* ❌ **Collision detection** and **Game Over screen** with auto reset

---

## 🧩 Hardware Components

* ESP32 Development Board
* SSD1306 OLED Display (128x64, I²C)
* Push Button (connected to GPIO 15)
* Breadboard + Jumper wires + Resistors

---

## 🔌 Circuit Connections

* **OLED SDA** → ESP32 GPIO 21 (default I²C SDA)
* **OLED SCL** → ESP32 GPIO 22 (default I²C SCL)
* **OLED VCC** → 3.3V
* **OLED GND** → GND
* **Button** → GPIO 15 with internal pull-up enabled

---

## 🖥️ How It Works

1. The bird starts at the centre of the screen.
2. Gravity pulls the bird down continuously.
3. Pressing the button makes the bird **flap upward**.
4. Pipes scroll across the screen with random heights.
5. If the bird collides with pipes, ceiling, or ground → **Game Over**.
6. After 2 seconds, the game resets and starts again.

---

## 📂 Project Structure

```
FlappyBird-ESP32/
│── FlappyBird.ino
│── README.md
```




---

