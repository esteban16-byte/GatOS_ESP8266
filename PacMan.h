

#ifndef PACMAN_H
#define PACMAN_H

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

extern Adafruit_SSD1306 display;

// Resolución OLED
#ifndef SCREEN_W
#define SCREEN_W 128
#endif

#ifndef SCREEN_H
#define SCREEN_H 64
#endif

// Botones y buzzer deben estar definidos antes de incluir este archivo
// BTN_UP, BTN_DOWN, BTN_LEFT, BTN_RIGHT

#ifndef BUZZER
#define BUZZER 15
#endif

// ------------------------------
// CONTROLES
// ------------------------------

// ------------------------------
// GAME OVER
// ------------------------------

// ------------------------------
// DETECCION DE PULSACIONES
// ------------------------------

// ------------------------------
// PACMAN
// ------------------------------

#define PAC_SIZE 12
#define PAC_MAZE_W 10
#define PAC_MAZE_H 5

void game_pacman() {

  int px = 64, py = 32;
  int pdx = 0, pdy = 0;

  int score = 0;

  bool maze[PAC_MAZE_H][PAC_MAZE_W];

  for (int y = 0; y < PAC_MAZE_H; y++) {
    for (int x = 0; x < PAC_MAZE_W; x++) {
      maze[y][x] = true;
    }
  }

  int gx = 10, gy = 10;

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.setCursor(40, 20);
  display.print("PAC-MAN");

  display.setCursor(16, 36);
  display.print("Eat all dots!");

  display.display();

  delay(1500);
  waitRelease();

  static uint8_t gSpeedCount = 0;

  while (true) {

    uint32_t start = millis();

    // CONTROLES

    if (btnHeld(BTN_UP)) {
      pdx = 0;
      pdy = -2;
    }

    if (btnHeld(BTN_DOWN)) {
      pdx = 0;
      pdy = 2;
    }

    if (btnHeld(BTN_ENTER)) {
      pdx = -2;
      pdy = 0;
    }

    if (btnHeld(BTN_BACK)) {
      pdx = 2;
      pdy = 0;
    }

    // MOVIMIENTO

    px += pdx;
    py += pdy;

    if (px < 4) px = 4;
    if (px > SCREEN_W - 4) px = SCREEN_W - 4;

    if (py < 4) py = 4;
    if (py > SCREEN_H - 4) py = SCREEN_H - 4;

    // COMER PUNTOS

    int mx = (px * PAC_MAZE_W) / SCREEN_W;
    int my = (py * PAC_MAZE_H) / SCREEN_H;

    if (mx >= 0 && mx < PAC_MAZE_W &&
        my >= 0 && my < PAC_MAZE_H) {

      if (maze[my][mx]) {
        maze[my][mx] = false;
        score += 10;
        beep(1000, 10);
      }
    }

    // INTELIGENCIA DEL FANTASMA

    if (++gSpeedCount % 2 == 0) {

      if (gx < px) gx++;
      else if (gx > px) gx--;

      if (gy < py) gy++;
      else if (gy > py) gy--;
    }

    // COLISION

    if (abs(px - gx) < 6 && abs(py - gy) < 6) {
      gameOver(score);
      return;
    }

    // COMPROBAR VICTORIA

    bool win = true;

    for (int y = 0; y < PAC_MAZE_H; y++) {
      for (int x = 0; x < PAC_MAZE_W; x++) {
        if (maze[y][x])
          win = false;
      }
    }

    if (win) {

      display.clearDisplay();

      display.setTextSize(2);
      display.setCursor(22, 20);
      display.print("YOU WIN!");

      display.setTextSize(1);
      display.setCursor(35, 45);
      display.print("Score: ");
      display.print(score);

      display.display();

      delay(2000);
      return;
    }

    // DIBUJAR PANTALLA

    display.clearDisplay();

    // PUNTOS

    for (int y = 0; y < PAC_MAZE_H; y++) {

      for (int x = 0; x < PAC_MAZE_W; x++) {

        if (maze[y][x]) {

          int dx = (x * SCREEN_W / PAC_MAZE_W) +
                   (SCREEN_W / (PAC_MAZE_W * 2));

          int dy = (y * SCREEN_H / PAC_MAZE_H) +
                   (SCREEN_H / (PAC_MAZE_H * 2));

          display.drawPixel(dx, dy, SSD1306_WHITE);
        }
      }
    }

    // PACMAN

    display.fillCircle(px, py, 4, SSD1306_WHITE);

    // BOCA DE PACMAN (efecto de apertura)

    display.drawLine(px, py, px + 4, py - 2, SSD1306_BLACK);
    display.drawLine(px, py, px + 4, py + 2, SSD1306_BLACK);

    // FANTASMA

    display.fillRect(gx - 3, gy - 3, 7, 7, SSD1306_WHITE);

    display.drawPixel(gx - 1, gy - 1, SSD1306_BLACK);
    display.drawPixel(gx + 1, gy - 1, SSD1306_BLACK);

    // PUNTUACION

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(1, 0);
    display.print(score);

    display.display();

    // CONTROL DE VELOCIDAD

    int32_t wait = 30 - (int32_t)(millis() - start);

    if (wait > 0)
      delay(wait);
  }
}

#endif
