// Firmware Beater v0.1
// TFG Arduino. UOC.
// Luis Fausto Pérez Málaga
// Octubre 2026 - Enero 2027


#include <Arduino_GFX_Library.h> // Librería para pintar la pantalla
#include "lcd_init.h" // Inicialización de la pantalla sacado de https://docs.waveshare.com/ESP32-S3-Touch-LCD-1.47/Resources-And-Documents

// Tipografías descargadas de Google Fonts y convertidas a GFX con https://rop.nl/truetype2gfx/
#include "JetBrainsMonoMedium20.h"
#include "JetBrainsMonoMedium40.h"

// Configuración de la pantalla, sacado de https://docs.waveshare.com/ESP32-S3-Touch-LCD-1.47/Arduino
Arduino_DataBus *bus = new Arduino_ESP32SPI(45 /* DC */, 21 /* CS */, 38 /* SCK */, 39 /* MOSI */);
Arduino_GFX *gfx = new Arduino_ST7789(
bus, 47 /* RST */, 0 /* rotation */, false /* IPS */,
172 /* width */, 320 /* height */,
34 /*col_offset1*/, 0 /*uint8_t row_offset1*/,
34 /*col_offset2*/, 0 /*row_offset2*/);

// Variables para los colores de la pantalla
const uint16_t COLOR_BG = RGB565(0, 0, 0);
const uint16_t COLOR_TEXT = RGB565(255, 255, 255);
const uint16_t COLOR_TRACK = RGB565(25, 29, 36);
const uint16_t COLOR_RED = RGB565(220, 38, 38);
const uint16_t COLOR_ORANGE = RGB565(249, 115, 22);

// Pines de los 8 canales
int pins[8] = {8, 7, 6, 5, 4, 3, 2, 1};

// Nombres de las notas
String names[8] = {"C1", "C#1", "D1", "D#1", "E1", "F1", "F#1", "G1"};

// Variables para las barras de la pantalla
int barWidth[8];
unsigned long hitTime[8];
unsigned long lastFade = 0;

// Variables para recibir MIDI
bool isNote = false;
bool clockRunning = false;
int clockPulse = 0;

unsigned long lastClock = 0;
unsigned long beatStart = 0;

void setup() {

  // Iniciamos la entrada MIDI, recibe por el canal MIDI 10
  Serial1.begin(31250, SERIAL_8N1, 10);

  // Preparamos los pines de los canales
  for (int i = 0; i < 8; i++) {
    pinMode(pins[i], OUTPUT);
  }

  // Pin del LED del tempo
  pinMode(11, OUTPUT);

  // Reiniciamos la pantalla
  pinMode(40, OUTPUT);
  digitalWrite(40, LOW);
  delay(10);
  digitalWrite(40, HIGH);

  // Iniciamos la pantalla
  gfx->begin();
  lcdRegInit(bus);

  // Colocamos la pantalla en la posición correcta
  gfx->setRotation(2);
  gfx->fillScreen(COLOR_BG);

  // Encendemos la luz de la pantalla
  pinMode(46, OUTPUT);
  digitalWrite(46, HIGH);

  // Dibujamos la pantalla inicial
  drawScreen();
}

void loop() {

  // Miramos si ha llegado algún mensaje MIDI
  if (Serial1.available()) {

    int reading = Serial1.read();

    // Mensaje de reloj MIDI
    if (reading == 0xF8) {
      clockTick();
    }

    // Mensaje de activación de nota
    else if (reading == 0x99) {
      isNote = true;
    }

    // Leemos el número de la nota
    else if (isNote == true) {

      if (reading >= 36 && reading <= 43) {
        hit(reading - 36);
      }

      isNote = false;
    }
  }

  // Apagamos los canales después de 25 ms
  for (int i = 0; i < 8; i++) {

    if (millis() - hitTime[i] >= 25) {
      digitalWrite(pins[i], LOW);
    }
  }

  // Hacemos que las barras se vayan haciendo más pequeñas
  if (millis() - lastFade >= 40) {

    lastFade = millis();

    for (int i = 0; i < 8; i++) {

      if (barWidth[i] > 0) {

        barWidth[i] = barWidth[i] - 5;

        // Borramos una pequeña parte de la barra
        gfx->fillRect(54 + barWidth[i], 63 + i * 32, 5, 20, COLOR_TRACK);
      }
    }
  }

  // Si pasan 200 ms sin recibir reloj, paramos el tempo
  if (clockRunning == true && millis() - lastClock > 200) {

    clockRunning = false;
    clockPulse = 0;
    beatStart = 0;

    digitalWrite(11, LOW);

    drawScreen();
  }
}

// Función para dibujar la pantalla
void drawScreen() {

  // Dibujamos el icono MIDI
  gfx->fillCircle(26, 30, 18, COLOR_TEXT);
  gfx->fillCircle(26, 18, 3, COLOR_BG);
  gfx->fillCircle(17, 21, 3, COLOR_BG);
  gfx->fillCircle(35, 21, 3, COLOR_BG);
  gfx->fillCircle(15, 30, 3, COLOR_BG);
  gfx->fillCircle(39, 30, 3, COLOR_BG);
  gfx->fillRect(20, 42, 12, 7, COLOR_BG);

  // Mostramos que todavía no hay un tempo
  gfx->setTextColor(COLOR_TEXT, COLOR_BG);
  gfx->setFont(&JetBrainsMonoMedium40);
  gfx->setCursor(54, 43);
  gfx->print(" --");

  // Dibujamos el círculo del reloj apagado
  gfx->fillCircle(152, 30, 12, COLOR_TRACK);

  // Dibujamos los nombres y las barras de los canales
  gfx->setFont(&JetBrainsMonoMedium20);

  for (int i = 0; i < 8; i++) {

    gfx->setCursor(8, 80 + i * 32);
    gfx->print(names[i]);

    // Barra vacía
    gfx->fillRect(54, 63 + i * 32, 110, 20, COLOR_TRACK);

    barWidth[i] = 0;
  }
}

// Función para activar uno de los canales
void hit(int i) {

  // Encendemos el pin
  digitalWrite(pins[i], HIGH);

  // Guardamos el momento del golpe
  hitTime[i] = millis();

  // Llenamos la barra de la pantalla
  barWidth[i] = 110;

  gfx->fillRect(54, 63 + i * 32, 110, 20, COLOR_RED);
}

// Función que se ejecuta cuando llega un mensaje de reloj MIDI
void clockTick() {

  lastClock = millis();
  clockRunning = true;

  // Cuando el contador llega a cero empieza una negra
  if (clockPulse == 0) {

    // Encendemos el LED y el círculo de la pantalla
    digitalWrite(11, HIGH);
    gfx->fillCircle(152, 30, 12, COLOR_ORANGE);

    // Calculamos los BPM si ya tenemos un tiempo anterior
    if (beatStart > 0) {

      int beatDuration = millis() - beatStart;
      int bpm = round(60000.0 / beatDuration);

      gfx->setFont(&JetBrainsMonoMedium40);
      gfx->setCursor(54, 43);
      gfx->printf("%3d", bpm);
    }

    // Guardamos el momento en el que empieza la negra
    beatStart = millis();
  }

  // Después de 6 mensajes apagamos el LED
  if (clockPulse == 6) {

    digitalWrite(11, LOW);
    gfx->fillCircle(152, 30, 12, COLOR_TRACK);
  }

  // Sumamos uno al contador
  clockPulse = clockPulse + 1;

  // Cuando llegamos a 24 volvemos a empezar
  if (clockPulse == 24) {
    clockPulse = 0;
  }
}