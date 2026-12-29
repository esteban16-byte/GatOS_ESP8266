
#ifndef GD_EDITOR_H
#define GD_EDITOR_H

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

extern Adafruit_SSD1306 display;
extern void salirx();

#define EDITOR_LENGTH 100
#define EDITOR_EMPTY 0
#define EDITOR_SPIKE 1
#define EDITOR_BLOCK 2
#define EDITOR_DOUBLE 3

// Mapa del nivel
byte editorMap[EDITOR_LENGTH];

// Cursor
int editorCursor = 0;
byte editorObject = EDITOR_SPIKE;

// ------------------------------------------------
// DIBUJAR OBJETOS
// ------------------------------------------------

void editorDrawObject(int x, int y, byte type) {

  if (type == EDITOR_SPIKE) {

    display.drawLine(x, y, x + 7, y, SSD1306_WHITE);
    display.drawLine(x, y, x + 3, y - 7, SSD1306_WHITE);
    display.drawLine(x + 3, y - 7, x + 7, y, SSD1306_WHITE);
  }

  else if (type == EDITOR_BLOCK) {

    display.drawRect(x, y - 8, 8, 8, SSD1306_WHITE);
  }

  else if (type == EDITOR_DOUBLE) {

    /*display.drawLine(x, y, x + 4, y - 7, SSD1306_WHITE);
    display.drawLine(x + 4, y - 7, x + 8, y, SSD1306_WHITE);

    display.drawLine(x + 4, y, x + 8, y - 7, SSD1306_WHITE);
    display.drawLine(x + 8, y - 7, x + 12, y, SSD1306_WHITE);*/

    display.drawLine(x, y, x + 7, y, SSD1306_WHITE);
    display.drawLine(x, y, x + 3, y - 7, SSD1306_WHITE);
    display.drawLine(x + 3, y - 7, x + 7, y, SSD1306_WHITE);

    display.drawLine(x + 8, y, x + 15, y, SSD1306_WHITE);
    display.drawLine(x + 8, y, x + 11, y - 7, SSD1306_WHITE);
    display.drawLine(x + 11, y - 7, x + 15, y, SSD1306_WHITE);
  }
}

// ------------------------------------------------
// EDITOR
// ------------------------------------------------

void game_editor() {

  editorCursor = 0;
  editorObject = EDITOR_SPIKE;

  // Inicializar mapa vacío
  for (int i = 0; i < EDITOR_LENGTH; i++)
    editorMap[i] = EDITOR_EMPTY;

  const int TILE = 8;
  const int VISIBLE = 16;
  const int GROUND = 55;

  while (true) {

    display.clearDisplay();

    // --------------------------------------------
    // HUD
    // --------------------------------------------

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);
    display.print("EDITOR");

    display.setCursor(48, 0);
    display.print(editorCursor);
    display.print("/");
    display.print(EDITOR_LENGTH - 1);

    display.setCursor(96, 0);
    display.print("OBJ:");

    display.setCursor(96, 10);

    if (editorObject == EDITOR_EMPTY)
      display.print("EMPTY");

    if (editorObject == EDITOR_SPIKE)
      display.print("SPIKE");

    if (editorObject == EDITOR_BLOCK)
      display.print("BLOCK");

    if (editorObject == EDITOR_DOUBLE)
      display.print("DBL");

    // --------------------------------------------
    // VISTA DEL MAPA
    // --------------------------------------------

    int camera = editorCursor - 7;

    if (camera < 0)
      camera = 0;

    if (camera > EDITOR_LENGTH - VISIBLE)
      camera = EDITOR_LENGTH - VISIBLE;

    // Suelo
    display.drawLine(
      0, GROUND,
      127, GROUND,
      SSD1306_WHITE
    );

    // Cuadrícula
    for (int i = 0; i < VISIBLE; i++) {

      int x = i * TILE;

      display.drawLine(
        x, 20,
        x, GROUND,
        SSD1306_WHITE
      );
    }

    // Objetos
    for (int i = 0; i < VISIBLE; i++) {

      int mapIndex = camera + i;
      int x = i * TILE;

      if (mapIndex >= EDITOR_LENGTH)
        continue;

      editorDrawObject(
        x,
        GROUND,
        editorMap[mapIndex]
      );
    }

    // Cursor
    int cursorX = (editorCursor - camera) * TILE;

    display.drawRect(
      cursorX,
      20,
      TILE,
      GROUND - 20,
      SSD1306_WHITE
    );

    // --------------------------------------------
    // INSTRUCCIONES
    // --------------------------------------------

    display.setCursor(0, 57);
    display.print("< > MOVE  UP TYPE  DN SET");

    display.display();

    // --------------------------------------------
    // CONTROLES
    // --------------------------------------------

    if (digitalRead(BTN_RIGHT) == LOW) {

      if (editorCursor < EDITOR_LENGTH - 1)
        editorCursor++;

      delay(140);
    }

    if (digitalRead(BTN_LEFT) == LOW) {

      if (editorCursor > 0)
        editorCursor--;

      delay(140);
    }

    // Cambiar objeto
    if (digitalRead(BTN_UP) == LOW) {

      editorObject++;

      if (editorObject > EDITOR_DOUBLE)
        editorObject = EDITOR_EMPTY;

      delay(180);
    }

    // Colocar objeto
    if (digitalRead(BTN_DOWN) == LOW) {

      editorMap[editorCursor] = editorObject;

      delay(180);
    }

    // Salir
    if (digitalRead(0) == LOW) {

      delay(100);

      while (digitalRead(0) == LOW)
        delay(10);

      salirx();

      return;
    }

    delay(20);
  }
}

#endif
