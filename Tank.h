
#ifndef TANK_H
#define TANK_H

#include <Arduino.h>

extern Adafruit_SSD1306 display;

extern bool btnPressed(uint8_t pin);
extern bool btnHeld(uint8_t pin);
extern void beep(uint16_t freq, uint16_t ms);
extern void waitRelease();
extern void gameOver(uint16_t score);

void centreStr(const char *s, uint8_t y) {
  int16_t x1, y1;
  uint16_t w, h;

display.getTextBounds(s, 0, y, &x1, &y1, &w, &h);
display.setCursor((SCREEN_W - w) / 2, y);
display.print(s);
}

#define MAX_ENEMY_TANKS 3

struct Tank {
  float x, y;
  int8_t dx, dy;
  bool active;
  uint32_t lastMove;
};

struct TankBullet {
  float x, y;
  int8_t dx, dy;
  bool active;
};

void game_tank() {

  Tank player = {64, 50, 0, -1, true, 0};

  Tank enemies[MAX_ENEMY_TANKS];

  for (int i = 0; i < MAX_ENEMY_TANKS; i++)
    enemies[i].active = false;

  TankBullet pBullet = {0, 0, 0, 0, false};

  TankBullet eBullets[MAX_ENEMY_TANKS];

  for (int i = 0; i < MAX_ENEMY_TANKS; i++)
    eBullets[i].active = false;

  uint16_t score = 0;
  uint32_t lastSpawn = 0;
  uint32_t lastFrame = millis();

  // Intro
  display.clearDisplay();

  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  centreStr("TANK BATTLE", 24);

  display.setTextSize(1);
  centreStr("D-pad = Move", 40);
  centreStr("LEFT = Fire", 52);

  display.display();

  delay(1500);
  waitRelease();

  while (true) {

    uint32_t now = millis();

    float dt = (now - lastFrame) / 20.0f;
    lastFrame = now;

    // Player input

    if (btnHeld(BTN_UP)) {

      player.y -= 1.5f * dt;
      player.dx = 0;
      player.dy = -1;

    } else if (btnHeld(BTN_DOWN)) {

      player.y += 1.5f * dt;
      player.dx = 0;
      player.dy = 1;

    } else if (btnHeld(BTN_LEFT)) {

      player.x -= 1.5f * dt;
      player.dx = -1;
      player.dy = 0;

    } else if (btnHeld(BTN_RIGHT)) {

      player.x += 1.5f * dt;
      player.dx = 1;
      player.dy = 0;
    }

    player.x = constrain(player.x, 0, SCREEN_W - 8);
    player.y = constrain(player.y, 0, SCREEN_H - 8);

    // Player fire

    if (btnPressed(BTN_LEFT) && !pBullet.active) {

      pBullet.x = player.x + 3;
      pBullet.y = player.y + 3;

      pBullet.dx = player.dx;
      pBullet.dy = player.dy;

      pBullet.active = true;

      beep(1200, 20);
    }

    // Spawn enemies

    if (now - lastSpawn > 3000) {

      for (int i = 0; i < MAX_ENEMY_TANKS; i++) {

        if (!enemies[i].active) {

          enemies[i].x = random(0, SCREEN_W - 8);
          enemies[i].y = 0;

          enemies[i].dx = 0;
          enemies[i].dy = 1;

          enemies[i].active = true;
          enemies[i].lastMove = now;

          lastSpawn = now;

          break;
        }
      }
    }

    // Move enemies and fire

    for (int i = 0; i < MAX_ENEMY_TANKS; i++) {

      if (!enemies[i].active)
        continue;

      if (now - enemies[i].lastMove > 1000) {

        int dir = random(0, 4);

        if (dir == 0) {
          enemies[i].dx = 0;
          enemies[i].dy = -1;
        }
        else if (dir == 1) {
          enemies[i].dx = 1;
          enemies[i].dy = 0;
        }
        else if (dir == 2) {
          enemies[i].dx = 0;
          enemies[i].dy = 1;
        }
        else {
          enemies[i].dx = -1;
          enemies[i].dy = 0;
        }

        enemies[i].lastMove = now;

        // Enemy fire

        if (!eBullets[i].active) {

          eBullets[i].x = enemies[i].x + 3;
          eBullets[i].y = enemies[i].y + 3;

          eBullets[i].dx = enemies[i].dx;
          eBullets[i].dy = enemies[i].dy;

          eBullets[i].active = true;
        }
      }

      enemies[i].x += enemies[i].dx * 0.8f * dt;
      enemies[i].y += enemies[i].dy * 0.8f * dt;

      enemies[i].x = constrain(enemies[i].x, 0, SCREEN_W - 8);
      enemies[i].y = constrain(enemies[i].y, 0, SCREEN_H - 8);
    }

    // Move bullets

    if (pBullet.active) {

      pBullet.x += pBullet.dx * 3.0f * dt;
      pBullet.y += pBullet.dy * 3.0f * dt;

      if (pBullet.x < 0 || pBullet.x > SCREEN_W ||
          pBullet.y < 0 || pBullet.y > SCREEN_H)
        pBullet.active = false;
    }

    for (int i = 0; i < MAX_ENEMY_TANKS; i++) {

      if (eBullets[i].active) {

        eBullets[i].x += eBullets[i].dx * 2.0f * dt;
        eBullets[i].y += eBullets[i].dy * 2.0f * dt;

        if (eBullets[i].x < 0 || eBullets[i].x > SCREEN_W ||
            eBullets[i].y < 0 || eBullets[i].y > SCREEN_H)
          eBullets[i].active = false;
      }
    }

    // Bullet collisions

    if (pBullet.active) {

      for (int i = 0; i < MAX_ENEMY_TANKS; i++) {

        if (enemies[i].active &&
            pBullet.x > enemies[i].x &&
            pBullet.x < enemies[i].x + 8 &&
            pBullet.y > enemies[i].y &&
            pBullet.y < enemies[i].y + 8) {

          enemies[i].active = false;
          pBullet.active = false;

          score += 50;

          beep(800, 40);
        }
      }
    }

    // Enemy bullet collision with player

    for (int i = 0; i < MAX_ENEMY_TANKS; i++) {

      if (eBullets[i].active &&
          eBullets[i].x > player.x &&
          eBullets[i].x < player.x + 8 &&
          eBullets[i].y > player.y &&
          eBullets[i].y < player.y + 8) {

        gameOver(score);
        return;
      }
    }

    // Draw

    display.clearDisplay();

    // Player tank

    display.drawRect(
      (int)player.x,
      (int)player.y,
      8, 8,
      SSD1306_WHITE
    );

    if (player.dy == -1) {

      display.drawFastVLine(
        (int)player.x + 3,
        (int)player.y - 2,
        3,
        SSD1306_WHITE
      );

    } else if (player.dy == 1) {

      display.drawFastVLine(
        (int)player.x + 3,
        (int)player.y + 7,
        3,
        SSD1306_WHITE
      );

    } else if (player.dx == -1) {

      display.drawFastHLine(
        (int)player.x - 2,
        (int)player.y + 3,
        3,
        SSD1306_WHITE
      );

    } else {

      display.drawFastHLine(
        (int)player.x + 7,
        (int)player.y + 3,
        3,
        SSD1306_WHITE
      );
    }

    // Enemies

    for (int i = 0; i < MAX_ENEMY_TANKS; i++) {

      if (enemies[i].active) {

        display.fillRect(
          (int)enemies[i].x,
          (int)enemies[i].y,
          8, 8,
          SSD1306_WHITE
        );

        display.drawPixel(
          (int)enemies[i].x + 3,
          (int)enemies[i].y + 3,
          SSD1306_BLACK
        );
      }
    }

    // Bullets

    if (pBullet.active) {

      display.fillCircle(
        (int)pBullet.x,
        (int)pBullet.y,
        1,
        SSD1306_WHITE
      );
    }

    for (int i = 0; i < MAX_ENEMY_TANKS; i++) {

      if (eBullets[i].active) {

        display.drawPixel(
          (int)eBullets[i].x,
          (int)eBullets[i].y,
          SSD1306_WHITE
        );
      }
    }

    // Score

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(2, 2);
    display.print(score);

    display.display();

    int32_t wait = 25 - (int32_t)(millis() - now);

    if (wait > 0)
      delay(wait);
  }
}

#endif
