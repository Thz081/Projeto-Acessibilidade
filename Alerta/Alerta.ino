#include <Arduino.h>
#include "Avisos.h"

const byte trig = 5, echo = 6, buzzer1 = 9, buzzer2 = 13, led = 11, som = A0;
Avisos avisos;
uint32_t ultimaLeitura = 0;
int distancia = 0;
int ruido = 0;

void setup() {
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  pinMode(buzzer1, OUTPUT);
  pinMode(buzzer2, OUTPUT);
  pinMode(led, OUTPUT);
  pinMode(som, INPUT);
  Serial.begin(9600);
}

int medirDistancia() {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  // Limita a espera pelo eco mesmo com o sensor desconectado.
  const unsigned long pulso = pulseIn(echo, HIGH, 25000UL);
  const int cm = pulso * 17UL / 1000UL;
  return cm >= 2 && cm <= 400 ? cm : 0;
}

void loop() {
  if (millis() - ultimaLeitura >= 100) {
    ultimaLeitura = millis();
    distancia = medirDistancia();
    ruido = analogRead(som);
    Serial.print("Distancia (cm): ");
    Serial.print(distancia);
    Serial.print(" | Som: ");
    Serial.println(ruido);
  }
  avisos.atualizar(millis(), distancia, ruido);
  digitalWrite(led, avisos.luz);
  digitalWrite(buzzer1, avisos.bipe);
  digitalWrite(buzzer2, avisos.bipe);
}
