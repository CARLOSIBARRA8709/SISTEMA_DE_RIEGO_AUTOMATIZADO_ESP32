
#include <LiquidCrystal_I2C.h>

// Declaracion de la pantalla LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Declaracion de variables
const byte sensor = 34;
const byte motor_dc = 25;

// Configuracion de entradas, salidas y comunicacion
void setup()
{
  pinMode(sensor, INPUT);
  pinMode(motor_dc, OUTPUT);

  // Mantener la bomba apagada al iniciar
  digitalWrite(motor_dc, LOW);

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

  // Control automatico de la bomba
  if (map_sensor > 25)
  {
    digitalWrite(motor_dc, HIGH);
  }
  else
  {
    digitalWrite(motor_dc, LOW);
  }

  // Mostrar humedad en la primera fila
  lcd.setCursor(0, 0);
  lcd.print("Humedad: ");
  lcd.print(map_sensor);
  lcd.print("%     ");

  // Mostrar estado de la bomba en la segunda fila
  lcd.setCursor(0, 1);

  if (map_sensor > 25)
  {
    lcd.print("Bomba: ACTIVA   ");
  }
  else
  {
    lcd.print("Bomba: INACTIVA ");
  }

  delay(1000);
}

