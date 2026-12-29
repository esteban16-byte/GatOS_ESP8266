
#include "images.h"

#define BTN 13       // GPIO2: boton a GND
#define BUZZER 5    // GPIO5: buzzer

#define DEMO_DURATION 3000

float zidx[4];
int prazan[4];

int razmak = 32;
int sirinaProlaza = 30;

int scorefl = 0;
int stis = 0;

float fx = 30.00;
float fy = 22.00;

int smjer = 0;

unsigned long trenutno = 0;

int igra = 0;
int sviraj = 0;

unsigned long ton = 0;

bool inicioFl = true; 

// DIBUJAR IMAGENES XBM
void drawXbm(int x, int y, int w, int h, const uint8_t *bitmap) {

  int bytesPerRow = (w + 7) / 8;

  for (int j = 0; j < h; j++) {
    for (int i = 0; i < w; i++) {

      int byteIndex = j * bytesPerRow + (i / 8);

      uint8_t byte = pgm_read_byte(&bitmap[byteIndex]);

      if (byte & (1 << (i % 8))) {
        display.drawPixel(x + i, y + j, SSD1306_WHITE);
      }
    }
  }
}


// REINICIAR TUBERIAS
void resetPipes() {

  for (int i = 0; i < 4; i++) {

    zidx[i] = 128 + ((i + 1) * razmak);

    prazan[i] = random(8, 32);
  }
}

// CONFIGURACION
void setupfl() {

  Serial.begin(115200);

  pinMode(BTN, INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(BUZZER, LOW);

  display.clearDisplay();
  display.display();

  randomSeed(analogRead(A0));

  resetPipes();
}


// BUCLE PRINCIPAL
void loopfl() {

  if (inicioFl == true) {

setupfl();
delay(100);
inicioFl = false;

}

  display.clearDisplay();


  // PANTALLA INICIAL
  if (igra == 0) {

    drawXbm(0, 0, 128, 64, pozadina);

    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(2);
    display.setCursor(0, 4);
    display.print("Flappy");

    drawXbm(20, 32, 14, 9, ptica);

    display.setTextSize(1);
    display.setCursor(0, 44);
    display.print("D4 to start");

    if (digitalRead(BTN) == LOW) {

      igra = 1;
      stis = 1;
      scorefl = 0;
      fx = 30.0;
      fy = 22.0;
      smjer = 0;
      resetPipes();
    }
  }


  // JUEGO
  else if (igra == 1) {

    // FONDO
    drawXbm(0, 0, 128, 64, pozadina);

    // PUNTUACION
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(4, 4);
    display.print(scorefl);


    // BOTON
    if (digitalRead(BTN) == LOW) {

      if (stis == 0) {

        smjer = 1;
        sviraj = 1;

        stis = 1;

        ton = millis();
        trenutno = millis();
      }

    } else {

      stis = 0;
    }


    // TUBERIAS
    for (int j = 0; j < 4; j++) {

      display.fillRect(zidx[j], 0, 6, 64, SSD1306_WHITE);

      display.fillRect(
        zidx[j],
        prazan[j],
        6,
        sirinaProlaza,
        SSD1306_BLACK
      );
    }


    // PAJARO
    drawXbm(fx, fy, 14, 9, ptica);


    // MOVIMIENTO DE TUBERIAS
    for (int j = 0; j < 4; j++) {

      zidx[j] -= 0.8;

      if (zidx[j] < -7) {

        scorefl++;

        prazan[j] = random(8, 32);

        zidx[j] = 128;
      }
    }


    // DURACION DEL SALTO
    if (millis() - trenutno > 300) {
      smjer = 0;
    }

    if (millis() - ton > 100) { //40
      sviraj = 0;
    }


    // GRAVEDAD
    if (smjer == 0) {
      fy += 1;
    } else {
      fy -= 1;
    }


    // SONIDO
    digitalWrite(BUZZER, sviraj);


    // COLISION CON LOS BORDES
    bool gameOver = false;

    if (fy > 63 || fy < 0) {
      gameOver = true;
    }


    // COLISION CON TUBERIAS
    for (int m = 0; m < 4; m++) {

      if (zidx[m] <= fx + 7 && fx + 7 <= zidx[m] + 6) {

        if (fy < prazan[m] ||
            fy + 8 > prazan[m] + sirinaProlaza) {

          gameOver = true;
        }
      }
    }


    // GAME OVER
    if (gameOver) {

      igra = 0;

      fy = 22;
      fx = 30;
      scorefl = 0;
      smjer = 0;
      stis = 1;

      digitalWrite(BUZZER, HIGH);
      delay(100);
      digitalWrite(BUZZER, LOW);

      resetPipes();
    }


    // BORDE
    display.drawRect(0, 0, 128, 64, SSD1306_WHITE);
  }


  // ACTUALIZAR OLED
  display.display();
  delay(20); // limita la velocidad de refresco y estabiliza el juego
}
