#include <math.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

extern Adafruit_SSD1306 display;

#define SW 128
#define SH 64
#define OLED_ADDR 0x3C

#define BTN_UP3    2
#define BTN_DOWN3   4
#define BTN_RIGHT3  13
#define BTN_LEFT3   5

// 1 = pared, 0 = espacio libre
const byte worldMap[8][8] = {
  {1,1,1,1,1,1,1,1},
  {1,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,1},
  {1,1,1,1,1,1,1,1}
};

// Posicion del jugador
float posX3d = 1.5f;
float posY3D = 1.5f;

// Direccion de la camara
float dirX = 1.0f;
float dirY = 0.0f;

// Plano de camara: determina el campo de vision
float planeX = 0.0f;
float planeY = 0.66f;

const float MOVE_SPEED = 0.10f;
const float ROT_SPEED  = 0.09f;

bool wallAt(int x, int y) {
  if (x < 0 || x >= 8 || y < 0 || y >= 8)
    return true;

  return worldMap[y][x] != 0;
}

void movePlayer(float nx, float ny) {
  // Colisiones independientes en cada eje
  if (!wallAt((int)(nx + 0.18f * (nx > posX3d ? 1 : -1)),
              (int)posY3D) &&
      !wallAt((int)nx, (int)posY3D)) {
    posX3d = nx;
  }

  if (!wallAt((int)posX3d, (int)ny)) {
    posY3D = ny;
  }
}

void rotatePlayer(float angle) {
  float oldDirX = dirX;
  dirX = dirX * cosf(angle) - dirY * sinf(angle);
  dirY = oldDirX * sinf(angle) + dirY * cosf(angle);

  float oldPlaneX = planeX;
  planeX = planeX * cosf(angle) - planeY * sinf(angle);
  planeY = oldPlaneX * sinf(angle) + planeY * cosf(angle);
}

void drawScene() {
  display.clearDisplay();

  // Cielo y suelo
  display.drawFastHLine(0, 31, SW, SSD1306_WHITE);

  for (int x = 0; x < SW; x++) {
    // Cada columna representa un rayo
    float cameraX = 2.0f * x / SW - 1.0f;

    float rayX = dirX + planeX * cameraX;
    float rayY = dirY + planeY * cameraX;

    int mapX = (int)posX3d;
    int mapY = (int)posY3D;

    float deltaX = (rayX == 0) ? 1e30f : fabsf(1.0f / rayX);
    float deltaY = (rayY == 0) ? 1e30f : fabsf(1.0f / rayY);

    float sideDistX, sideDistY;
    int stepX, stepY;

    if (rayX < 0) {
      stepX = -1;
      sideDistX = (posX3d - mapX) * deltaX;
    } else {
      stepX = 1;
      sideDistX = (mapX + 1.0f - posX3d) * deltaX;
    }

    if (rayY < 0) {
      stepY = -1;
      sideDistY = (posY3D - mapY) * deltaY;
    } else {
      stepY = 1;
      sideDistY = (mapY + 1.0f - posY3D) * deltaY;
    }

    int side = 0;
    int hit = 0;

    // DDA: buscar la primera pared atravesada por el rayo
    for (int i = 0; i < 32 && !hit; i++) {
      if (sideDistX < sideDistY) {
        sideDistX += deltaX;
        mapX += stepX;
        side = 0;
      } else {
        sideDistY += deltaY;
        mapY += stepY;
        side = 1;
      }

      if (wallAt(mapX, mapY)) hit = 1;
    }

    float distance;

    if (side == 0)
      distance = sideDistX - deltaX;
    else
      distance = sideDistY - deltaY;

    if (distance < 0.05f) distance = 0.05f;

    // Corregir distorsion de perspectiva
    int wallHeight = (int)(SH / distance);
    if (wallHeight > SH) wallHeight = SH;

    int top = (SH - wallHeight) / 2;
    int bottom = top + wallHeight;

    // Sombreado por distancia
    int brightness = (int)(distance * 2.0f);

    if (side == 1) brightness += 2;

    // Pared con textura de puntos y rayas
    for (int y = top; y < bottom; y++) {
      if (y < 0 || y >= SH) continue;

      bool pixel = false;

      if (brightness < 3) {
        pixel = true;
      } else if (brightness < 6) {
        pixel = ((x + y) % 3 != 0);
      } else if (brightness < 10) {
        pixel = ((x % 3 == 0) || (y % 4 == 0));
      } else {
        pixel = ((x + y) % 4 == 0);
      }

      // Juntas horizontales de los bloques
      if (y % 8 == 0) pixel = !pixel;

      if (pixel)
        display.drawPixel(x, y, SSD1306_WHITE);
    }

    // Bordes de las paredes
    if (x % 8 == 0 && wallHeight > 12) {
      display.drawPixel(x, top, SSD1306_WHITE);
      display.drawPixel(x, bottom - 1, SSD1306_WHITE);
    }
  }

  // Punto de mira
  display.drawPixel(64, 32, SSD1306_WHITE);

  display.display();
}

void loop3d() {
  if (digitalRead(BTN_UP3) == LOW) {
    movePlayer(
      posX3d + dirX * MOVE_SPEED,
      posY3D + dirY * MOVE_SPEED
    );
  }

  if (digitalRead(BTN_DOWN3) == LOW) {
    movePlayer(
      posX3d - dirX * MOVE_SPEED,
      posY3D - dirY * MOVE_SPEED
    );
  }

  if (digitalRead(BTN_RIGHT3) == LOW) {
    rotatePlayer(ROT_SPEED);
  }

  if (digitalRead(BTN_LEFT3) == LOW) {
    rotatePlayer(-ROT_SPEED);
  }

  drawScene();
}
