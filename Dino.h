#ifndef DINO_H
#define DINO_H

#include <Arduino.h>
//#include <displaylib.h>

//extern display_SSD1306_128X64_NONAME_F_HW_I2C display;
extern Adafruit_SSD1306 display;
extern void salirx();

bool btnHeld(uint8_t pin) { return digitalRead(pin) == LOW; }

void waitRelease() {
  delay(30);
  while (btnHeld(BTN_UP) || btnHeld(BTN_DOWN) || btnHeld(BTN_LEFT) ||
         btnHeld(BTN_RIGHT))
    delay(10);
}

#define BUZZER  15

void beep(uint16_t freq, uint16_t ms) { tone(BUZZER, freq, ms); }

void gameOver(uint16_t score) {

  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.setCursor(4, 4);
  display.print("GAME OVER");

  display.setCursor(4, 18);
  display.print("Score: ");
  display.print(score);

  //display.setCursor(4, 34);
  //display.print("DINO RUN");

  display.setCursor(4, 48);
  display.print("PRESS ANY BTN");

  display.display();

  delay(400);
  waitRelease();

  while (!btnHeld(BTN_UP) && !btnHeld(BTN_DOWN) &&
         !btnHeld(BTN_LEFT) && !btnHeld(BTN_RIGHT)) {
    delay(15);
  }

  waitRelease();
}

bool btnPressed(uint8_t pin) {
  static uint32_t lastTime[4] = {0, 0, 0, 0};
  static bool lastSt[4] = {true, true, true, true};
  uint8_t idx;
  if (pin == BTN_UP)
    idx = 0;
  else if (pin == BTN_DOWN)
    idx = 1;
  else if (pin == BTN_LEFT)
    idx = 2;
  else if (pin == BTN_RIGHT)
    idx = 3;
  else
    return false;

  bool cur = (digitalRead(pin) == LOW);
  bool edge = cur && !lastSt[idx] && (millis() - lastTime[idx] > 40);
  if (cur != lastSt[idx])
    lastTime[idx] = millis();
  lastSt[idx] = cur;
  return edge;
}


void game_dino() {
  const float GRAVITY = 0.6f;
  const float JUMP_FORCE = -6.5f;
  const int DINO_X = 15;
  const int GROUND_Y = 58;

  float dinoY = GROUND_Y - 12;
  float velY = 0;
  bool isJumping = false;

  float obsX = 130;
  int obsType = 0; // 0: Small cactus, 1: Large cactus, 2: Bird
  float obsSpeed = 3.5f;

  uint16_t score = 0;
  uint32_t lastFrame = millis();

  display.clearDisplay();
  //display.setFont(display_font_ncenB10_tr);
  display.setCursor(4, 4);
  display.print("DINO RUN");
  //display.setFont(display_font_6x10_tr);
  display.setCursor(4, 14);
  display.print("PRESS ANY BTN");
  display.setCursor(4, 24);
  display.print("Avoid obstacles!");
  display.display();
  delay(1500);
  waitRelease();

  while (true) {
    uint32_t now = millis();
    float dt = (now - lastFrame) / 20.0f;
    if (dt > 2.0f)
      dt = 2.0f;
    lastFrame = now;

    // Jump logic
    // Jump logic (Any button)
    bool anyBtn = btnPressed(BTN_UP) || btnPressed(BTN_DOWN) ||
                  btnPressed(BTN_LEFT) || btnPressed(BTN_RIGHT);
    if (anyBtn && !isJumping) {
      velY = JUMP_FORCE;
      isJumping = true;
      beep(1000, 20);
    }

    velY += GRAVITY * dt;
    dinoY += velY * dt;

    if (dinoY >= GROUND_Y - 12) {
      dinoY = GROUND_Y - 12;
      velY = 0;
      isJumping = false;
    }

    // Obstacle logic
    obsX -= obsSpeed * dt;
    if (obsX < -20) {
      obsX = 130 + random(0, 50);
      obsType = random(0, 3);
      score++;
      obsSpeed += 0.05f;
      if (score % 5 == 0)
        beep(1500, 30);
    }

    // Collision detection
    int dinoW = 10, dinoH = 12;
    int obsW, obsH, obsY;
    if (obsType == 0) {
      obsW = 6;
      obsH = 10;
      obsY = GROUND_Y - 10;
    } else if (obsType == 1) {
      obsW = 10;
      obsH = 14;
      obsY = GROUND_Y - 14;
    } else {
      obsW = 8;
      obsH = 6;
      obsY = GROUND_Y - 25;
    } // Bird

    if (DINO_X < obsX + obsW && DINO_X + dinoW > obsX && dinoY < obsY + obsH &&
        dinoY + dinoH > obsY) {
      //gameOver(score);
      display.setCursor(4, 4);
      display.print("GameOver");
      display.setCursor(4, 14);
      display.print(score);
      return;
    }

    // â”€â”€ Draw â”€â”€
    display.clearDisplay();

    // Ground
    //display.drawLine(0, GROUND_Y, SCREEN_WIDTH);
    for (int i = 0; i < SCREEN_WIDTH; i += 10)
      display.drawPixel(i + ((now / 50) % 10), GROUND_Y + 2, SSD1306_WHITE);

    // Dino
    display.drawRect(DINO_X, (int)dinoY, 10, 12, SSD1306_WHITE);
    display.fillRect(DINO_X + 7, (int)dinoY + 2, 2, 2, SSD1306_WHITE); // Eye
    if (!isJumping) {
      if ((now / 100) % 2 == 0)
        display.fillRect(DINO_X + 2, (int)dinoY + 12, 2, 2, SSD1306_WHITE);
      else
        display.fillRect(DINO_X + 6, (int)dinoY + 12, 2, 2, SSD1306_WHITE);
    }

    // Obstacles
    if (obsType == 0) { // Small cactus
      display.fillRect((int)obsX + 2, (int)obsY, 2, 10, SSD1306_WHITE);
      display.drawPixel((int)obsX, (int)obsY + 2, SSD1306_WHITE);
      display.drawPixel((int)obsX + 4, (int)obsY + 1, SSD1306_WHITE);
    } else if (obsType == 1) { // Large cactus
      display.fillRect((int)obsX + 3, (int)obsY, 4, 14, SSD1306_WHITE);
      display.fillRect((int)obsX, (int)obsY + 4, 2, 6, SSD1306_WHITE);
      display.fillRect((int)obsX + 8, (int)obsY + 3, 2, 7, SSD1306_WHITE);
    } else { // Bird
      if (obsX > -10 && obsX < SCREEN_WIDTH + 10) {
        display.drawRect((int)obsX, (int)obsY, 8, 4, SSD1306_WHITE);
        if ((now / 150) % 2 == 0)
          display.drawLine((int)obsX, (int)obsY, (int)obsX - 4, (int)obsY - 2, SSD1306_WHITE);
        else
          display.drawLine((int)obsX, (int)obsY + 4, (int)obsX - 4, (int)obsY + 6, SSD1306_WHITE);
      }
    }

    // Score
    //display.setFont(display_font_6x10_tr);
    char sc[6];
    //itoa(score, sc, 10);
    display.setCursor(100, 10);
    //display.print(sc);
    display.print(score);
    display.print("");

    display.display();
    int32_t wait = 20 - (int32_t)(millis() - now);
    if (wait > 0)
      delay(wait);

    if (digitalRead(BTN_BACK) == LOW) {
             break;
             salirx();
            } 
  }
}

#endif
