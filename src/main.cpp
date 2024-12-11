#include <main.h>
#include <Bounce.h>
#include <Audio.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <SerialFlash.h>
#include "AudioShield.h"
#include "PPG.h"
#include "Accel.h"
#include "ECG.h"
#include "Gauge.h"
#include "RawFile.h"
#include "DFRobot_MAX30102.h"

//hardware objects :
DFRobot_MAX30102 particleSensor;
AudioShield AudioMic;  

//Software Object
RawFile RawFile;

//Time objects :
unsigned long lastLight = 0;    // Temps auquel la led à changer d'état pour la dernière fois
unsigned long currentTime = 0;  // Temps au début de chaque loop (main)
unsigned long startTime = 0;    // Temps de début de l'enregistrement sur carte SD

//Pins Definition :
const int chipSelect = BUILTIN_SDCARD;  // Select the right chip number for SPI communication
int ledpin = 13;                        // Pin de la LED (13 pour celle intégrée à la TEENSY
int stopPin = 3;
int recPin = 2;

//State variables :
volatile bool Record = 0;
volatile bool Start_Recording_Button_First_Clicked=1;
volatile bool Stop_Recording_Button_First_Clicked=1;

//ISR Params
const unsigned long debounceDelay = 10;
volatile unsigned long lastRecInterruptTime = 0;
volatile unsigned long lastStopInterruptTime = 0;

/**
 * @brief Fonction de configuration exécutée une seule fois au démarrage du programme.
 *
 * La fonction `setup()` est appelée une seule fois au démarrage du programme Arduino.
 * Elle configure la communication série (UART) à une vitesse de 115200 bauds.
 * Elle configure les broches des boutons-poussoirs `recPin` et `stopPin` en tant que broches d'entrée avec résistance de rappel activée (INPUT_PULLUP).
 * Elle initialise la carte SD en utilisant `SD.begin(BUILTIN_SDCARD)`.
 * Si la carte SD n'est pas accessible, elle affiche "Unable to access the SD card" sur le moniteur série et attend pendant 500 ms avant de réessayer.
 */
void setup() {
  
  Serial.begin(115200);  // Set's up Serial Communication at certain speed.

  // Configure the pushbutton pins
  pinMode(recPin, INPUT_PULLUP);
  pinMode(stopPin, INPUT_PULLUP);

  // Configure two Pins as an external interrupts (Button Play and Stop)
  attachInterrupt(digitalPinToInterrupt(recPin), recISR, FALLING);
  attachInterrupt(digitalPinToInterrupt(stopPin), stopISR, FALLING);

//Note: Comment this part of code if you are not using the MAX30102 in the platform.--------------------------------------------

  // Setup the MAX30102
  while (!particleSensor.begin()) {
    Serial.println("MAX30102 was not found");
    delay(1000);
  }
  // Configure the MAX30102 
  particleSensor.sensorConfiguration(/*ledBrightness=*/0xFF, /*sampleAverage=*/SAMPLEAVG_1, \
                                  /*ledMode=*/MODE_REDONLY, /*sampleRate=*/SAMPLERATE_800, \
                                  /*pulseWidth=*/PULSEWIDTH_411, /*adcRange=*/ADCRANGE_16384);
  
  //-----------------------------------------------------------------------------------------------------------------------------


}

