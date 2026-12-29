#ifndef GEOMETRY_H
#define GEOMETRY_H

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <math.h>

extern Adafruit_SSD1306 display;
extern void salirx();

#define BUZZER 15

// --------------------------------------------------
// GEOMETRY DASH - OLED 128x64
// --------------------------------------------------

#define GD_WIDTH 128
#define GD_HEIGHT 64

#define GD_PLAYER_X 18
#define GD_SIZE 8
#define GD_GROUND 58

// Tipos de obstáculos
#define GD_SPIKE 0
#define GD_BLOCK 1

struct GDObstacle {
  int x;
  byte type;
};

const int GD_LEVEL_LENGTH = 1800;

// --------------------------------------------------
// BOTONES
// --------------------------------------------------

bool gdAnyButton() {
  return digitalRead(BTN_UP) == LOW ||
         digitalRead(BTN_DOWN) == LOW ||
         digitalRead(BTN_LEFT) == LOW ||
         digitalRead(BTN_RIGHT) == LOW;
}

void gdWaitRelease() {
  while (gdAnyButton())
    delay(10);
}

// --------------------------------------------------
// CUBO ROTADO
// --------------------------------------------------

void gdDrawCube(float x, float y, float angle) {

  float cx = x + GD_SIZE / 2.0;
  float cy = y + GD_SIZE / 2.0;

  float half = GD_SIZE / 2.0;

  float c = cos(angle);
  float s = sin(angle);

  int px[4];
  int py[4];

  float vx[4] = {
    -half, half, half, -half
  };

  float vy[4] = {
    -half, -half, half, half
  };

  for (int i = 0; i < 4; i++) {

    px[i] = cx + vx[i] * c - vy[i] * s;
    py[i] = cy + vx[i] * s + vy[i] * c;
  }

  for (int i = 0; i < 4; i++) {

    int next = (i + 1) % 4;

    display.drawLine(
      px[i], py[i],
      px[next], py[next],
      SSD1306_WHITE
    );
  }

  // Decoración interior
  display.drawPixel(cx - 1, cy - 1, SSD1306_WHITE);
  display.drawPixel(cx + 1, cy + 1, SSD1306_WHITE);
}

// --------------------------------------------------
// DIBUJAR PICO
// --------------------------------------------------

void gdDrawSpike(int x) {

  display.drawLine(
    x, GD_GROUND,
    x + 4, GD_GROUND - 8,
    SSD1306_WHITE
  );

  display.drawLine(
    x + 4, GD_GROUND - 8,
    x + 8, GD_GROUND,
    SSD1306_WHITE
  );

  display.drawLine(
    x, GD_GROUND,
    x + 8, GD_GROUND,
    SSD1306_WHITE
  );
}


void gdDrawDoubleSpike(int x) {
  gdDrawSpike(x);
  gdDrawSpike(x + 8);
}

// --------------------------------------------------
// DIBUJAR BLOQUE
// --------------------------------------------------

void gdDrawBlock(int x) {

  display.drawRect(
    x,
    GD_GROUND - 16,
    8,
    8,
    SSD1306_WHITE
  );

  display.drawPixel(x + 2, GD_GROUND - 14, SSD1306_WHITE);
  display.drawPixel(x + 5, GD_GROUND - 11, SSD1306_WHITE);
}

// --------------------------------------------------
// GAME OVER
// --------------------------------------------------

void gdGameOver(int progress) {

  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(35, 10);
  display.print("GAME OVER");

  display.setCursor(25, 25);
  display.print("Progress: ");
  display.print(progress);
  display.print("%");

  display.setCursor(15, 48);
  display.print("PRESS ANY BUTTON");

  display.display();

  beep(200, 200);
  delay(400);

  gdWaitRelease();

  while (!gdAnyButton())
    delay(10);

  gdWaitRelease();
}

// --------------------------------------------------
// JUEGO
// --------------------------------------------------


