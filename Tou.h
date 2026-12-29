// Pines (ajusta según tu ESP32-C3)
#define BTN_LEFT   2
#define BTN_RIGHT  5
#define BTN_UP     0
#define BTN_DOWN   4
#define BTN_ACTION 13 // Disparo + Focus

// Constantes estilo Touhou
const int POC_LINE_Y = 34; // Línea de auto-recolección (Point of Collection)

bool tou = true;

struct Bulletou {
  float x, y, vx, vy;
  bool grazed;
  bool active;
};

struct Enemytou {
  float x, y, vx, vy;
  int hp;
  int type; // 0: Hada lateral, 1: Hada central
  unsigned long lastShot;
  bool active;
};

struct Item {
  float x, y, vy;
  int type; // 0: Power (P), 1: Point (+)
  bool magnet;
  bool active;
};

// Pools de memoria
const int MAX_Enemytou_BulletouS = 60;
const int MAX_PLAYER_BulletouS = 18;
const int MAX_ENEMYTOU = 6;
const int MAX_ITEMS = 12;

Bulletou EnemytouBulletous[MAX_Enemytou_BulletouS];
Bulletou playerBulletous[MAX_PLAYER_BulletouS];
Enemytou enemiestou[MAX_ENEMYTOU];
Item items[MAX_ITEMS];

// Jugador
float playerXT = 32, playerY = 114;
int lives = 3;
int power = 10; // 10 = 1.00, max 30 = 3.00
unsigned long scoretoujj = 0;
int graze = 0;
unsigned long invulnTimer = 0;
unsigned long lastShot = 0;

// Progreso del Stage (Línea de tiempo)
enum StagePhase { WAVE_1, WAVE_2, BOSS_INTRO, BOSS_NONSPELL, BOSS_SPELLCARD, VICTORY, GAME_OVER };
StagePhase phase = WAVE_1;
unsigned long phaseTimer = 0;
unsigned long lastSpawn = 0;
int enemiestouSpawned = 0;

// Jefe
float bossX = 32, bossY = -10;
float bossDir = 0.45;
int bossMaxHP = 180;
int bossHP = 180;
float patternAngle = 0;
unsigned long lastBossShot = 0;

void spawnEnemytouBulletou(float x, float y, float angle, float speed) {
  for (int i = 0; i < MAX_Enemytou_BulletouS; i++) {
    if (!EnemytouBulletous[i].active) {
      EnemytouBulletous[i] = {x, y, cos(angle) * speed, sin(angle) * speed, false, true};
      break;
    }
  }
}

void spawnPlayerBulletou(float x, float y) {
  for (int i = 0; i < MAX_PLAYER_BulletouS; i++) {
    if (!playerBulletous[i].active) {
      playerBulletous[i] = {x, y, 0, -3.8, false, true};
      break;
    }
  }
}

void spawnItem(float x, float y, int type) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (!items[i].active) {
      items[i] = {x, y, -1.2, type, false, true}; // Salta hacia arriba primero
      break;
    }
  }
}

void clearEnemytouBulletous(bool convertToPoints) {
  for (int i = 0; i < MAX_Enemytou_BulletouS; i++) {
    if (EnemytouBulletous[i].active) {
      if (convertToPoints) scoretoujj += 10;
      EnemytouBulletous[i].active = false;
    }
  }
}

void resetStage() {
  playerXT = 32; playerY = 114;
  lives = 3; power = 10; scoretoujj = 0; graze = 0;
  bossHP = bossMaxHP; bossX = 32; bossY = -10;
  enemiestouSpawned = 0;
  for (int i = 0; i < MAX_Enemytou_BulletouS; i++) EnemytouBulletous[i].active = false;
  for (int i = 0; i < MAX_PLAYER_BulletouS; i++) playerBulletous[i].active = false;
  for (int i = 0; i < MAX_ENEMYTOU; i++) enemiestou[i].active = false;
  for (int i = 0; i < MAX_ITEMS; i++) items[i].active = false;
  phase = WAVE_1;
  phaseTimer = millis();
}

