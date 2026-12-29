/*
 * GatOS.8 ESP8266
 * ------------------------------------------------------------
 * Es un "pequeño" menu hecho para esp8266 como para esp32
 * 
 * Eres libre de modificarlo o mejorarlo pero si lo vas a publicar deja los creditos
 * correspondientes pls
 * ------------------------------------------------------------
 */

#include <ESP8266WiFi.h>

#include <ESP8266Eyes.h>

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "ABlocks_DS3231rtc.h"
#include <NTPClient.h>
#include <WiFiUdp.h>
#include <EEPROM.h>
#include <time.h>
#include <SoftwareSerial.h>
#include <LittleFS.h>

#include "extras.h"
#include "pong.h"
#include "music.h"
#include "3d.h"
#include "bad_apple.h"
#include "Snake.h"
#include "SpaceX.h"
#include "FlapppyBird.h"
#include "Arkanoid.h"
#include "stopwatch.h"
#include "calendar.h"
#include "Tetris.h"
#include "Dino.h"
#include "PacMan.h"
#include "SpaceInvader.h"
#include "Asteroid.h"
#include "Tank.h"
#include "GDEditor.h"
#include "GeometryD.h"
#include "Tou.h"
#include "GYRacer.h"
#include "gOS_Player.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

// Botones
#define BTN_UP     2
#define BTN_DOWN   5
#define BTN_ENTER  13
#define BTN_BACK  4
#define BUZZER  20

#define MAIN_COUNT 5
#define SUB_COUNT 4

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

ESP8266Eyes Eyes;

// Variables menú
uint8_t selected = 0;
uint8_t selecting = 0;
uint8_t submenuSelected = 0;
uint8_t setrotate = 0;
int8_t entered = -1;

unsigned long lastButton = 0;
const unsigned long debounce = 185; //140

unsigned long tiempo1 = 0;
unsigned long tiempo2 = 0;

bool pongInitialized = false;
bool RXInitialized = false;
bool musicInitialized = false;
bool connect2 = true;
bool invertdis = false;
bool inicio = false;
bool RelojMode = false;
bool Noti = false;
bool enMenu =true;
bool inicioser = true;
bool LDMO = false;
bool apagatexd = false;
bool noapagarte = true;

uint8_t CX = 116;

uint8_t SeO = 4;

uint8_t TimerA = 0;

uint8_t ShowImage = 0;

String s_hora;
DS3231rtc rtc;

String Notiln1;
String Notiln2;

String menserial;

String s_horas;

double punteroR;
double punteroSM;

WiFiUDP ntp_conUDP;
NTPClient ntp_client(ntp_conUDP,"pool.ntp.org",0);

//const char espwifi_ssid[]="chinolays";
//const char espwifi_pass[]="12345678";
const char espwifi_ssid[]="ESTEBAN";
const char espwifi_pass[]="leito1214";
unsigned long espwifi_reconnect_last_time = 0;

// ===== MENÚS =====
const char* menuItems[] = {
  "Games",
  "Media",
  "Tools",
  "Settings",
  "About"
};

const char* gamesItems[] = {
  "Pong",
  "3D",
  "Snake",
  "Flappy",
  "SpaceXd",
  "Arkanoid",
  "Tetris",
  "Dino",
  "Pacman",
  "SpaceInvader",
  "Asteroid",
  "Tank",
  "Geometry D"
  "GDEditor",
  "Touhou",
  "GYRacer"
};

const char* musicItems[] = {
  "gOS_Video Pl...",
  "--------------",
  "Back On Track M",
  "Animation.h"
};

const char* toolsItems[] = {
  "Cube 3D",
  "Cronometro",
  "Wifi",
  "Serial",
  "Linterna",
  "Calculator",
  "Calendar",
  "Galeria",
  "Notas",
  "Borrar LFS"
  //"notifica"
};

const char* settingsItems[] = {
  "Invert Display",
  "Rotate Display",
  "LDM",
  "Theme",
  "<Apagar>"
};

const char* infoItems[] = {
  "Credits",
  "Info"
};

const char* prueba1[] = {
  "hola",
  "Info"
};

const uint8_t itemCount = sizeof(menuItems) / sizeof(menuItems[0]);
const uint8_t gamesCount = sizeof(gamesItems) / sizeof(gamesItems[0]);
const uint8_t musicCount = sizeof(musicItems) / sizeof(musicItems[0]);
const uint8_t toolsCount = sizeof(toolsItems) / sizeof(toolsItems[0]);
const uint8_t settingsCount = sizeof(settingsItems) / sizeof(settingsItems[0]);
const uint8_t infoCount = sizeof(infoItems) / sizeof(infoItems[0]);
const uint8_t prueba1Count = sizeof(prueba1) / sizeof(prueba1[0]);

const uint8_t visibleItems = 4;
int firstItem = 0;

// ===== ESTADOS =====
enum MenuState {
  MAIN_MENU,
  GAMES_MENU,
  MUSIC_MENU,
  TOOLS_MENU,
  SETTINGS_MENU,
  APP_SCREEN,
  INFO_MENU,
  PRUEBA1_MENU
};

MenuState currentMenu = MAIN_MENU;
MenuState previousMenu = MAIN_MENU;