/**
 * @brief Fonction principale qui s'exécute en boucle indéfiniment après la configuration.
 *
 * La fonction `loop()` est exécutée en boucle une fois que la fonction `setup()` a été exécutée au démarrage du programme.
 * Dans cette boucle, le code est exécuté en continu jusqu'à ce que l'alimentation soit coupée ou que le programme soit interrompu.
 * À chaque itération de la boucle :
 * - On met à jour la variable `currentTime` avec la valeur actuelle de millis() (temps écoulé depuis le démarrage du programme).
 * - On vérifie l'état du bouton `buttonRecord` en appelant la fonction `update()` pour savoir s'il a été pressé ou relâché.
 * - On vérifie l'état du bouton `buttonStop` de la même manière.
 * - On enregistre les données avec la fonction `RawFile.Recording(currentTime - startTime)`.
 * - On utilise une machine à états (switch-case) pour déterminer le comportement du programme en fonction du mode actuel.
 *   - Si le mode est 0 (mode sans écriture sur carte SD) et le bouton `buttonRecord` est appuyé, on passe au mode 1 (mode avec écriture sur carte SD) en appelant `RawFile.startRecording()`.
 *   - Si le mode est 0 et le bouton `buttonRecord` n'est pas appuyé, on continue le streaming des données sans enregistrement sur la carte SD en appelant `RawFile.continueJustStreaming()`.
 *   - Si le mode est 1 (mode avec écriture sur carte SD) et le bouton `buttonStop` est appuyé, on arrête l'enregistrement sur la carte SD en appelant `RawFile.stopRecording()`, on éteint la LED (`digitalWrite(ledpin, LOW)`), et on passe au mode 0 (mode sans écriture sur carte SD).
 *   - Si le mode est 1 et le bouton `buttonStop` n'est pas appuyé, on continue l'enregistrement sur la carte SD en appelant `RawFile.continueRecording()`, et on fait clignoter la LED en appelant `blinkingLight()` pour informer l'utilisateur que le système enregistre sur la carte SD.
 */
void loop() 
{
  currentTime = millis(); 

  RawFile.Streaming_And_Recording_If(currentTime - startTime);

  if(Record&&Start_Recording_Button_First_Clicked)
  {
    if (!(SD.begin(BUILTIN_SDCARD))) 
    {
      Serial.println("Unable to access the SD card");
      Record=0;
      return;
    }
    if(!RawFile.Creat_The_File())
    {  
      Record=0;
      return;
    }

    Start_Recording_Button_First_Clicked=0;
    Stop_Recording_Button_First_Clicked=1;
    startTime = currentTime;
  }

  if(!Record&&Stop_Recording_Button_First_Clicked)
  {
    RawFile.CleanbufferAndCloseFile();
    Stop_Recording_Button_First_Clicked=0;
    Start_Recording_Button_First_Clicked=1;
    digitalWrite(ledpin, LOW);
  }
  if(Record)
  {
    blinkingLight();  // On fait clignoter la LED pour informer l'utilisateur que le système enregistre sur la carte SD
  }

}

/**
 * @brief Fait clignoter la LED pendant l'enregistrement sur la carte SD.
 *
 * La fonction `blinkingLight()` est utilisée pour faire clignoter la LED pendant l'enregistrement sur la carte SD.
 * Elle vérifie si le temps écoulé depuis la dernière inversion de l'état de la LED (lastLight) est supérieur ou égal à 500 millisecondes (0,5 seconde).
 * Si c'est le cas, elle inverse l'état de la LED en utilisant `digitalWrite(ledpin, !digitalRead(ledpin))`, ce qui permet de faire clignoter la LED.
 * Elle met ensuite à jour le temps de la dernière inversion (lastLight) avec le temps actuel (currentTime) pour être utilisé lors de la prochaine itération.
 */
void blinkingLight() {
  if ((currentTime - lastLight) >= 500) {        // Fonction LED qui clignote pendant qu'on écrit sur la carte SD
    digitalWrite(ledpin, !digitalRead(ledpin));  // *************************************************************
    lastLight = currentTime;                     // *************************************************************
  }
}

// Interrupt Service Routine (ISR) for record button
void recISR() {
  unsigned long currentTime = millis();
  if (currentTime - lastRecInterruptTime > debounceDelay) {
    // Execute only if the last interrupt was more than debounceDelay ago
    Serial.println("Record button pressed!");
    Record=1;
    lastRecInterruptTime = currentTime;
  }
}

// Interrupt Service Routine (ISR) for stop button
void stopISR() {
  unsigned long currentTime = millis();
  if (currentTime - lastStopInterruptTime > debounceDelay) {
    // Execute only if the last interrupt was more than debounceDelay ago
    Serial.println("Stop button pressed!");
    Record=0;
    lastStopInterruptTime = currentTime;
  }
}