void Tou() {
  pinMode(BTN_LEFT, INPUT_PULLUP);
  pinMode(BTN_RIGHT, INPUT_PULLUP);
  pinMode(BTN_UP, INPUT_PULLUP);
  pinMode(BTN_DOWN, INPUT_PULLUP);
  pinMode(BTN_ACTION, INPUT_PULLUP);

  Wire.begin(14, 12);
  Wire.setClock(400000);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.setRotation(1); // 64x128
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  phaseTimer = millis();
}

void updateStageTimeline() {
  unsigned long now = millis();

  // OLEADA 1: Hadas cruzando horizontalmente
  if (phase == WAVE_1) {
    if (enemiestouSpawned < 6 && now - lastSpawn > 900) {
      lastSpawn = now;
      for (int i = 0; i < MAX_ENEMYTOU; i++) {
        if (!enemiestou[i].active) {
          bool left = (enemiestouSpawned % 2 == 0);
          enemiestou[i] = {left ? 2.0f : 61.0f, 22.0f + (enemiestouSpawned % 3) * 8, left ? 0.65f : -0.65f, 0.15f, 2, 0, now, true};
          enemiestouSpawned++;
          break;
        }
      }
    }
    if (enemiestouSpawned >= 6 && now - lastSpawn > 3500) {
      phase = WAVE_2;
      enemiestouSpawned = 0;
    }
  }
  // OLEADA 2: Hadas que bajan y disparan en abanico
  else if (phase == WAVE_2) {
    if (enemiestouSpawned < 4 && now - lastSpawn > 1300) {
      lastSpawn = now;
      for (int i = 0; i < MAX_ENEMYTOU; i++) {
        if (!enemiestou[i].active) {
          float spawnX = 14 + (enemiestouSpawned * 12);
          enemiestou[i] = {spawnX, 12.0f, 0, 0.45f, 2, 1, now, true};
          enemiestouSpawned++;
          break;
        }
      }
    }
    if (enemiestouSpawned >= 4 && now - lastSpawn > 4000) {
      phase = BOSS_INTRO;
      phaseTimer = now;
    }
  }
  // ENTRADA DEL JEFE
  else if (phase == BOSS_INTRO) {
    if (bossY < 24) bossY += 0.5;
    if (now - phaseTimer > 2000) {
      phase = BOSS_NONSPELL;
    }
  }
  // FASE 1 DEL JEFE (Non-Spell)
  else if (phase == BOSS_NONSPELL) {
    bossX += bossDir;
    if (bossX < 12 || bossX > 52) bossDir = -bossDir;

    if (now - lastBossShot > 160) {
      lastBossShot = now;
      spawnEnemytouBulletou(bossX, bossY + 4, patternAngle, 1.15);
      spawnEnemytouBulletou(bossX, bossY + 4, patternAngle + PI, 1.15);
      patternAngle += 0.38;
    }

    // Cambio a Spell Card al 50% de vida
    if (bossHP <= bossMaxHP / 2) {
      clearEnemytouBulletous(true); // Cancela balas y da puntos
      phase = BOSS_SPELLCARD;
      phaseTimer = now;
    }
  }
  // FASE 2 DEL JEFE (Spell Card)
  else if (phase == BOSS_SPELLCARD) {
    bossX += bossDir * 1.2;
    if (bossX < 10 || bossX > 54) bossDir = -bossDir;

    if (now - lastBossShot > 450) {
      lastBossShot = now;
      for (int i = 0; i < 10; i++) {
        spawnEnemytouBulletou(bossX, bossY + 4, patternAngle + (i * TWO_PI / 10), 1.05);
      }
      float aim = atan2(playerY - bossY, playerXT - bossX);
      spawnEnemytouBulletou(bossX, bossY + 4, aim, 1.55);
      patternAngle += 0.22;
    }
  }
}