void gato() {
  display.drawBitmap(0, 0, GAto, 128, 64, WHITE);
  display.drawBitmap(121, 56, coraz, 5, 5, WHITE);
}

void eyes() {

Eyes.wakeup();
    delay(500);

    Eyes.blink();
    delay(700);

    Eyes.happy();
    delay(500);

}

void Reloj(){

 drawTopBar();

display.setCursor(4, 4);

if (WiFi.status() != WL_CONNECTED) {
    display.drawCircle(94, 5, 4, SSD1306_WHITE);
    //display.print(String((millis()/1000)/60)+String(":")+String(millis()/1000));
 } else {
    display.fillCircle(94, 5, 4, SSD1306_WHITE);
    display.print(s_horas);
 display.print(String((millis()/1000)/60)+String(":")+String(millis()/1000));
display.display();
delay(500);
}
}

void Cronoxd() {

 drawTopBar();
 
 if (Crono == false) {
          display.clearDisplay();
          display.setTextSize(2);
          display.setCursor(4, 4);
          display.print("Cronometro");

          display.setTextSize(1);
          display.setCursor(4, 28);
          display.print((millis()-time_timer)/1000);
          display.display();
          delay(500);
  }

if (Crono == true) {

  time_timer=millis();
  }

if (digitalRead(BTN_ENTER) == LOW) {


if (Crono == true) {

  Crono = false;
  }

if (Crono == false) {


  Crono = true;

  }

}
} 

void espwifi_check() {
    if (WiFi.status() != WL_CONNECTED) {
        if( (millis() - espwifi_reconnect_last_time) >= 5000) {
            espwifi_reconnect_last_time = millis();
            WiFi.reconnect();
        }
    }
}

void espwifi_setup(){
	WiFi.mode(WIFI_STA);
	WiFi.begin(espwifi_ssid,espwifi_pass);
	unsigned long wc = millis();
	while ( (WiFi.status() != WL_CONNECTED) && ( (millis()-wc) < 10000) ) delay(250);
}

void mostrarReloj() {

  struct tm tiempo;

  display.setTextSize(1);

  if (getLocalTime(&tiempo)) {

    char hora[10];

    strftime(hora, sizeof(hora), "%H:%M", &tiempo);

    display.setCursor(91, 2);
    display.print(hora);

  } else {

    display.setCursor(94, 2);
    display.print("--:--");
  }
}

void drawDock() {

  display.fillRoundRect(27, 55, 74, 9, SSD1306_WHITE, SSD1306_WHITE);
  
  punteroSM++;

  // Iconos
  display.setTextColor(SSD1306_BLACK);
  display.setTextSize(1);

  display.setCursor(33, 56);
  display.print("D"); //g

  display.setCursor(48, 56);
  display.print("4"); //m

  display.setCursor(63, 56);
  display.print("D"); //t

  display.setCursor(78, 56);
  display.print("J"); //s

if (punteroSM >= 2) {

  display.setCursor(91, 56);
  display.print("*");

}

if (punteroSM <= 2) {

  display.setCursor(91, 56);
  display.print("+");

}

if (punteroSM == 4) {
  punteroSM = 0;
 }

}

// ===== BARRA SUPERIOR =====
void drawTopBar() {

 if (theme == 0) {

  display.fillRect(0, 0, 128, 12, SSD1306_WHITE);

  display.setTextColor(SSD1306_BLACK);
  display.setTextSize(1);

  display.setCursor(2, 2);
  display.print("GatOS.8");

  display.setCursor(52, 2);

  if (WiFi.status() != WL_CONNECTED) {
    display.drawCircle(94, 5, 4, SSD1306_BLACK);
    //display.print(String((millis()/1000)/60)+String(":")+String(millis()/1000));
  } else {
    display.fillCircle(94, 5, 4, SSD1306_BLACK);
    display.print(s_horas);
  }

  if (connect2) {
    display.fillCircle(104, 5, 3, SSD1306_BLACK);
  } else {
    display.drawCircle(104, 5, 3, SSD1306_BLACK);
  }

  display.drawRect(111, 2, 14, 6, SSD1306_BLACK);
  display.fillRect(111, 3, 8, 4, SSD1306_BLACK);
  display.fillRect(125, 4, 1, 2, SSD1306_BLACK);

 }

 if (theme == 1) {

  display.fillRoundRect(0, 0, 128, 9, 2, SSD1306_WHITE);

  display.setTextSize(1);
  display.setTextColor(SSD1306_BLACK);

  //display.setCursor(3, 1);
  //display.print("G");

  display.setCursor(4, 1);
  display.print("GatOS");

  display.setCursor(40, 1);
  display.print("File");

  display.setCursor(70, 1);
  display.print("Edit");

   if (WiFi.status() != WL_CONNECTED) {
    /*display.drawCircle(113, 4, 2, SSD1306_BLACK);
    display.setCursor(94, 2);*/
    display.print("--:--");
  } else {
    //display.fillCircle(113, 4, 2, SSD1306_BLACK);
    mostrarReloj();
  }
  // Indicador de estado
 

 }

 if (theme == 2) {
  display.fillRect(0, 0, 128, 10, SSD1306_WHITE);

  display.setTextColor(SSD1306_BLACK);
  display.setTextSize(1);

  display.setCursor(3, 1);
  display.print("GATOS://SYSTEM");

  display.setCursor(103, 1);
  display.print("[OK]");
 }
}

