#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define BUTTON_PIN 15

// Game variables
float birdY = SCREEN_HEIGHT / 2;
float velocity = 0;
const float gravity = 0.3;
const float flapStrength = -3;

int pipeX = SCREEN_WIDTH;
int pipeGap = 30;
int pipeHeight = 20;

unsigned long lastFrame = 0;
const int frameRate = 30; // 30 FPS

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while(true); // Loop forever if OLED fails
  }
  display.clearDisplay();
  display.display();
}

void loop() {
  // Frame limiter
  if (millis() - lastFrame < 1000 / frameRate) return;
  lastFrame = millis();

  // Bird physics
  velocity += gravity;
  birdY += velocity;

  // Input
  if (digitalRead(BUTTON_PIN) == LOW) {
    velocity = flapStrength;
  }

  // Move pipe
  pipeX -= 1;
  if (pipeX < -10) {
    pipeX = SCREEN_WIDTH;
    pipeHeight = random(10, SCREEN_HEIGHT - pipeGap - 10);
  }

  // Collision detection
  if (birdY < 0 || birdY > SCREEN_HEIGHT) gameOver();
  if (pipeX < 20 && pipeX > 10) { // bird X-range = 10 to 20
    if (birdY < pipeHeight || birdY > pipeHeight + pipeGap) gameOver();
  }

  // Draw frame
  display.clearDisplay();

  // Draw bird
  display.fillRect(10, (int)birdY, 8, 8, SSD1306_WHITE);

  // Draw pipes
  display.fillRect(pipeX, 0, 10, pipeHeight, SSD1306_WHITE);
  display.fillRect(pipeX, pipeHeight + pipeGap, 10, SCREEN_HEIGHT, SSD1306_WHITE);

  // Update display
  display.display();
}

void gameOver() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(20, SCREEN_HEIGHT / 2 - 10);
  display.print("Game Over");
  display.display();
  delay(2000);

  // Reset game
  birdY = SCREEN_HEIGHT / 2;
  velocity = 0;
  pipeX = SCREEN_WIDTH;
}
