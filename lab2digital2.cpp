#include <Arduino.h>
#define alarma 25000

#define botSubir 34
#define botBajar 32
#define ledalarm 2
#define touch 4
#define umbralTouch 40

volatile bool flagSubir = false;
volatile bool flagBajar = false;

volatile unsigned long ultimoSubir = 0;
volatile unsigned long ultimoBajar = 0;
const unsigned long debounceMs = 500;

void IRAM_ATTR ISR_Subir();
void IRAM_ATTR ISR_Bajar();

volatile uint8_t contador = 0;
volatile uint8_t contador2 = 0;

void configTimer2(void);
void IRAM_ATTR Timer2_ISR() {
    contador2++;
}

hw_timer_t * timer2_Cfg = NULL;

void configTimer3(void);
void IRAM_ATTR Timer3_ISR();

hw_timer_t * timer3_Cfg = NULL;

volatile bool estadoLedAlarm = false;
volatile bool igualdadAnterior = false;

void IRAM_ATTR Timer3_ISR() {

  bool igualdadActual;

  if (contador == contador2) {
    igualdadActual = true;
  } else {
    igualdadActual = false;
  }

  if (igualdadActual)  {
      if (estadoLedAlarm == true) {
        estadoLedAlarm = false;
      } else {
        estadoLedAlarm = true;
      }

      if (estadoLedAlarm == true) {
        digitalWrite(ledalarm, HIGH);
        contador2 = 0;

      } else {
        digitalWrite(ledalarm, LOW);
        contador2 = 0;
      }
    }
  

  igualdadAnterior = igualdadActual;
  
}

void configTimerTouch(void);
void IRAM_ATTR Timer0_ISR();

hw_timer_t * timer0_Cfg = NULL;

volatile bool estadoTouch = false;
volatile bool EstadoTouchAnterior = false;

void IRAM_ATTR Timer0_ISR() {

  int valorTouch = touchRead(touch);

  bool EstadoActualTouch = (valorTouch < umbralTouch);
    if (!EstadoActualTouch && EstadoTouchAnterior) {
        contador2 = 0;
    }
    EstadoTouchAnterior = EstadoActualTouch;
}

int leds[] = {19, 21, 22, 23};
int numLeds = 4;

int leds2[] = {27, 26, 25, 33};
int numLeds2 = 4;

void setup() {

  pinMode(ledalarm, OUTPUT);
  digitalWrite(ledalarm, LOW);
  configTimer2();
  configTimer3();
  configTimerTouch();

  pinMode(botSubir, INPUT);
  pinMode(botBajar, INPUT);

  for (int i = 0; i < numLeds; i++) {
    pinMode(leds[i], OUTPUT);
  }

  for (int i = 0; i < numLeds2; i++) {
    pinMode(leds2[i], OUTPUT);
  }

  attachInterrupt(digitalPinToInterrupt(botSubir), ISR_Subir, FALLING);
  attachInterrupt(digitalPinToInterrupt(botBajar), ISR_Bajar, FALLING);
}