// ===== MENÚ PRINCIPAL =====
void drawMenu() {

 if (theme == 0) {
  display.clearDisplay();

  drawTopBar();
  gato();

  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.drawRect(0, 16, 128, 48, SSD1306_WHITE);

  for (uint8_t i = 0; i < itemCount; i++) {
    int y = 20 + (i * 8);

    if (i == selected) {
      display.fillRect(4, y, CX, 7, SSD1306_WHITE);

      display.setTextColor(SSD1306_BLACK);
      display.setCursor(4, y);
      display.print("> ");
      display.print(menuItems[i]);
    } else {
      display.setTextColor(SSD1306_WHITE);
      display.setCursor(4, y);
      display.print(menuItems[i]);
    }
  }

 }

 if (theme == 1) {

 display.clearDisplay();

  drawTopBar();

  // Ventana
  display.drawRoundRect(2, 11, 124, 43, 3, SSD1306_WHITE);

  // Botones de ventana
  display.fillCircle(9, 16, 2, SSD1306_WHITE);
  if (connect2) {
    display.fillCircle(16, 16, 2, SSD1306_WHITE);
  } else {
    display.drawCircle(16, 16, 2, SSD1306_WHITE);
  }
  
  if (WiFi.status() != WL_CONNECTED) {
    display.fillCircle(23, 16, 2, SSD1306_WHITE);
  } else {
    display.drawCircle(23, 16, 2, SSD1306_WHITE);
  }
  

  display.setTextColor(SSD1306_WHITE);
  display.setCursor(34, 15);
  display.print("Desktop");

  for (uint8_t i = 0; i < MAIN_COUNT; i++) {

    int y = 22 + (i * 6);

    if (selected == i) {

      //display.fillRect(5, y - 0, 116, 7, SSD1306_WHITE);

      //display.setTextColor(SSD1306_BLACK);
      display.setCursor(8, y);
      display.print("- ");
      //display.drawPixel(8, y, WHITE);
      //display.drawPixel(8, y + 1, WHITE);
      //display.drawPixel(8, y + 2, WHITE);
      display.print(menuItems[i]);

    } else {

      display.setTextColor(SSD1306_WHITE);
      display.setCursor(8, y);
      display.print(menuItems[i]);
    }
  }

  drawDock();

 }
 
 if (theme == 2) {
  display.clearDisplay();

  drawTopBar();

  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.setCursor(3, 12);
  display.print("ROOT TERMINAL");

  display.drawFastHLine(3, 21, 122, SSD1306_WHITE);

  for (uint8_t i = 0; i < MAIN_COUNT; i++) {

    int y = 24 + i * 7;

    if (selected == i) {

      display.fillRect(2, y - 1, 124, 8, SSD1306_WHITE);

      display.setTextColor(SSD1306_BLACK);
      display.setCursor(5, y);

      display.print(">> ");
      display.print(menuItems[i]);

    } else {

      display.setTextColor(SSD1306_WHITE);
      display.setCursor(5, y);

      display.print("   ");
      display.print(menuItems[i]);
    }
  }

 }

  display.display();
}

// ===== SUBMENÚ =====
void drawSubMenu(const char* title,
                 const char* items[],
                 uint8_t count,
                 uint8_t selectedItem) {

  display.clearDisplay();
  drawTopBar();

 if (theme == 0) {

 display.drawRect(0, 16, 128, 48, SSD1306_WHITE);

  display.setTextColor(SSD1306_WHITE);
  display.setCursor(16, 20);
  display.print(title);

  display.setTextColor(SSD1306_BLACK);
  display.setCursor(35, 15);
  display.print(title);

  for (uint8_t i = 0; i < visibleItems; i++) {
    int item = firstItem + i;

    if (item >= count) break;

    int y = 28 + (i * 8);

    if (item == selectedItem) {
      display.fillRect(4, y, 116, 7, SSD1306_WHITE);
      
      display.setTextColor(SSD1306_BLACK);
      display.setCursor(6, y); //6
      display.print("> ");
      display.print(items[item]);
    } else {
      display.setTextColor(SSD1306_WHITE);
      display.setCursor(6, y); //6
      display.print(items[item]);
    }
  }

 }

 if (theme == 1) {

  //display.drawRect(0, 16, 128, 48, SSD1306_WHITE);
  display.drawRoundRect(2, 12, 124, 52, 3, SSD1306_WHITE);

 /* display.setTextColor(SSD1306_WHITE);
  display.setCursor(16, 20);
  display.print(title);*/

  display.fillRoundRect(3, 13, 122, 11, 2, SSD1306_WHITE);

  // Controles
  display.fillCircle(9, 18, 2, SSD1306_BLACK);
  display.fillCircle(16, 18, 2, SSD1306_BLACK);
  display.fillCircle(23, 18, 2, SSD1306_BLACK);

  display.drawPixel(8, 17, WHITE);
  display.drawPixel(15, 17, WHITE);
  display.drawPixel(22, 17, WHITE);

  display.setTextColor(SSD1306_BLACK);
  display.setCursor(35, 15);
  display.print(title);

  for (uint8_t i = 0; i < visibleItems; i++) {
    int item = firstItem + i;

    if (item >= count) break;

    int y = 28 + (i * 8);

    if (item == selectedItem) {
      //display.fillRect(4, y, 116, 7, SSD1306_WHITE);
      display.fillRoundRect(7, y - 1, 110, 9, 2, SSD1306_WHITE);
      
      display.setTextColor(SSD1306_BLACK);
      display.setCursor(11, y); //6
      display.print("> ");
      display.print(items[item]);
    } else {
      display.setTextColor(SSD1306_WHITE);
      display.setCursor(11, y); //6
      display.print(items[item]);
    }
  }

 } 

 if (theme == 2) {
  display.clearDisplay();

  drawTopBar();

  display.setTextColor(SSD1306_WHITE);

  display.setCursor(3, 12);
  display.print("/");
  display.print(title);

  display.setCursor(3, 20);
  display.print("---------------------");

  for (uint8_t i = 0; i < count; i++) {

    int y = 27 + i * 8;

    if (selected == i) {

      display.fillRect(2, y - 1, 124, 9, SSD1306_WHITE);

      display.setTextColor(SSD1306_BLACK);
      display.setCursor(5, y);

      display.print(">> ");
      display.print(items[i]);

    } else {

      display.setTextColor(SSD1306_WHITE);
      display.setCursor(5, y);

      display.print("   ");
      display.print(items[i]);
    }
  }

 }

  display.display();
}

