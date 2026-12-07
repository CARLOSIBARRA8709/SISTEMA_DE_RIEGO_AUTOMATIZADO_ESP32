
#include <LiquidCrystal_I2C.h>

// Declaracion de la pantalla LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Declaracion de variables
const byte sensor = 25;

//Configuracion de Entradas/Salidas y comunicacion
void setup()
{
  pinMode(sensor, INPUT);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Sistema de riego");

  delay(2000);
  lcd.clear();
}

void loop()
{
  // Leer el valor analogico del potenciometro
  int Read_sensor = analogRead(sensor);

  // Convertir lectura ADC de 12 bits a porcentaje
  int map_sensor = map(Read_sensor, 0, 4095, 0, 100);

  // Mostrar lectura en pantalla
  lcd.setCursor(0, 0);
  lcd.print("Humedad:        ");

  lcd.setCursor(0, 1);
  lcd.print(map_sensor);
  lcd.print("%       ");

  delay(1000);
}
