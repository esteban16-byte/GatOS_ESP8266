/*
  GatOS Video Player - ESP8266 ESP-12F
  OLED SSD1306 128x64, I2C 0x3C
  LittleFS: archivos RAW .BIN, 128x64, 1 bit, MSB-first
  Cada fotograma ocupa exactamente 1024 bytes.

  Pines:
    UP    GPIO2  -> boton a GND
    DOWN  GPIO5  -> boton a GND
    ENTER GPIO13 -> boton a GND
    BACK  GPIO4  -> boton a GND
    OLED SDA GPIO14
    OLED SCL GPIO12

  Importante:
    GPIO2 es un pin de arranque. No mantengas UP pulsado al encender.
*/

#include <Arduino.h>
#include <Wire.h>
#include <LittleFS.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// -------------------- Pantalla --------------------
#define OLED_WIDTH   128
#define OLED_HEIGHT  64
#define OLED_ADDR    0x3C
#define OLED_RESET   -1

#define I2C_SDA      14
#define I2C_SCL      12

// -------------------- Botones --------------------
#define BTN_UP       2
#define BTN_DOWN     5
#define BTN_ENTER    13
#define BTN_BACK     4

const uint16_t DEBOUNCE_MS = 35;

struct Button {
  uint8_t pin;
  bool stableState;
  bool lastReading;
  uint32_t changedAt;
  bool pressedEvent;
};

Button buuttons[4] = {
  {BTN_UP, HIGH, HIGH, 0, false},
  {BTN_DOWN, HIGH, HIGH, 0, false},
  {BTN_ENTER, HIGH, HIGH, 0, false},
  {BTN_BACK, HIGH, HIGH, 0, false}
};

enum ButtonIndex { UP_BTN, DOWN_BTN, ENTER_BTN, BACK_BTN };

// -------------------- Video --------------------
const uint16_t FRAME_BYTES = 1024;
const uint16_t MAX_VIDEOS = 32;
uint8_t DEFAULT_FPS = 8;

struct VideoInfo {
  String path;
  String name;
  uint32_t frames;
  uint32_t size;
};

VideoInfo videos[MAX_VIDEOS];
uint16_t videoCount = 0;
int16_t selectedVideo = 0;

File videoFile;
uint8_t frameBuffer[FRAME_BYTES];

uint32_t currentFrame = 0;
uint32_t lastFrameAt = 0;
uint8_t playbackFPS = DEFAULT_FPS;
uint8_t oledContrast = 128;

bool playing = false;
bool paused = false;
bool inPlayer = false;

bool iniciogOSP = true;

enum ScreenState { LIBRARY_SCREEN, PLAYER_SCREEN };
ScreenState screenState = LIBRARY_SCREEN;

// -------------------- Utilidades --------------------
void updatebuuttons() {
  uint32_t now = millis();

  for (uint8_t i = 0; i < 4; i++) {
    buuttons[i].pressedEvent = false;
    bool reading = digitalRead(buuttons[i].pin);

    if (reading != buuttons[i].lastReading) {
      buuttons[i].lastReading = reading;
      buuttons[i].changedAt = now;
    }

    if ((now - buuttons[i].changedAt) >= DEBOUNCE_MS &&
        reading != buuttons[i].stableState) {
      buuttons[i].stableState = reading;

      if (buuttons[i].stableState == LOW) {
        buuttons[i].pressedEvent = true;
      }
    }
  }
}

bool pressed(uint8_t index) {
  return buuttons[index].pressedEvent;
}

String fileNameOnly(const String &path) {
  int slash = path.lastIndexOf('/');
  if (slash >= 0) return path.substring(slash + 1);
  return path;
}

bool hasBinExtension(String name) {
  name.toLowerCase();
  return name.endsWith(".bin");
}

void closeVideo() {
  if (videoFile) videoFile.close();
}

void showMessage(const String &line1, const String &line2 = "") {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 18);
  display.println(line1);
  if (line2.length()) {
    display.setCursor(0, 34);
    display.println(line2);
  }
  display.display();
}