// ===== PANTALLA DE APP =====
void drawApp(const char* title) {

 if (theme == 0) {
  display.clearDisplay();

  drawTopBar();

  display.drawRect(4, 14, 120, 46, SSD1306_WHITE);
  display.fillRect(5, 15, 118, 8, SSD1306_WHITE);

  display.setTextColor(SSD1306_BLACK);
  display.setTextSize(1);
  display.setCursor(8, 15);
  display.print(title);

  display.fillCircle(110, 19, 3, SSD1306_BLACK);
  display.fillCircle(118, 19, 2, SSD1306_BLACK);

  display.setTextColor(SSD1306_WHITE);
  display.setCursor(8, 30);
  display.print("Loading ");
  display.println(title);

  display.setCursor(8, 42);
  display.println("please wait...");

  display.display();

 if (theme == 1) {

display.clearDisplay();

  drawTopBar();

  display.drawRoundRect(3, 13, 122, 48, 3, SSD1306_WHITE);

  // Barra superior
  display.fillRoundRect(4, 14, 120, 11, 2, SSD1306_WHITE);

  // Controles de ventana
  display.fillCircle(10, 19, 2, SSD1306_BLACK);
  display.fillCircle(17, 19, 2, SSD1306_BLACK);
  display.fillCircle(24, 19, 2, SSD1306_BLACK);

  display.setTextColor(SSD1306_BLACK);
  display.setCursor(36, 16);
  display.print(title);

  display.setTextColor(SSD1306_WHITE);

  display.setCursor(10, 33);
  display.print("Application");

  display.setCursor(10, 44);
  display.print("Running...");

  display.setCursor(10, 53);
  display.print("BACK: Close");

  display.display();

 }

 if (theme == 2) {
   display.clearDisplay();

  drawTopBar();

  display.drawRect(2, 13, 124, 48, SSD1306_WHITE);

  display.setTextColor(SSD1306_WHITE);

  display.setCursor(6, 16);
  display.print("EXEC: ");

  display.println(title);

  display.drawFastHLine(5, 26, 118, SSD1306_WHITE);

  display.setCursor(6, 31);
  display.print("> STATUS: RUNNING");

  display.setCursor(6, 41);
  display.print("> PROCESS: ACTIVE");

  display.setCursor(6, 52);
  display.print("[BACK] EXIT");

  display.display();
 }

 }
}

// ===== BOTONES =====
void handleButtons() {
  if (millis() - lastButton < debounce) return;

  // UP
  if (digitalRead(BTN_UP) == LOW) {

    if (currentMenu == MUSIC_MENU) {
      if (selected > 0) {
        selected--;
        if (selected < firstItem) {
          firstItem = selected;
        }
      }
    } else {
      uint8_t maxItems = itemCount;

      switch (currentMenu) {
        case GAMES_MENU:    maxItems = gamesCount; break;
        case TOOLS_MENU:    maxItems = toolsCount; break;
        case SETTINGS_MENU: maxItems = settingsCount; break;
        case INFO_MENU:     maxItems = infoCount; break;
        default: break;
      }

      if (selected > 0) selected--;

      if (selected < firstItem) {
        firstItem = selected;
      }
    }

    lastButton = millis();
    Preset();
  }

  // DOWN
  if (digitalRead(BTN_DOWN) == LOW) {

    if (currentMenu == MUSIC_MENU) {
      if (selected < musicCount - 1) {
        selected++;

        if (selected >= firstItem + visibleItems) {
          firstItem = selected - visibleItems + 1;
        }
      }
    } else {
      uint8_t maxItems = itemCount;

      switch (currentMenu) {
        case GAMES_MENU:    maxItems = gamesCount; break;
        case TOOLS_MENU:    maxItems = toolsCount; break;
        case SETTINGS_MENU: maxItems = settingsCount; break;
        case INFO_MENU:     maxItems = infoCount; break;
        default: break;
      }

      if (selected < maxItems - 1) selected++;

      if (selected >= firstItem + visibleItems) {
        firstItem = selected - visibleItems + 1;
      }
    }

    lastButton = millis();
    Preset();
  }

  // ENTER
  if (digitalRead(BTN_ENTER) == LOW) {
   
   //if (enMenu == true){

    if (currentMenu == MAIN_MENU) {

      previousMenu = MAIN_MENU;

      switch (selected) {
        case 0:
          currentMenu = GAMES_MENU;
          break;

        case 1:
          currentMenu = MUSIC_MENU;
          break;

        case 2:
          currentMenu = TOOLS_MENU;
          break;

        case 3:
          currentMenu = SETTINGS_MENU;
          break;

        case 4:
          currentMenu = INFO_MENU;
          break;
      }

      selected = 0;
      firstItem = 0;

    } else if (currentMenu == INFO_MENU) {

      entered = selected;
      previousMenu = INFO_MENU;
      currentMenu = APP_SCREEN;

    } else {

      entered = selected;
      previousMenu = currentMenu;
      currentMenu = APP_SCREEN;
    }

    lastButton = millis();
  //}
  Preset();
 }
}

