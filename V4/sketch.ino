
#include <LiquidCrystal_I2C.h>

// Declaracion de la pantalla LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Declaracion de variables
const byte sensor = 34;
const byte motor_dc = 25;
const byte button = 32;
//Boton de paro de emergencia
bool sistemaActivo = true;
bool estadoAnteriorBoton = HIGH;
// Configuracion de entradas, salidas y comunicacion
void setup()
{
  pinMode(sensor, INPUT);
  pinMode(motor_dc, OUTPUT);
  pinMode(button, INPUT_PULLUP);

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
  // Leer el valor analogico del sensor
  int Read_sensor = analogRead(sensor);

  // Leer el estado del boton
  bool Read_button = digitalRead(button);

  // Detectar una nueva pulsacion
  if (Read_button == LOW && estadoAnteriorBoton == HIGH)
  {
    sistemaActivo = !sistemaActivo;
    delay(50); // Antirrebote sencillo
  }

  estadoAnteriorBoton = Read_button;

  // Convertir lectura ADC a porcentaje
  int map_sensor = map(Read_sensor, 0, 4095, 0, 100);

  // Control del sistema
  if (sistemaActivo == true)
  {
    // Control automatico de la bomba
    if (map_sensor >= 25 && map_sensor <= 95)
    {
      digitalWrite(motor_dc, HIGH);
    }
    else
    {
      digitalWrite(motor_dc, LOW);
    }
  }
  else
  {
    // Paro de emergencia
    digitalWrite(motor_dc, LOW);
  }

  // Mostrar humedad
  lcd.setCursor(0, 0);
  lcd.print("Humedad: ");
  lcd.print(map_sensor);
  lcd.print("%     ");

  // Mostrar estado del sistema
  lcd.setCursor(0, 1);

  if (sistemaActivo == false)
  {
    lcd.print("EMERGENCIA STOP ");
  }
  else if (digitalRead(motor_dc) == HIGH)
  {
    lcd.print("Bomba: ACTIVA   ");
  }
  else
  {
    lcd.print("Bomba: INACTIVA ");
  }

  delay(50);
}


