#include <Arduino.h>

const int genpin = 16;
const int readpin = 4;
const int freq = 100000;
const int channel = 0;
const int resolution = 8;
const int dutyCycle = 127;

// Variáveis para medição de frequência
volatile unsigned long lastPulseTime = 0;
volatile float measuredFreq = 0;
volatile bool newMeasurement = false;

// Função de interrupção para medir frequência
void IRAM_ATTR pulseInterrupt() {
  unsigned long currentTime = micros();
  unsigned long pulseWidth = currentTime - lastPulseTime;
  
  if (pulseWidth > 0) {
    measuredFreq = 1000000.0 / (2 * pulseWidth); // Período = 2 * pulseWidth
    newMeasurement = true;
  }
  
  lastPulseTime = currentTime;
}

void setup() {
  Serial.begin(9600);
  
  pinMode(readpin, INPUT_PULLDOWN);
  
  // Configura interrupção na borda de subida
  attachInterrupt(digitalPinToInterrupt(readpin), pulseInterrupt, RISING);
  
  ledcSetup(channel, freq, resolution);
  ledcAttachPin(genpin, channel);
  ledcWrite(channel, dutyCycle);
  
  Serial.println("Sistema iniciado - Gerando e medindo 100Hz");
}

void loop() {
  // Leitura digital simples
  int status = digitalRead(readpin);
  
  Serial.print("Estado: ");
  Serial.print(status);
  Serial.print(" | ");
  
  // Se houver nova medição de frequência
  if (newMeasurement) {
    Serial.print("Frequencia medida: ");
    Serial.print(measuredFreq);
    Serial.println(" Hz");
    newMeasurement = false;
  } else {
    Serial.println("Aguardando medição...");
  }
  
  delay(100);
}