void salirx() {

  pongInitialized = false;
             currentMenu = MAIN_MENU;
             selected = 0;
             delay(500);
             enMenu = true;
             drawMenu();
}

void appsystem(){
  
  if ((digitalRead(BTN_UP) == LOW && digitalRead(BTN_BACK) == LOW)) {
  Noti = true;
  Notiln1 = "RAM";
  Notiln2 = ESP.getFreeHeap();
  }  

  if (Noti == true) {
   if (theme == 0) { 
   display.drawRect(62, 22, 96, 20, SSD1306_WHITE);
   }
   else if (theme == 1) {
   display.drawRoundRect(62, 22, 62, 20, 3, SSD1306_WHITE);
   }
  
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(66, 23);
  display.print(Notiln1);
  display.setCursor(66, 31);
  display.print(Notiln2);
  CX = 56;
  display.display();
  delay(500);
  Noti = false;
  
   if (theme == 0) { 
   display.drawRect(62, 22, 96, 20, SSD1306_BLACK);
   }
   if (theme == 1) {
  display.drawRoundRect(62, 22, 62, 20, 3, SSD1306_BLACK);
   }
  CX = 116;
  display.setTextColor(SSD1306_BLACK);
  display.setCursor(64, 22);
  display.print(Notiln1);
  display.setCursor(64, 31);
  display.print(Notiln2);
  }
  display.display();

}

void Preset() {

if(currentMenu == MAIN_MENU){
  drawMenu();
  
}

if(currentMenu == GAMES_MENU){
  drawSubMenu("Games", gamesItems, gamesCount, selected);
  
}

}

