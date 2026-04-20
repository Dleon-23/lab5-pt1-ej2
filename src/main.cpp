#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_I2CDevice.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Definición de pines para tu ESP32-S3
#define I2C_SDA 8
#define I2C_SCL 9

// Dimensiones de la pantalla (En el PDF usan 128x32, si la tuya es más grande cambia a 64)
#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 32 // OLED display height, in pixels

// Declaración del pin de reset y dirección I2C (0x3C es la de tu pantalla)
#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  Serial.begin(115200);

  // INICIALIZACIÓN DEL BUS I2C CON TUS PINES
  Wire.begin(I2C_SDA, I2C_SCL);

  // Inicialización de la pantalla OLED
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Si falla, se queda en bucle infinito
  }

  // Limpiar el buffer de la pantalla (quita el logo de Adafruit)
  display.clearDisplay();

  // Configurar texto
  display.setTextSize(1);             // Tamaño de texto Normal 1:1
  display.setTextColor(SSD1306_WHITE); // Color del texto: Blanco
  display.setCursor(0,0);             // Empezar en la esquina superior izquierda
  
  // Dibujar texto en pantalla
  display.println(F("Practica 5 I2C"));
  display.println(F("ESP32-S3 Detectado"));
  display.println(F("=================="));
  display.println(F("OLED 0x3C LISTO"));

  // ¡Importante! Mostrar el contenido en la pantalla
  display.display();
  delay(3000); // Pausa de 3 segundos
}

void loop() {
  // Animación básica de prueba que viene en la librería
  display.clearDisplay();

  // Dibuja un rectángulo que se hace pequeño
  for(int16_t i=0; i<display.height()/2; i+=2) {
    display.drawRect(i, i, display.width()-2*i, display.height()-2*i, SSD1306_WHITE);
    display.display(); // Actualiza la pantalla con cada rectángulo dibujado
    delay(10);
  }

  delay(1000);
  
  // Dibuja círculos
  display.clearDisplay();
  for(int16_t i=0; i<min(display.width(),display.height())/2; i+=2) {
    display.drawCircle(display.width()/2, display.height()/2, i, SSD1306_WHITE);
    display.display();
    delay(10);
  }
  
  delay(1000);
}