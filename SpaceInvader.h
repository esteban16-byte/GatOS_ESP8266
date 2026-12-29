
#ifndef SPACEINVADERS_H
#define SPACEINVADERS_H

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

extern Adafruit_SSD1306 display;

// Las siguientes funciones se reutilizan desde extras.h:
// btnPressed(), btnHeld(), beep(), waitRelease(), gameOver()

#ifndef SCREEN_W
#define SCREEN_W 128
#endif

#ifndef SCREEN_H
#define SCREEN_H 64
#endif

#define INV_COLS 8
#define INV_ROWS 3
#define INV_W 7
#define INV_H 5
#define INV_BulletSIS 3

struct BulletSI {
  float x, y;
  bool on;
};

// ------------------------------
// SPACE INVADERS
// ------------------------------

void game_spaceinvaders() {

  bool inv[INV_ROWS][INV_COLS];

  for (int r = 0; r < INV_ROWS; r++)
    for (int c = 0; c < INV_COLS; c++)
      inv[r][c] = true;

  int invLeft = INV_ROWS * INV_COLS;

  int gridX = 4;
  int gridY = 4;

  int8_t gridDX = 1;

  uint32_t lastInvMove = 0;
  uint16_t invSpeed = 500;

  int shipX = SCREEN_W / 2 - 4;
  const int shipY = SCREEN_H - 10;

  BulletSI pb[INV_BulletSIS];
  BulletSI eb[INV_BulletSIS];

  for (auto &b : pb)
    b.on = false;

  for (auto &b : eb)
    b.on = false;

  uint32_t lastShoot = 0;
  uint32_t lastEnemyShoot = 0;

  uint16_t score = 0;
  uint8_t wave = 1;

  uint32_t lastFrame = millis();

  bool animFrame = false;

  // ------------------------------
  // PANTALLA INICIAL
  // ------------------------------

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.setCursor(40, 15);
  display.print("INVADERS");

  display.setCursor(13, 32);
  display.print("L/R = Move");

  display.setCursor(20, 44);
  display.print("Auto-fire!");

  display.display();

  delay(1500);
  waitRelease();

  // ------------------------------
  // BUCLE PRINCIPAL
  // ------------------------------

  while (true) {

    uint32_t now = millis();

    float dt = (now - lastFrame) / 20.0f;
    lastFrame = now;

    animFrame = (now / 300) % 2;

    // MOVIMIENTO DE LA NAVE

    if (btnHeld(BTN_LEFT))
      shipX = max(0, shipX - 3);

    if (btnHeld(BTN_RIGHT))
      shipX = min(SCREEN_W - 10, shipX + 3);

    // DISPARO AUTOMATICO

    if (now - lastShoot > 450) {

      for (auto &b : pb) {

        if (!b.on) {

          b.x = shipX + 4;
          b.y = shipY - 1;
          b.on = true;

          beep(1500, 15);

          break;
        }
      }

      lastShoot = now;
    }

    // MOVIMIENTO DE DISPAROS DEL JUGADOR

    for (auto &b : pb) {

      if (!b.on)
        continue;

      b.y -= 4.0f * dt;

      if (b.y < 0) {
        b.on = false;
        continue;
      }

      int bc = ((int)b.x - gridX) / (INV_W + 2);
      int br = ((int)b.y - gridY) / (INV_H + 3);

      if (bc >= 0 && bc < INV_COLS &&
          br >= 0 && br < INV_ROWS &&
          inv[br][bc]) {

        int ix = gridX + bc * (INV_W + 2);
        int iy = gridY + br * (INV_H + 3);

        if (b.x >= ix && b.x <= ix + INV_W &&
            b.y >= iy && b.y <= iy + INV_H) {

          inv[br][bc] = false;

          invLeft--;

          score += (INV_ROWS - br) * 10;

          b.on = false;

          beep(800 - br * 100, 40);
        }
      }
    }

    // DISPAROS ENEMIGOS

    if (invLeft > 0 &&
        now - lastEnemyShoot > max(400U, 1200U - score * 2)) {

      lastEnemyShoot = now;

      int tries = 20;

      while (tries--) {

        int c = random(0, INV_COLS);

        for (int r = INV_ROWS - 1; r >= 0; r--) {

          if (inv[r][c]) {

            for (auto &b : eb) {

              if (!b.on) {

                b.x = gridX + c * (INV_W + 2) + INV_W / 2;
                b.y = gridY + r * (INV_H + 3) + INV_H;

                b.on = true;

                break;
              }
            }

            goto shot_done;
          }
        }
      }

      shot_done:;
    }

    // MOVIMIENTO DE DISPAROS ENEMIGOS

    for (auto &b : eb) {

      if (!b.on)
        continue;

      b.y += 3.0f * dt;

      if (b.y > SCREEN_H) {
        b.on = false;
        continue;
      }

      // COLISION CON EL JUGADOR

      if (b.x >= shipX && b.x <= shipX + 10 &&
          b.y >= shipY && b.y <= shipY + 7) {

        gameOver(score);
        return;
      }
    }

    // MOVIMIENTO DE LOS INVASORES

    if (now - lastInvMove > invSpeed) {

      lastInvMove = now;

      gridX += gridDX;

      int leftC = INV_COLS;
      int rightC = -1;

      for (int r = 0; r < INV_ROWS; r++) {

        for (int c = 0; c < INV_COLS; c++) {

          if (inv[r][c]) {

            leftC = min(leftC, c);
            rightC = max(rightC, c);
          }
        }
      }

      if (rightC >= 0 &&
          (gridX + rightC * (INV_W + 2) + INV_W >= SCREEN_W - 2 ||
           gridX + leftC * (INV_W + 2) <= 2)) {

        gridDX = -gridDX;
        gridY += 3;
      }

      // LOS INVASORES LLEGARON AL JUGADOR

      if (gridY + INV_ROWS * (INV_H + 3) >= shipY - 2) {

        gameOver(score);
        return;
      }
    }

    // NUEVA OLEADA

    if (invLeft == 0) {

      wave++;

      invSpeed = (uint16_t)max(80, (int)invSpeed - 60);

      for (int r = 0; r < INV_ROWS; r++)
        for (int c = 0; c < INV_COLS; c++)
          inv[r][c] = true;

      invLeft = INV_ROWS * INV_COLS;

      gridX = 4;
      gridY = 4;
      gridDX = 1;

      beep(1760, 100);
      delay(110);

      beep(2093, 200);
      delay(400);
    }

    // ------------------------------
    // DIBUJAR PANTALLA
    // ------------------------------

    display.clearDisplay();

    // INVASORES

    for (int r = 0; r < INV_ROWS; r++) {

      for (int c = 0; c < INV_COLS; c++) {

        if (!inv[r][c])
          continue;

        int ix = gridX + c * (INV_W + 2);
        int iy = gridY + r * (INV_H + 3);

        if (r == 0) {

          display.fillRect(ix + 1, iy, 5, 2, SSD1306_WHITE);
          display.fillRect(ix, iy + 2, 7, 2, SSD1306_WHITE);

          if (animFrame) {

            display.drawPixel(ix, iy + 4, SSD1306_WHITE);
            display.drawPixel(ix + 6, iy + 4, SSD1306_WHITE);

          } else {

            display.drawPixel(ix + 1, iy + 4, SSD1306_WHITE);
            display.drawPixel(ix + 5, iy + 4, SSD1306_WHITE);
          }

        } else if (r == 1) {

          display.fillRect(ix + 1, iy + 1, 5, 3, SSD1306_WHITE);

          display.drawPixel(ix + 1, iy, SSD1306_WHITE);
          display.drawPixel(ix + 5, iy, SSD1306_WHITE);

          if (animFrame) {

            display.drawPixel(ix, iy + 2, SSD1306_WHITE);
            display.drawPixel(ix + 6, iy + 2, SSD1306_WHITE);

          } else {

            display.drawPixel(ix, iy + 3, SSD1306_WHITE);
            display.drawPixel(ix + 6, iy + 3, SSD1306_WHITE);
          }

        } else {

          display.fillRect(ix + 2, iy, 3, 4, SSD1306_WHITE);

          display.drawPixel(ix + 1, iy + 1, SSD1306_WHITE);
          display.drawPixel(ix + 5, iy + 1, SSD1306_WHITE);

          if (animFrame) {

            display.drawPixel(ix, iy + 4, SSD1306_WHITE);
            display.drawPixel(ix + 3, iy + 4, SSD1306_WHITE);
            display.drawPixel(ix + 6, iy + 4, SSD1306_WHITE);

          } else {

            display.drawPixel(ix + 1, iy + 4, SSD1306_WHITE);
            display.drawPixel(ix + 5, iy + 4, SSD1306_WHITE);
          }
        }
      }
    }

    // NAVE DEL JUGADOR

    display.fillRect(shipX + 3, shipY, 4, 2, SSD1306_WHITE);
    display.fillRect(shipX + 1, shipY + 2, 8, 3, SSD1306_WHITE);
    display.fillRect(shipX, shipY + 4, 10, 3, SSD1306_WHITE);

    // DISPAROS DEL JUGADOR

    for (auto &b : pb) {

      if (b.on) {

        display.fillRect(
          (int)b.x,
          (int)b.y,
          1,
          4,
          SSD1306_WHITE
        );
      }
    }

    // DISPAROS ENEMIGOS

    for (auto &b : eb) {

      if (b.on) {

        display.drawPixel((int)b.x, (int)b.y, SSD1306_WHITE);
        display.drawPixel((int)b.x, (int)b.y + 2, SSD1306_WHITE);
      }
    }

    // SUELO

    display.drawFastHLine(
      0,
      SCREEN_H - 1,
      SCREEN_W,
      SSD1306_WHITE
    );

    // PUNTUACION

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(1, 0);
    display.print(score);

    // OLEADA

    display.setCursor(SCREEN_W - 18, 0);
    display.print("W");
    display.print(wave);

    display.display();

    // CONTROL DE FPS

    int32_t wait = 20 - (int32_t)(millis() - now);

    if (wait > 0)
      delay(wait);
  }
}

#endif