// -------------------- Biblioteca LittleFS --------------------
void scanVideos() {
  videoCount = 0;

  Dir dir = LittleFS.openDir("/");
  while (dir.next() && videoCount < MAX_VIDEOS) {
    String name = dir.fileName();

    if (!hasBinExtension(name)) continue;

    String path = name.startsWith("/") ? name : "/" + name;
    File f = LittleFS.open(path, "r");
    if (!f) continue;

    uint32_t fileSize = f.size();
    f.close();

    // Solo aceptar archivos RAW completos.
    if (fileSize < FRAME_BYTES || (fileSize % FRAME_BYTES) != 0) {
      continue;
    }

    videos[videoCount].path = path;
    videos[videoCount].name = fileNameOnly(path);
    videos[videoCount].size = fileSize;
    videos[videoCount].frames = fileSize / FRAME_BYTES;
    videoCount++;
  }

  if (selectedVideo >= (int16_t)videoCount) {
    selectedVideo = videoCount ? videoCount - 1 : 0;
  }
}

void drawLibrary() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.setCursor(0, 0);
  display.print(F("GatOS VIDEO PLAYER"));
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

  if (videoCount == 0) {
    display.setCursor(0, 23);
    display.println(F("No hay videos RAW."));
    display.setCursor(0, 36);
    display.println(F("Copia archivos .bin"));
    display.setCursor(0, 47);
    display.println(F("128x64 / 1 bit"));
  } else {
    display.setCursor(0, 14);
    display.print(F("Videos: "));
    display.print(videoCount);

    int first = selectedVideo - 1;
    if (first < 0) first = 0;

    for (uint8_t row = 0; row < 3; row++) {
      int index = first + row;
      if (index >= videoCount) break;

      int y = 27 + row * 11;
      if (index == selectedVideo) {
        display.fillRect(0, y - 1, 128, 10, SSD1306_WHITE);
        display.setTextColor(SSD1306_BLACK);
      } else {
        display.setTextColor(SSD1306_WHITE);
      }

      display.setCursor(3, y);
      String label = videos[index].name;
      if (label.length() > 20) label = label.substring(0, 20);
      display.print(label);
    }

    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 57);
    //display.print(F("ENTER: abrir  UP/DN: mover"));
  }

  display.display();
}

// -------------------- Reproduccion --------------------
bool openSelectedVideo() {
  if (videoCount == 0 || selectedVideo < 0 ||
      selectedVideo >= videoCount) return false;

  closeVideo();
  videoFile = LittleFS.open(videos[selectedVideo].path, "r");

  if (!videoFile) {
    showMessage(F("No se pudo abrir"), videos[selectedVideo].name);
    delay(900);
    return false;
  }

  currentFrame = 0;
  playing = true;
  paused = false;
  inPlayer = true;
  screenState = PLAYER_SCREEN;
  lastFrameAt = millis();
  return true;
}

bool readFrame(uint32_t frameIndex) {
  if (!videoFile) return false;

  uint32_t offset = frameIndex * (uint32_t)FRAME_BYTES;
  if (!videoFile.seek(offset, SeekSet)) return false;

  int bytesRead = videoFile.read(frameBuffer, FRAME_BYTES);
  return bytesRead == FRAME_BYTES;
}

void drawCurrentFrame() {
  if (!readFrame(currentFrame)) {
    playing = false;
    paused = false;
    showMessage(F("Error leyendo frame"), F("Revisa el archivo BIN"));
    delay(900);
    closeVideo();
    inPlayer = false;
    screenState = LIBRARY_SCREEN;
    drawLibrary();
    return;
  }

  display.clearDisplay();
  display.drawBitmap(0, 0, frameBuffer, OLED_WIDTH, OLED_HEIGHT,
                     SSD1306_WHITE);

  if (paused) {
    display.fillRect(0, 0, 45, 12, SSD1306_BLACK);
    display.drawRect(0, 0, 45, 12, SSD1306_WHITE);
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(4, 2);
    display.print(F("PAUSA"));
     display.setCursor(36, 2);
    display.print(DEFAULT_FPS);
  }

  display.display();
}

void stopPlayback() {
  playing = false;
  paused = false;
  inPlayer = false;
  closeVideo();
  screenState = LIBRARY_SCREEN;
  drawLibrary();
}