void game_geometry() {

  const float GRAVITY = 0.55f;
  const float JUMP_FORCE = -6.2f;

  const float PLAYER_Y_GROUND = GD_GROUND - GD_SIZE;

  const float SPEED = 2.3f;

  // Cada casilla del editor equivale a 16 px del nivel
  const int TILE_WORLD = 8;

  const int LEVEL_LENGTH = EDITOR_LENGTH * TILE_WORLD + 128;

  float playerY = PLAYER_Y_GROUND;
  float velocityY = 0;

  bool jumping = false;

  float rotation = 0;
  float worldX = 0;

  uint32_t lastFrame = millis();

  bool previousButton = false;

  // Pantalla inicial
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(25, 10);
  display.print("MY LEVEL");

  display.setCursor(20, 30);
  display.print("CUSTOM GEOMETRY");

  display.setCursor(20, 48);
  display.print("PRESS TO START");

  display.display();

  gdWaitRelease();

  while (!gdAnyButton())
    delay(10);

  gdWaitRelease();

  // BUCLE PRINCIPAL
  while (true) {

    uint32_t now = millis();

    float dt = (now - lastFrame) / 20.0f;

    if (dt > 2.0f)
      dt = 2.0f;

    lastFrame = now;

    // BOTONES
    bool button = gdAnyButton();

    bool pressed = button && !previousButton;

    previousButton = button;

    // SALTO
    if (pressed && !jumping) {

      velocityY = JUMP_FORCE;
      jumping = true;

      beep(900, 25);
    }

    // FISICA
    float oldY = playerY;

    velocityY += GRAVITY * dt;
    playerY += velocityY * dt;

    if (jumping)
      rotation += 0.12f * dt;

    // SUELO
    if (playerY >= PLAYER_Y_GROUND) {

      playerY = PLAYER_Y_GROUND;

      velocityY = 0;
      jumping = false;

      rotation = round(rotation / (PI / 2)) * (PI / 2);
    }

    // SCROLL
    worldX += SPEED * dt;

    // COLISIONES
    bool dead = false;

    for (int i = 0; i < EDITOR_LENGTH; i++) {

      byte type = editorMap[i];

      if (type == EDITOR_EMPTY)
        continue;

      int obstacleWorldX = i * TILE_WORLD;

      float obstacleX = obstacleWorldX - worldX;

      if (obstacleX < GD_PLAYER_X - 16 ||
          obstacleX > GD_PLAYER_X + 16)
        continue;

      // PICO
      if (type == EDITOR_SPIKE ||
          type == EDITOR_DOUBLE) {

        int width = (type == EDITOR_DOUBLE) ? 16 : 8;

        if (GD_PLAYER_X + GD_SIZE > obstacleX + 1 &&
            GD_PLAYER_X < obstacleX + width - 1 &&
            playerY + GD_SIZE > GD_GROUND - 8) {

          dead = true;
        }
      }

      // BLOQUE
      else if (type == EDITOR_BLOCK) {

        int blockY = GD_GROUND - 8;

        bool horizontal =
          GD_PLAYER_X + GD_SIZE > obstacleX &&
          GD_PLAYER_X < obstacleX + 8;

        // Aterrizar sobre el bloque
        if (horizontal &&
            oldY + GD_SIZE <= blockY &&
            playerY + GD_SIZE >= blockY &&
            velocityY >= 0) {

          playerY = blockY - GD_SIZE;

          velocityY = 0;
          jumping = false;
        }

        // Chocar contra el lateral
        else if (horizontal &&
                 playerY + GD_SIZE > blockY + 1 &&
                 playerY < GD_GROUND) {

          dead = true;
        }
      }
    }

    // PROGRESO
    int progress = (worldX * 100) / LEVEL_LENGTH;

    if (progress > 100)
      progress = 100;

    // MUERTE
    if (dead) {

      gdGameOver(progress);

      playerY = PLAYER_Y_GROUND;
      velocityY = 0;

      jumping = false;
      rotation = 0;

      worldX = 0;

      previousButton = false;
      lastFrame = millis();

      continue;
    }

    // NIVEL COMPLETADO
    if (worldX >= LEVEL_LENGTH) {

      display.clearDisplay();

      display.setTextSize(1);
      display.setTextColor(SSD1306_WHITE);

      display.setCursor(25, 10);
      display.print("LEVEL COMPLETE!");

      display.setCursor(48, 30);
      display.print("100%");

      display.setCursor(10, 50);
      display.print("PRESS TO REPLAY");

      display.display();

      beep(1500, 100);
      delay(150);
      beep(2000, 150);

      gdWaitRelease();

      while (!gdAnyButton())
        delay(10);

      gdWaitRelease();

      playerY = PLAYER_Y_GROUND;
      velocityY = 0;

      jumping = false;
      rotation = 0;

      worldX = 0;

      previousButton = false;
      lastFrame = millis();

      continue;
    }

    // DIBUJADO
    display.clearDisplay();

    // SUELO
    display.drawLine(
      0, GD_GROUND,
      127, GD_GROUND,
      SSD1306_WHITE
    );

    // DECORACION
    for (int x = 0; x < 128; x += 12) {

      int groundX = x - ((int)worldX % 12);

      display.drawPixel(
        groundX,
        GD_GROUND + 3,
        SSD1306_WHITE
      );
    }

    // LEER Y DIBUJAR EL MAPA DEL EDITOR
    for (int i = 0; i < EDITOR_LENGTH; i++) {

      byte type = editorMap[i];

      if (type == EDITOR_EMPTY)
        continue;

      int x = i * TILE_WORLD - worldX;

      if (x < -20 || x > 128)
        continue;

      if (type == EDITOR_SPIKE) {

        gdDrawSpike(x);
      }

      else if (type == EDITOR_BLOCK) {

        display.drawRect(
          x,
          GD_GROUND - 8,
          8,
          8,
          SSD1306_WHITE
        );
      }

      else if (type == EDITOR_DOUBLE) {

        gdDrawDoubleSpike(x);
      }
    }

    // JUGADOR
    gdDrawCube(
      GD_PLAYER_X,
      playerY,
      rotation
    );

    // BARRA DE PROGRESO
    display.drawRect(1, 1, 80, 5, SSD1306_WHITE);

    display.fillRect(
      2, 2,
      (progress * 76) / 100,
      3,
      SSD1306_WHITE
    );

    display.setCursor(90, 1);
    display.print(progress);
    display.print("%");

    display.display();

    // FPS
    int32_t wait = 20 - (millis() - now);

    if (wait > 0)
      delay(wait);

    // SALIR
    if (digitalRead(BTN_BACK) == LOW) {

      gdWaitRelease();

      salirx();
      return;
    }
  }
}


#endif