void revisar() {

punteroR = (punteroR + 1);  

if (punteroR >= 500) {
punteroR = 0; 
if ((WiFi.status() == WL_CONNECTED)) {
  		Serial.println(ntp_client.getFormattedTime());
  		Serial.println(ntp_client.getFormattedDate());
      s_horas = ntp_client.getFormattedTime();

  	}
    Serial.println("500");
}

if ((punteroR == 150 || punteroR == 350)) {
 if (noapagarte == false) {
if (!(lastButton + 99999 >= millis())) {
    display.ssd1306_command(0x81);
    display.ssd1306_command(255);
    Serial.println("apaga");
    Serial.println(lastButton);
    apagatexd = false;
}
if (apagatexd == true) {
    display.clearDisplay();
    display.setCursor(4, 4);
    display.print("Bye");
    Serial.println("Bye");
    Serial.println(lastButton);
    display.display();
    delay(500);
    display.clearDisplay();
    display.display();
    delay(100);
    //ESP.deepSleep(0);
}
if (lastButton + 99999 >= millis()) {
    display.ssd1306_command(0x81);
    display.ssd1306_command(10);
    Serial.println("apaga");
    Serial.println(lastButton);
    apagatexd = true;
}
 }


Serial.println("150/350");
}

 if (Serial.available()) {
  String mensaje = Serial.readStringUntil('\n');
  mensaje.trim();
  //String Notiln1 = mensaje;
  
  connect2 = true;

  if (mensaje == "hola") {
    Noti = true;
    digitalWrite(8, HIGH);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(64, 22);
    display.print(mensaje);
    display.display();
  }
 
  else if (mensaje == "debug") {
  Serial.println("------");  
  Serial.println(selected);
  Serial.println(selecting);
  Serial.println(submenuSelected);
  Serial.println(setrotate);
  Serial.println(entered);
  Serial.println(lastButton);
  Serial.println(debounce);
  Serial.println(tiempo1);
  Serial.println(tiempo2);
  Serial.println(pongInitialized);
  Serial.println(RXInitialized);
  Serial.println(musicInitialized);
  Serial.println(connect2);
  Serial.println(invertdis);
  Serial.println(inicio);
  Serial.println(RelojMode);
  Serial.println(Noti);
  Serial.println(enMenu);
  Serial.println(inicioser);
  Serial.println(LDMO);
  Serial.println(apagatexd);
  Serial.println(noapagarte);
  Serial.println(CX);
  Serial.println(SeO);
  Serial.println(TimerA);
  Serial.println(s_hora);
  Serial.println(Notiln1);
  Serial.println(Notiln2);
  Serial.println(menserial);
  Serial.println(s_horas);
  Serial.println(punteroR);
  Serial.println(punteroSM);
  Serial.println("------");
  }

  Serial.println(String("CMD:")+String(mensaje));
  Serial.println(String("Okay :3"));

  if (mensaje == "ola ola") {
  Serial.println("pasa pasa");
  }

  connect2 = false;
}

}
// ===== SETUP =====
void setup() {
  pinMode(BTN_UP, INPUT_PULLUP);
  pinMode(BTN_DOWN, INPUT_PULLUP);
  pinMode(BTN_ENTER, INPUT_PULLUP);
  pinMode(BTN_BACK, INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);

  Serial.begin(115200);
  Serial.flush();
	while(Serial.available()>0)Serial.read();

  // SDA = GPIO14, SCL = GPIO12
  Wire.begin(14, 12);

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println("SSD1306 ERROR");
    while (true) {
      delay(100);
    }
  }
  
  //rtc.begin();

  display.display();
  delay(1000);
  display.clearDisplay();
  display.drawBitmap(0, -8, mantex_logo, 64, 82, WHITE);
  display.drawBitmap(80, 10, cicuitdis, 32, 32, WHITE);
  display.fillRect(0, 50, 80, 60, BLACK);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(4, 54);
  display.print("Gracias :3");
  display.display();
  delay(2000);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(4, 4);
  display.print("CMD <GatOS>");
  display.display();

  //3500
  /*delay(250);
  EEPROM.begin(4); 
  delay(250);
  EEPROM.get(EEMtheme, theme);
  Serial.println(theme);
 if (theme == 0) {
  //Serial.println(theme);*/
  theme = 1;

  display.setCursor(4, 24);
  display.print("Extracting OS");
  display.display();
  //delay(350); //800 //350
  
  display.setCursor(4, 34);
  display.print("Starting Sys");
  display.display();
  //delay(400);

  if (digitalRead(BTN_ENTER) == LOW) {

   RelojMode = true;
  }
  
  WiFi.mode(WIFI_OFF);
  
  //delay(500);

  display.setCursor(4, 44);
  display.print("Preload Games");
  display.display();
  //delay(400);

  tone(BUZZER, 440, 100);
  delay(100);
  tone(BUZZER, 460, 100);
  delay(100);
  tone(BUZZER, 480, 100);
  delay(100);
  tone(BUZZER, 500, 100);
  delay(100);
  tone(BUZZER, 520, 100);
  delay(100);
  tone(BUZZER, 540, 100);
  delay(100);

  display.setCursor(4, 54);
  display.print("All Done!");
  display.display();
  //delay(500); //1000

  display.clearDisplay();
  display.display();
 

 if (67 < 69) {

  display.clearDisplay();

  // Pantalla de inicio
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(30, 18);
  display.print("GatOS");

  display.setTextSize(1);
  display.setCursor(28, 42);
  display.print("macOS Edition");

  display.display();

  delay(0); //1200

 }
}