void advanceFrame(int32_t delta) {
  if (videoCount == 0 || selectedVideo < 0) return;

  uint32_t totalFrames = videos[selectedVideo].frames;
  if (totalFrames == 0) return;

  int64_t next = (int64_t)currentFrame + delta;
  if (next < 0) next = 0;
  if (next >= totalFrames) next = totalFrames - 1;

  currentFrame = (uint32_t)next;
  lastFrameAt = millis();
  drawCurrentFrame();
}

void handlePlayerbuuttons() {
  if (pressed(BACK_BTN)) {
    stopPlayback();
    return;
  }

  if (pressed(ENTER_BTN)) {
    paused = !paused;
    playing = !paused;
    lastFrameAt = millis();
    drawCurrentFrame();
  }

  if (pressed(UP_BTN)) {
    DEFAULT_FPS = (DEFAULT_FPS + 4);
    if (DEFAULT_FPS > 12) {DEFAULT_FPS = 4;}
    advanceFrame(1);
  }

  if (pressed(DOWN_BTN)) {
     DEFAULT_FPS = (DEFAULT_FPS - 4);
    if (DEFAULT_FPS < 4) {DEFAULT_FPS = 12;}
    advanceFrame(-1);
  }
}

void updatePlayback() {
  if (!inPlayer || !playing || paused) return;

  uint32_t interval = 1000UL / max((uint8_t)1, DEFAULT_FPS);
  uint32_t now = millis();

  if (now - lastFrameAt >= interval) {
    lastFrameAt += interval;

    uint32_t totalFrames = videos[selectedVideo].frames;
    if (currentFrame + 1 >= totalFrames) {
      currentFrame = 0; // Repetir en bucle.
    } else {
      currentFrame++;
    }

    drawCurrentFrame();
  }
}

// -------------------- Inicio --------------------
void setupbuuttons() {
  for (uint8_t i = 0; i < 4; i++) {
    pinMode(buuttons[i].pin, INPUT_PULLUP);
    buuttons[i].stableState = digitalRead(buuttons[i].pin);
    buuttons[i].lastReading = buuttons[i].stableState;
    buuttons[i].changedAt = millis();
  }
}

void setupgOSP() {
  Serial.begin(115200);
  delay(150);

  setupbuuttons();

  Wire.begin(I2C_SDA, I2C_SCL);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println(F("No se encontro la OLED SSD1306."));
    while (true) delay(100);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(15, 25);
  display.println(F("GatOS Video Player"));
  display.display();
 
  display.ssd1306_command(0x81);
  display.ssd1306_command(oledContrast);

  if (!LittleFS.begin()) {
    showMessage(F("Error montando"), F("LittleFS"));
    Serial.println(F("LittleFS.begin() fallo"));
    while (true) delay(100);
  }

  Serial.println();
  Serial.println(F("GatOS Video Player"));
  FSInfo fsInfo;
  if (LittleFS.info(fsInfo)) {
    Serial.printf("LittleFS total: %u bytes\n", fsInfo.totalBytes);
    Serial.printf("LittleFS usado: %u bytes\n", fsInfo.usedBytes);
  }

  scanVideos();
  delay(500);
  drawLibrary();
}

// -------------------- Bucle principal --------------------
void loopgOSP() {

 if (iniciogOSP == true) {
  setupgOSP();
  iniciogOSP = false;
 }

 /*if (digitalRead(BTN_BACK) == LOW) {
             pongInitialized = false;
             currentMenu = MAIN_MENU;
             delay(500);
             enMenu = true;
            }*/

  updatebuuttons();

  if (screenState == LIBRARY_SCREEN) {
    if (pressed(UP_BTN) && videoCount > 0) {
      selectedVideo--;
      if (selectedVideo < 0) selectedVideo = videoCount - 1;
      drawLibrary();
    }

    if (pressed(DOWN_BTN) && videoCount > 0) {
      selectedVideo++;
      if (selectedVideo >= videoCount) selectedVideo = 0;
      drawLibrary();
    }

    if (pressed(ENTER_BTN) && videoCount > 0) {
      if (openSelectedVideo()) {
        drawCurrentFrame();
      }
    }

    if (pressed(BACK_BTN)) {
      scanVideos();
      drawLibrary();
    }
  } else {
    handlePlayerbuuttons();
    updatePlayback();
  }

  yield();
}