void Tou_Game() {

 if (tou == true) {

 Tou();
 tou = false;

 }

  display.clearDisplay();

  if (phase == VICTORY || phase == GAME_OVER) {
    display.setCursor(6, 40);
    display.print(phase == VICTORY ? "STAGE CLEAR" : "GAME OVER");
    display.setCursor(4, 58);
    display.print("Pts:"); display.print(scoretoujj);
    display.setCursor(4, 70);
    display.print("Grz:"); display.print(graze);
    display.setCursor(4, 90);
    display.print("Pulsa Accion");
    display.display();

    if (!digitalRead(BTN_ACTION)) {
      delay(300);
      resetStage();
    }
    return;
  }

  // 1. Movimiento y Focus
  bool focusMode = !digitalRead(BTN_ACTION);
  float speed = focusMode ? 0.75 : 1.7;

  if (!digitalRead(BTN_LEFT) && playerXT > 3) playerXT -= speed;
  if (!digitalRead(BTN_RIGHT) && playerXT < 60) playerXT += speed;
  if (!digitalRead(BTN_UP) && playerY > 14) playerY -= speed;
  if (!digitalRead(BTN_DOWN) && playerY < 124) playerY += speed;

  // Disparo según nivel de Power
  if (focusMode && millis() - lastShot > 130) {
    lastShot = millis();
    spawnPlayerBulletou(playerXT, playerY - 3);
    if (power >= 20) {
      // Disparos laterales (Options), más cerrados en Focus
      float offset = focusMode ? 3.5 : 6.0;
      spawnPlayerBulletou(playerXT - offset, playerY);
      spawnPlayerBulletou(playerXT + offset, playerY);
    }
  }

  // 2. Actualizar línea temporal del Stage
  updateStageTimeline();

  // 3. Dibujar Línea de Recolección (POC) punteada
  for (int x = 0; x < 64; x += 4) {
    display.drawPixel(x, POC_LINE_Y, SSD1306_WHITE);
  }

  // 4. Actualizar Enemigos (Hadas)
  for (int i = 0; i < MAX_ENEMYTOU; i++) {
    if (!enemiestou[i].active) continue;
    enemiestou[i].x += enemiestou[i].vx;
    enemiestou[i].y += enemiestou[i].vy;

    if (enemiestou[i].x < -4 || enemiestou[i].x > 68 || enemiestou[i].y > 128) {
      enemiestou[i].active = false;
      continue;
    }

    // Disparo de hadas
    if (millis() - enemiestou[i].lastShot > (enemiestou[i].type == 0 ? 1100 : 850)) {
      enemiestou[i].lastShot = millis();
      float aim = atan2(playerY - enemiestou[i].y, playerXT - enemiestou[i].x);
      spawnEnemytouBulletou(enemiestou[i].x, enemiestou[i].y, aim, 1.25);
      if (enemiestou[i].type == 1) {
        spawnEnemytouBulletou(enemiestou[i].x, enemiestou[i].y, aim - 0.25, 1.25);
        spawnEnemytouBulletou(enemiestou[i].x, enemiestou[i].y, aim + 0.25, 1.25);
      }
    }

    // Dibujar Hada (rombo con alas)
    display.drawCircle((int)enemiestou[i].x, (int)enemiestou[i].y, 2, SSD1306_WHITE);
    display.drawFastHLine((int)enemiestou[i].x - 4, (int)enemiestou[i].y, 9, SSD1306_WHITE);
  }

  // 5. Dibujar Jefe y anuncio de Spell Card
  if (phase >= BOSS_INTRO) {
    int hpWidth = map(bossHP, 0, bossMaxHP, 0, 60);
    display.drawRect(2, 10, 60, 3, SSD1306_WHITE);
    display.fillRect(2, 10, hpWidth, 3, SSD1306_WHITE);

    display.drawRect((int)bossX - 4, (int)bossY - 3, 9, 7, SSD1306_WHITE);
    display.fillRect((int)bossX - 1, (int)bossY - 1, 3, 3, SSD1306_WHITE);

    if (phase == BOSS_SPELLCARD && millis() - phaseTimer < 1800) {
      display.setCursor(4, 42);
      display.print("SPELL CARD!");
    }
  }

  // 6. Actualizar y dibujar Ítems (P y +)
  bool autoCollect = (playerY <= POC_LINE_Y);
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (!items[i].active) continue;

    if (autoCollect || (abs(items[i].x - playerXT) < 12 && abs(items[i].y - playerY) < 12)) {
      items[i].magnet = true;
    }

    if (items[i].magnet) {
      float a = atan2(playerY - items[i].y, playerXT - items[i].x);
      items[i].x += cos(a) * 2.6;
      items[i].y += sin(a) * 2.6;
    } else {
      items[i].vy += 0.04; // Gravedad
      if (items[i].vy > 1.1) items[i].vy = 1.1;
      items[i].y += items[i].vy;
    }

    if (items[i].y > 128) { items[i].active = false; continue; }

    // Dibujar ítem: cuadrado relleno = Power, hueco = Point
    if (items[i].type == 0) display.fillRect((int)items[i].x - 1, (int)items[i].y - 1, 3, 3, SSD1306_WHITE);
    else display.drawRect((int)items[i].x - 1, (int)items[i].y - 1, 3, 3, SSD1306_WHITE);

    // Recolección
//Use code with caution.
if (abs(items[i].x - playerXT) < 4 && abs(items[i].y - playerY) < 4) {
items[i].active = false;
if (items[i].type == 0 && power < 30) power += 2;
scoretoujj += 100;
}
}
// 7. Balas del Jugador
for (int i = 0; i < MAX_PLAYER_BulletouS; i++) {
if (!playerBulletous[i].active) continue;
playerBulletous[i].y += playerBulletous[i].vy;
if (playerBulletous[i].y < 12) { playerBulletous[i].active = false; continue; }
display.drawFastVLine((int)playerBulletous[i].x, (int)playerBulletous[i].y, 3, SSD1306_WHITE);
// Impacto contra Hadas
for (int e = 0; e < MAX_ENEMYTOU; e++) {
if (enemiestou[e].active && abs(playerBulletous[i].x - enemiestou[e].x) < 5 && abs(playerBulletous[i].y - enemiestou[e].y) < 4) {
playerBulletous[i].active = false;
enemiestou[e].hp--;
if (enemiestou[e].hp <= 0) {
enemiestou[e].active = false;
scoretoujj += 250;
spawnItem(enemiestou[e].x, enemiestou[e].y, random(0, 2)); // Suelta P o +
}
break;
}
}
// Impacto contra Jefe
if (playerBulletous[i].active && phase >= BOSS_NONSPELL && abs(playerBulletous[i].x - bossX) < 6 && abs(playerBulletous[i].y - bossY) < 5) {
playerBulletous[i].active = false;
bossHP--;
scoretoujj += 15;
if (bossHP <= 0) {
clearEnemytouBulletous(true);
phase = VICTORY;
}
}
}
// 8. Balas Enemigas + Graze + Hitbox
bool isInvuln = (millis() - invulnTimer < 1600);
for (int i = 0; i < MAX_Enemytou_BulletouS; i++) {
if (!EnemytouBulletous[i].active) continue;
EnemytouBulletous[i].x += EnemytouBulletous[i].vx;
EnemytouBulletous[i].y += EnemytouBulletous[i].vy;
if (EnemytouBulletous[i].x < 0 || EnemytouBulletous[i].x >= 64 || EnemytouBulletous[i].y < 12 || EnemytouBulletous[i].y >= 128) {
EnemytouBulletous[i].active = false;
continue;
}
display.fillRect((int)EnemytouBulletous[i].x, (int)EnemytouBulletous[i].y, 2, 2, SSD1306_WHITE);
float dx = abs(EnemytouBulletous[i].x - playerXT);
float dy = abs(EnemytouBulletous[i].y - playerY);
// Detección de Graze (roce cercano)
if (!EnemytouBulletous[i].grazed && dx < 4.5 && dy < 4.5) {
EnemytouBulletous[i].grazed = true;
graze++;
scoretoujj += 50;
}
// Detección de impacto directo (1x1 hitbox)
if (!isInvuln && dx < 1.3 && dy < 1.3) {
EnemytouBulletous[i].active = false;
lives--;
if (power > 10) power -= 4; // Penalización de poder al morir
invulnTimer = millis();
clearEnemytouBulletous(false);
if (lives <= 0) phase = GAME_OVER;
break;
}
}
// 9. Dibujar Jugador
if (!isInvuln || (millis() / 100) % 2 == 0) {
display.drawTriangle(playerXT, playerY - 3, playerXT - 3, playerY + 3, playerXT + 3, playerY + 3, SSD1306_WHITE);
if (focusMode) display.drawPixel((int)playerXT, (int)playerY, SSD1306_WHITE);
}
// 10. HUD Superior (Vidas y Nivel de Power)
display.setCursor(1, 1);
display.print("V:"); display.print(lives);
display.setCursor(26, 1);
display.print("P:"); display.print(power / 10.0, 1);
display.display();
}