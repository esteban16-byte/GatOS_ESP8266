

#ifndef ASTEROIDS_H
#define ASTEROIDS_H

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

extern Adafruit_SSD1306 display;

#ifndef SCREEN_W
#define SCREEN_W 128
#endif

#ifndef SCREEN_H
#define SCREEN_H 64
#endif

// Funciones compartidas de extras.h
extern bool btnPressed(uint8_t pin);
extern bool btnHeld(uint8_t pin);
extern void beep(uint16_t freq, uint16_t ms);
extern void waitRelease();
extern void gameOver(uint16_t score);

#define MAX_AST 8

struct Rock {
  float x, y, spd;
  uint8_t w, h;
  bool on;
};

void game_asteroids() {

  const int SHIP_W = 11;
  const int SHIP_H = 8;
  const int SHIP_X = 2;

  int shipY = SCREEN_H / 2 - SHIP_H / 2;

  Rock rocks[MAX_AST];

  for (int i = 0; i < MAX_AST; i++) {
    rocks[i].on = false;
  }

  uint32_t score = 0;
  uint32_t lastSpawn = 0;
  uint32_t lastFrame = millis();
  uint32_t spawnGap = 900;

  const uint8_t starX[8] = {
    20, 45, 70, 95, 110, 35, 60, 85
  };

  const uint8_t starY[8] = {
    8, 24, 12, 40, 55, 50, 36, 20
  };

  // Pantalla inicial
  display.clearDisplay();

  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(18, 8);
  display.print("ASTEROIDS");

  display.setTextSize(1);
  display.setCursor(20, 32);
  display.print("UP/DOWN to dodge");

  display.setCursor(20, 43);
  display.print("Survive as long");

  display.setCursor(36, 54);
  display.print("as you can!");

  display.display();

  delay(1600);
  waitRelease();

  while (true) {

    uint32_t now = millis();

    float dt = (now - lastFrame) / 30.0f;
    lastFrame = now;

    // Movimiento de la nave
    if (btnHeld(BTN_UP)) {
      shipY -= 3;
    }

    if (btnHeld(BTN_DOWN)) {
      shipY += 3;
    }

    shipY = constrain(shipY, 0, SCREEN_H - SHIP_H);

    // Puntuación
    score++;

    // Dificultad progresiva
    spawnGap = max(300UL, 900UL - score / 100);

    // Crear asteroides
    if (now - lastSpawn > spawnGap) {

      lastSpawn = now;

      for (int i = 0; i < MAX_AST; i++) {

        if (!rocks[i].on) {

          rocks[i].x = SCREEN_W + 4;
          rocks[i].y = random(2, SCREEN_H - 14);

          rocks[i].w = random(5, 13);
          rocks[i].h = random(5, 11);

          rocks[i].spd = random(18, 40) / 10.0f;

          rocks[i].on = true;

          break;
        }
      }
    }

    // Movimiento y colisiones
    for (int i = 0; i < MAX_AST; i++) {

      Rock &r = rocks[i];

      if (!r.on)
        continue;

      r.x -= r.spd * dt;

      if (r.x + r.w < 0) {
        r.on = false;
        continue;
      }

      // Colisión con nave
      if (
        r.x < SHIP_X + SHIP_W &&
        r.x + r.w > SHIP_X &&
        r.y < shipY + SHIP_H &&
        r.y + r.h > shipY
      ) {

        gameOver(score / 10);
        return;
      }
    }

    // Dibujado
    display.clearDisplay();

    // Estrellas
    for (int i = 0; i < 8; i++) {
      display.drawPixel(starX[i], starY[i], SSD1306_WHITE);
    }

    // ==========================
    // NAVE RECTA, MIRANDO A LA DERECHA
    // ==========================

    // Punta frontal
    display.drawLine(
      SHIP_X + 10, shipY + 4,
      SHIP_X + 5, shipY,
      SSD1306_WHITE
    );

    display.drawLine(
      SHIP_X + 5, shipY,
      SHIP_X + 2, shipY + 1,
      SSD1306_WHITE
    );

    display.drawLine(
      SHIP_X + 2, shipY + 1,
      SHIP_X + 2, shipY + 6,
      SSD1306_WHITE
    );

    display.drawLine(
      SHIP_X + 2, shipY + 6,
      SHIP_X + 5, shipY + 7,
      SSD1306_WHITE
    );

    display.drawLine(
      SHIP_X + 5, shipY + 7,
      SHIP_X + 10, shipY + 4,
      SSD1306_WHITE
    );

    // Cabina
    display.drawPixel(
      SHIP_X + 6, shipY + 3,
      SSD1306_WHITE
    );

    display.drawPixel(
      SHIP_X + 7, shipY + 4,
      SSD1306_WHITE
    );

    // Motor animado
    if ((now / 120) % 2 == 0) {

      display.drawLine(
        SHIP_X, shipY + 2,
        SHIP_X - 2, shipY + 4,
        SSD1306_WHITE
      );

      display.drawLine(
        SHIP_X - 2, shipY + 4,
        SHIP_X, shipY + 6,
        SSD1306_WHITE
      );

    } else {

      display.drawPixel(
        SHIP_X - 1, shipY + 4,
        SSD1306_WHITE
      );
    }

    // ==========================
    // ASTEROIDES
    // ==========================

    for (int i = 0; i < MAX_AST; i++) {

      Rock &r = rocks[i];

      if (!r.on)
        continue;

      int rx = (int)r.x;
      int ry = (int)r.y;

      // Contorno
      display.drawRect(
        rx, ry, r.w, r.h,
        SSD1306_WHITE
      );

      // Detalles
      display.drawPixel(rx, ry, SSD1306_WHITE);

      display.drawPixel(
        rx + r.w - 1, ry,
        SSD1306_WHITE
      );

      display.drawPixel(
        rx, ry + r.h - 1,
        SSD1306_WHITE
      );

      display.drawPixel(
        rx + r.w - 1, ry + r.h - 1,
        SSD1306_WHITE
      );
    }

    // ==========================
    // PUNTUACIÓN
    // ==========================

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(SCREEN_W - 25, 0);
    display.print(score / 10);

    display.display();

    // FPS aproximados
    int32_t wait = 33 - (int32_t)(millis() - now);

    if (wait > 0) {
      delay(wait);
    }
  }
}

#endif
