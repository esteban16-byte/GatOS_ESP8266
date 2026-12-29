#include <Adafruit_SSD1306.h>
#include <Wire.h>

extern Adafruit_SSD1306 display;

// Configuración del juego
const uint8_t MAX_BULLETS = 5;
const uint8_t MAX_ENEMIES = 4;

const uint8_t GRID_W = 16;
const uint8_t GRID_H = 7;

const uint8_t FRAME_INTERVAL = 40; // 25 FPS

uint16_t BULLET_INTERVAL = 750;
uint16_t ENEMY_INTERVAL = 1500;

uint32_t lastBulletTick = 0;
uint32_t lastEnemyTick = 0;
uint32_t lastFrame = 0;

bool gameoverSx = false;
bool gameoverSxDrawn = false;

uint16_t scoreSx = 0;

bool inicioSx = true; 

uint8_t PSX = 4;
const uint8_t PSY = 6;

// Botones

class DebounceButton {
public:
  uint8_t pin;
  uint16_t debounce;
  uint32_t lastAction;
  bool wasPressed;

  DebounceButton(uint8_t p, uint16_t d)
    : pin(p), debounce(d), lastAction(0), wasPressed(false) {}

  void begin() {
    pinMode(pin, INPUT_PULLUP);
  }

  bool CheckPress(uint32_t now) {
    bool pressed = (digitalRead(pin) == LOW);

    // Si se suelta, reiniciar
    if (!pressed) {
      wasPressed = false;
      return false;
    }

    // Primera pulsación: respuesta inmediata
    if (!wasPressed) {
      wasPressed = true;
      lastAction = now;
      return true;
    }

    // Repetición mientras permanece presionado
    if (now - lastAction >= debounce) {
      lastAction = now;
      return true;
    }

    return false;
  }
};

DebounceButton BTL(2, 100);
DebounceButton BTR(5, 100);

// Estructuras
struct Bullet {
  uint8_t bx, by;
  bool active;
};

struct Enemy {
  uint8_t ex, ey;
  bool active;
};

Bullet playersBullets[MAX_BULLETS] = {};
Enemy enemies[MAX_ENEMIES] = {};

// Crear bala
void spawnBullet() {
  for (uint8_t i = 0; i < MAX_BULLETS; i++) {
    if (!playersBullets[i].active) {
      playersBullets[i] = {PSX, (uint8_t)(PSY - 1), true};
      return;
    }
  }
}

// Actualizar balas
void updateBullets() {
  for (uint8_t i = 0; i < MAX_BULLETS; i++) {
    if (!playersBullets[i].active) continue;

    if (playersBullets[i].by == 0) {
      playersBullets[i].active = false;
    } else {
      playersBullets[i].by--;
    }
  }
}

// Crear enemigo
void spawnEnemy() {
  for (uint8_t i = 0; i < MAX_ENEMIES; i++) {
    if (!enemies[i].active) {
      enemies[i] = {
        (uint8_t)random(GRID_W),
        0,
        true
      };
      return;
    }
  }
}

// Actualizar enemigos
void updateEnemies() {
  for (uint8_t i = 0; i < MAX_ENEMIES; i++) {
    if (!enemies[i].active) continue;

    enemies[i].ey++;

    if (enemies[i].ey >= GRID_H) {
      gameoverSx = true;
      return;
    }
  }
}

// Colisiones
void checkCollisions() {
  for (uint8_t i = 0; i < MAX_ENEMIES; i++) {
    if (!enemies[i].active) continue;

    for (uint8_t b = 0; b < MAX_BULLETS; b++) {
      if (!playersBullets[b].active) continue;

      if (playersBullets[b].bx == enemies[i].ex &&
          playersBullets[b].by == enemies[i].ey) {

        enemies[i].active = false;
        playersBullets[b].active = false;
        scoreSx += 10;
        break;
      }
    }
  }
}

// Dibujar todo
void drawGame() {
  display.clearDisplay();

// Marcador
display.setTextSize(1);
display.setTextColor(WHITE);
display.setCursor(0, 0);
display.print(F("scoreSx: "));
display.print(scoreSx);

display.drawFastHLine(0, 8, 128, WHITE);

  // Jugador
  display.fillRect(PSX * 8, PSY * 8 + 8, 8, 8, WHITE);

 // Balas
 for (uint8_t i = 0; i < MAX_BULLETS; i++) {
  if (playersBullets[i].active) {

    uint8_t x = playersBullets[i].bx * 8;
    uint8_t y = playersBullets[i].by * 8 + 8;

    // Punta de la bala
    display.drawPixel(x + 3, y + 1, WHITE);
    display.drawPixel(x + 4, y + 1, WHITE);

    // Cuerpo
    display.fillRect(x + 3, y + 2, 2, 4, WHITE);
  }
}

// Enemigos
for (uint8_t i = 0; i < MAX_ENEMIES; i++) {
  if (enemies[i].active) {
    display.drawCircle(
      enemies[i].ex * 8 + 4,
      enemies[i].ey * 8 + 12,
      3, WHITE
    );
  }
}
  display.display();
}

// Pantalla de Game Over
void drawgameoverSx() {
  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(WHITE);

  display.setCursor(34, 12);
  display.print(F("GAME OVER"));

  display.setCursor(34, 30);
  display.print(F("scoreSx:"));

  display.setCursor(75, 30);
  display.print(scoreSx);

  display.setCursor(25, 52);
  display.print(F("THANKS FOR PLAY"));

  display.display();
  
  delay(1500);

  inicioSx = true;
}

// Setup
void spacexsetup() {
  Serial.begin(115200);

  BTL.begin();
  BTR.begin();

  randomSeed(analogRead(A0));

  display.clearDisplay();
  display.display();

  uint32_t now = millis();
  lastBulletTick = now;
  lastEnemyTick = now;
  lastFrame = now;
}

// Loop
void spacexloop() {

if (inicioSx == true) {

spacexsetup();
delay(100);
inicioSx = false;

}
  uint32_t now = millis();

  if (gameoverSx) {
    if (!gameoverSxDrawn) {
      drawgameoverSx();
      gameoverSxDrawn = true;
    }

    yield();
    return;
  }

  // Limitar refresco de pantalla a 25 FPS
  if (now - lastFrame < FRAME_INTERVAL) {
    yield();
    return;
  }

  lastFrame = now;

  // Controles
  if (BTR.CheckPress(now)) {
    if (PSX < GRID_W - 1) PSX++;
  }

  if (BTL.CheckPress(now)) {
    if (PSX > 0) PSX--;
  }

  // Balas
  if (now - lastBulletTick >= BULLET_INTERVAL) {
    lastBulletTick = now;

    spawnBullet();
    updateBullets();
  }

  // Enemigos
  if (now - lastEnemyTick >= ENEMY_INTERVAL) {
    lastEnemyTick = now;

    spawnEnemy();
    updateEnemies();

    if (ENEMY_INTERVAL > 300) {
      ENEMY_INTERVAL -= 5;
    }
  }

  // Colisiones
  checkCollisions();

  // Dibujar
  drawGame();

  yield();
}