void loop() {

  if (flagSubir) {
    flagSubir = false;
    contador++;
    if (contador > 15) {
      contador = 0;
    }
  }

  if (flagBajar) {
    flagBajar = false;
    if (contador == 0) {
      contador = 15;
    } else {
      contador--;
    }
  }

  switch(contador) {
    case 0:
      digitalWrite(leds[0], LOW); digitalWrite(leds[1], LOW); digitalWrite(leds[2], LOW); digitalWrite(leds[3], LOW);
    break;
    case 1:
      digitalWrite(leds[0], LOW); digitalWrite(leds[1], LOW); digitalWrite(leds[2], LOW); digitalWrite(leds[3], HIGH);
    break;
    case 2:
      digitalWrite(leds[0], LOW); digitalWrite(leds[1], LOW); digitalWrite(leds[2], HIGH); digitalWrite(leds[3], LOW);
    break;
    case 3:
      digitalWrite(leds[0], LOW); digitalWrite(leds[1], LOW); digitalWrite(leds[2], HIGH); digitalWrite(leds[3], HIGH);
    break;
    case 4:
      digitalWrite(leds[0], LOW); digitalWrite(leds[1], HIGH); digitalWrite(leds[2], LOW); digitalWrite(leds[3], LOW);
    break;
    case 5:
      digitalWrite(leds[0], LOW); digitalWrite(leds[1], HIGH); digitalWrite(leds[2], LOW); digitalWrite(leds[3], HIGH);
    break;
    case 6:
      digitalWrite(leds[0], LOW); digitalWrite(leds[1], HIGH); digitalWrite(leds[2], HIGH); digitalWrite(leds[3], LOW);
    break;
    case 7:
      digitalWrite(leds[0], LOW); digitalWrite(leds[1], HIGH); digitalWrite(leds[2], HIGH); digitalWrite(leds[3], HIGH);
    break;
    case 8:
      digitalWrite(leds[0], HIGH); digitalWrite(leds[1], LOW); digitalWrite(leds[2], LOW); digitalWrite(leds[3], LOW);
    break;
    case 9:
      digitalWrite(leds[0], HIGH); digitalWrite(leds[1], LOW); digitalWrite(leds[2], LOW); digitalWrite(leds[3], HIGH);
    break;
    case 10:
      digitalWrite(leds[0], HIGH); digitalWrite(leds[1], LOW); digitalWrite(leds[2], HIGH); digitalWrite(leds[3], LOW);
    break;
    case 11:
      digitalWrite(leds[0], HIGH); digitalWrite(leds[1], LOW); digitalWrite(leds[2], HIGH); digitalWrite(leds[3], HIGH);
    break;
    case 12:
      digitalWrite(leds[0], HIGH); digitalWrite(leds[1], HIGH); digitalWrite(leds[2], LOW); digitalWrite(leds[3], LOW);
    break;
    case 13:
      digitalWrite(leds[0], HIGH); digitalWrite(leds[1], HIGH); digitalWrite(leds[2], LOW); digitalWrite(leds[3], HIGH);
    break;
    case 14:
      digitalWrite(leds[0], HIGH); digitalWrite(leds[1], HIGH); digitalWrite(leds[2], HIGH); digitalWrite(leds[3], LOW);
    break;
    case 15:
      digitalWrite(leds[0], HIGH); digitalWrite(leds[1], HIGH); digitalWrite(leds[2], HIGH); digitalWrite(leds[3], HIGH);
    break;

  }


  if (contador2 > 15){
    contador2 = 0;
  }

  switch(contador2) {
    case 0:
      digitalWrite(leds2[0], LOW); digitalWrite(leds2[1], LOW); digitalWrite(leds2[2], LOW); digitalWrite(leds2[3], LOW);
    break;
    case 1:
      digitalWrite(leds2[0], LOW); digitalWrite(leds2[1], LOW); digitalWrite(leds2[2], LOW); digitalWrite(leds2[3], HIGH);
    break;
    case 2:
      digitalWrite(leds2[0], LOW); digitalWrite(leds2[1], LOW); digitalWrite(leds2[2], HIGH); digitalWrite(leds2[3], LOW);
    break;
    case 3:
      digitalWrite(leds2[0], LOW); digitalWrite(leds2[1], LOW); digitalWrite(leds2[2], HIGH); digitalWrite(leds2[3], HIGH);
    break;
    case 4:
      digitalWrite(leds2[0], LOW); digitalWrite(leds2[1], HIGH); digitalWrite(leds2[2], LOW); digitalWrite(leds2[3], LOW);
    break;
    case 5:
      digitalWrite(leds2[0], LOW); digitalWrite(leds2[1], HIGH); digitalWrite(leds2[2], LOW); digitalWrite(leds2[3], HIGH);
    break;
    case 6:
      digitalWrite(leds2[0], LOW); digitalWrite(leds2[1], HIGH); digitalWrite(leds2[2], HIGH); digitalWrite(leds2[3], LOW);
    break;
    case 7:
      digitalWrite(leds2[0], LOW); digitalWrite(leds2[1], HIGH); digitalWrite(leds2[2], HIGH); digitalWrite(leds2[3], HIGH);
    break;
    case 8:
      digitalWrite(leds2[0], HIGH); digitalWrite(leds2[1], LOW); digitalWrite(leds2[2], LOW); digitalWrite(leds2[3], LOW);
    break;
    case 9:
      digitalWrite(leds2[0], HIGH); digitalWrite(leds2[1], LOW); digitalWrite(leds2[2], LOW); digitalWrite(leds2[3], HIGH);
    break;
    case 10:
      digitalWrite(leds2[0], HIGH); digitalWrite(leds2[1], LOW); digitalWrite(leds2[2], HIGH); digitalWrite(leds2[3], LOW);
    break;
    case 11:
      digitalWrite(leds2[0], HIGH); digitalWrite(leds2[1], LOW); digitalWrite(leds2[2], HIGH); digitalWrite(leds2[3], HIGH);
    break;
    case 12:
      digitalWrite(leds2[0], HIGH); digitalWrite(leds2[1], HIGH); digitalWrite(leds2[2], LOW); digitalWrite(leds2[3], LOW);
    break;
    case 13:
      digitalWrite(leds2[0], HIGH); digitalWrite(leds2[1], HIGH); digitalWrite(leds2[2], LOW); digitalWrite(leds2[3], HIGH);
    break;
    case 14:
      digitalWrite(leds2[0], HIGH); digitalWrite(leds2[1], HIGH); digitalWrite(leds2[2], HIGH); digitalWrite(leds2[3], LOW);
    break;
    case 15:
      digitalWrite(leds2[0], HIGH); digitalWrite(leds2[1], HIGH); digitalWrite(leds2[2], HIGH); digitalWrite(leds2[3], HIGH);
    break;
  }

}

void configTimer2(void) {
  timer2_Cfg = timerBegin(1, 1600, true);
  timerAttachInterrupt(timer2_Cfg, &Timer2_ISR, true);
  timerAlarmWrite(timer2_Cfg, alarma, true);
  timerAlarmEnable(timer2_Cfg);
}

void configTimer3(void) {
  timer3_Cfg = timerBegin(2, 8000, true);
  timerAttachInterrupt(timer3_Cfg, &Timer3_ISR, true);
  timerAlarmWrite(timer3_Cfg, 500, true);
  timerAlarmEnable(timer3_Cfg);
}

void configTimerTouch(void) {
  timer0_Cfg = timerBegin(0, 8000, true);
  timerAttachInterrupt(timer0_Cfg, &Timer0_ISR, true);
  timerAlarmWrite(timer0_Cfg, 500, true);
  timerAlarmEnable(timer0_Cfg);
}


void IRAM_ATTR ISR_Subir() {
  unsigned long ahora = millis();
  if (ahora - ultimoSubir > debounceMs) {
    flagSubir = true;
    ultimoSubir = ahora;
  }
}

void IRAM_ATTR ISR_Bajar() {
  unsigned long ahora = millis();
  if (ahora - ultimoBajar > debounceMs) {
    flagBajar = true;
    ultimoBajar = ahora;
  }
}