// ===== LOOP =====
void loop() {

 if (RelojMode == false){

  if (enMenu == true){

  handleButtons();

  if (digitalRead(BTN_BACK) == LOW) {

    if (currentMenu == SETTINGS_MENU) {
     if (themean != theme) {
      guardarNumero(theme);
      Serial.println(theme);
     }
    } 
    if (currentMenu == APP_SCREEN) {
      pongInitialized = false;
      currentMenu = MAIN_MENU;
      drawMenu();
      delay(50);
      enMenu = true;
    } else if (currentMenu != MAIN_MENU) {
      currentMenu = MAIN_MENU;
      drawMenu();
    } 
      
  } 
  }

  if (digitalRead(0) == LOW) {

    if (currentMenu == MAIN_MENU) {
    display.clearDisplay();
    display.setCursor(4, 4);
    display.print("Bye");
    Serial.println("Bye");
    display.display();
    delay(500);
    display.clearDisplay();
    display.display();
    delay(100);
    ESP.deepSleep(0);
  } else {

   pongInitialized = false;
   currentMenu = MAIN_MENU;
   selecting = 0;
   delay(250);
   enMenu = true;
   display.setRotation(0);
   drawMenu();

  }
   
   }
   
  revisar();

  switch (currentMenu) {

    case MAIN_MENU:
    if ((punteroR == 150 || punteroR == 350)) {
      drawMenu();
    } 
      break;

    case GAMES_MENU:
    if ((punteroR == 150 || punteroR == 350)) {
      drawSubMenu("Games", gamesItems, gamesCount, selected);
    }  
      break;

    case MUSIC_MENU:
      drawSubMenu("Music", musicItems, musicCount, selected);
      break;

    case TOOLS_MENU:
      drawSubMenu("Tools", toolsItems, toolsCount, selected);
      break;

    case SETTINGS_MENU:
      drawSubMenu("Settings", settingsItems, settingsCount, selected);
      break;

    case INFO_MENU:
      drawSubMenu("About", infoItems, infoCount, selected);
      break;

    case APP_SCREEN:

      if (previousMenu == GAMES_MENU) {

        switch (entered) {

          case 0:
            if (!pongInitialized) {
              Pong_setup();
              pongInitialized = true;
            }
            Pong_loop();
            break;

          case 1:
          loop3d();
          enMenu = false;
            break;

          case 2:
            SnakeG();
            enMenu = false;
            break;

          case 3:
           enMenu = false;
           loopfl();
           if (digitalRead(BTN_BACK) == LOW) {
             pongInitialized = false;
             currentMenu = MAIN_MENU;
             delay(500);
             enMenu = true;
            } 
            break;
            
          case 4:
           spacexloop();
            break;  

          case 5:
           display.setRotation(1);
           enMenu = false;
           checkColision();
           checkButtonsGame();  
           drawGameAR();
           if (digitalRead(BTN_BACK) == LOW) {
             pongInitialized = false;
             currentMenu = MAIN_MENU;
             delay(500);
             enMenu = true;
            display.setRotation(0);
           }
            break;  

          case 6:
           enMenu = false;
           loopTet();
            break; 

          case 7:
           enMenu = false;
           game_dino();
            break;             

          case 8:
           enMenu = false;
           game_pacman();
            break;

          case 9:
           enMenu = false;
           game_spaceinvaders();
            break;                         

          case 10:
           enMenu = false;
           game_asteroids();
            break; 

           case 11:
           enMenu = false;
           game_tank();
            break;

           case 12:
           enMenu = false;
           game_geometry();
            break;

           case 13:
           enMenu = false;
           game_editor();
            break;

           case 14:
           enMenu = false;
           Tou_Game();
            break;

           case 15:
           enMenu = false;
           loopGYR();
            break;                                                                                        
        }

      } else if (previousMenu == MUSIC_MENU) {

        if (entered >= 0 && entered < musicCount) {
        }

          switch (entered) {

          case 0:
            enMenu = false;
            loopgOSP();
            break;

          case 1:
          //--------------
          currentMenu = MUSIC_MENU;
            break;

          case 2:
           PlayerMusic("BackON");
            break;

          case 3:
             //Player("Bad Apple");
            BadAppl();
            break;
        }

      } else if (previousMenu == TOOLS_MENU) {

        switch (entered) {

          case 0:
            cube3d();
            break;

          case 1:
           enMenu = false;
           checkButtonsStop();  
           drawStop();
            break;

          case 2:
            display.clearDisplay();
            display.setTextColor(SSD1306_WHITE);
            display.setCursor(4, 4);
            display.print("Espera...");
            display.display();
            //messengerApagar();
            espwifi_setup();
            espwifi_check();
            delay(100);
            if ((WiFi.status() == WL_CONNECTED)) {
            //ntp_client.begin();
          	//ntp_client.setTimeOffset(3600*(int)(0));
            display.clearDisplay();
            display.setTextColor(SSD1306_WHITE);
            display.setCursor(4, 4);
            display.print("siisisdxdxdxd");
            display.display();
            delay(50);
            //s_horas = ntp_client.getFormattedTime();
            }  
            else {
            display.clearDisplay();
            display.setTextColor(SSD1306_WHITE);
            display.setCursor(4, 4);
            display.print("Error!");
            display.display();
            WiFi.mode(WIFI_OFF);
            WiFi.mode(WIFI_OFF);
            }
            delay(100);
            currentMenu = MAIN_MENU;
            entered = -1;
            selected = 0;
            firstItem = 0;

            break;
          
          /*case 2:
            enMenu = false;
            if (!messengerInicializado) {
            messengerIniciar();
            messengerInicializado = true;
            }

            messengerLoop();

            break;*/

          case 3:
            display.setTextColor(SSD1306_WHITE);
            display.setTextSize(1);
            display.setCursor(2, 2);
            display.print("Serial");

            if (setrotate == 0) {
            display.drawRect(0, 10, 128, 54, SSD1306_WHITE);
            display.drawBitmap(121, 56, coraz, 5, 5, WHITE);
            }

            if (setrotate == 1) {
            display.drawRect(0, 10, 64, 118, SSD1306_WHITE);
            display.drawBitmap(57, 120, coraz, 5, 5, WHITE);
            }

            delay(100);
            
            if (digitalRead(BTN_UP) == LOW) {

            SeO = 14;
            display.clearDisplay();

            } 

            if (Serial.available()) {
            String mensaje = Serial.readStringUntil('\n');
            String menserial = mensaje;
            
            if (SeO > 44) {

            SeO = 14;
            display.clearDisplay();

            }

            display.setCursor(4, SeO);
            SeO = (SeO + 10);
            if (setrotate == 0) {
            display.print(String("CMD:")+String(menserial));
             }
            if (setrotate == 1) {
            display.print(String("C.")+String(menserial));
             } 
            }
            display.display();
            break;

          case 4:
            display.ssd1306_command(0x81);
            display.ssd1306_command(255);
            display.fillRect(0, 0, 128, 64, WHITE);
            display.display();
            break;

         case 5:
            display.setRotation(1);
            enMenu = false;
            checkButtonsCalc();  
            drawCalc();
            if (digitalRead(BTN_BACK) == LOW) {
             pongInitialized = false;
             currentMenu = MAIN_MENU;
             delay(500);
             enMenu = true;
             display.setRotation(0);
            } 
            break;

         case 6:
            calendarDraw();
            checkButtonsCalendar();
            break;

         case 7:
            if (digitalRead(BTN_UP) == LOW) {
            ShowImage++;
            }
            if (digitalRead(BTN_DOWN) == LOW) {
            ShowImage--;
            }

            if (ShowImage == 0) {
            display.drawBitmap(50, 20,GAto,128, 64,SSD1306_WHITE);
            }
            else if (ShowImage == 1) {
            display.drawBitmap(0, 0,BADa,128, 64,SSD1306_WHITE);
            }
            else if (ShowImage == 2) {
            display.drawBitmap(0, 0,coraz,5, 5,SSD1306_WHITE);
            }
            display.setTextColor(WHITE);
            display.setCursor(70,55);
            display.print(ShowImage+1);
            display.print("/2026"); //2022
            display.display();
            delay(250);
            display.clearDisplay();
            break;

         case 8: 
          display.clearDisplay();

          drawCourt();
          display.setTextColor(WHITE);
          display.setTextSize(2);
          display.setCursor(4, 4);
          display.print("Notas");

          display.setTextSize(1);
          display.setCursor(4, 24);
          display.print("-Low Cortisol");
          display.setCursor(4, 36);
          display.print("-nya");
          display.setCursor(4, 48);
          display.print("-...");
          
          display.display();
          /*display.setCursor(4, 58);
          display.print("d4dj <3");*/
            break;

         case 9: 
         
         display.clearDisplay();
         display.display();
         display.setTextColor(WHITE);
         display.setCursor(4, 4);

         if (!LittleFS.begin()) {
         Serial.println("Error al montar LittleFS");
         display.print("Error al montar LittleFS");
         return;
         } else {
         display.print("LittleFS montado correctamente");
         }

         Serial.println("Borrando LittleFS...");

         display.setCursor(4, 14);
         display.print("Borrando LittleFS...");
         
         display.setCursor(4, 24);

         if (LittleFS.format()) {
         Serial.println("LittleFS borrado correctamente");
         display.print("LittleFS borrado correctamente");
         } else {
          Serial.println("Error al borrar LittleFS");
          display.print("Error al borrar LittleFS");
         }

          delay(500);
          pongInitialized = false;
          currentMenu = MAIN_MENU;
          delay(250);

            break;           
        }
      }else if (previousMenu == SETTINGS_MENU) {

        switch (entered) {
            
         themean = theme;

          case 0:
            
            invertdis = !invertdis;
            display.invertDisplay(invertdis);
            currentMenu = SETTINGS_MENU;
            selected = 0;
            firstItem = 0;
            break;

          case 1:
            
            setrotate++;
            if (setrotate > 3) setrotate = 0;
            display.setRotation(setrotate);
            currentMenu = SETTINGS_MENU;
            selected = 1;
            firstItem = 0;
            break;

          case 2:
            LDMO = !LDMO;
            if (LDMO == true) {
            display.ssd1306_command(0x81);
            display.ssd1306_command(10);
            }else{
            display.ssd1306_command(0x81);
            display.ssd1306_command(255);
            }
          //Elige un valor entre 1-255, 0 es apagado
            currentMenu = SETTINGS_MENU;
            selected = 2;
            firstItem = 0;
            break;

          case 3:
            theme++;
            if (theme > 2) theme = 0;
            Serial.println(theme);
            currentMenu = SETTINGS_MENU;
            selected = 3;
            firstItem = 0;
            break;
            

          case 4:
    display.clearDisplay();
    display.setCursor(4, 4);
    display.print("Bye");
    Serial.println("Bye");
    display.display();
    delay(500);
    display.clearDisplay();
    display.display();
    delay(100);
    ESP.deepSleep(0);
            break;
        }

      } else if (previousMenu == INFO_MENU) {

        display.clearDisplay();
        display.setTextColor(SSD1306_WHITE);

        if (entered == 0) {
          display.setTextSize(2);
          display.setCursor(4, 4);
          display.print("GatOS");

          display.setTextSize(1);
          display.setCursor(4, 24);
          display.print("Creado por Esteban.Q");
          display.setCursor(4, 36);
          display.print("Y ChatGPT - 2026");
          display.setCursor(4, 54);
          display.print("Thx Dsn Industries");
          display.setCursor(4, 58);
          display.print("d4dj <3");

        } else if (entered == 1) {
          display.setTextSize(2);
          display.setCursor(4, 4);
          display.print("Info");

          display.setTextSize(1);
          display.setCursor(2, 28);
          display.print("GatOS.8");

          display.setCursor(2, 36);
          display.print(String("MAC:")+String(WiFi.macAddress()));

          display.setCursor(2, 44);
          display.print(ESP.getFreeHeap());

          if ((WiFi.status() == WL_CONNECTED)) {
          display.setCursor(2, 56);
          display.print("Wifi Sta.: Connect");
          } else {
          display.setCursor(2, 56);
          display.print("Wifi Sta.: Disconnect");
          }
        }

        display.display();
      }

      break;
  }
  //delay(10);
  appsystem();
 }
}
