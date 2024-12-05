#include <SD.h>
#include "AudioShield.h"
#include "RawFile.h"


#define FILE_BASE_NAME "ALL_DATA"

#define SIZE_BUFFER SIZE_BUFFER_AUDIO + 24     // depend on the csvdata size (actually 24)

const int chipSelect = BUILTIN_SDCARD;
const uint8_t BASE_NAME_SIZE = sizeof(FILE_BASE_NAME) - 1;
char fileName1[] = FILE_BASE_NAME "00.raw";

//extern Sensors Sensors;
extern AudioShield AudioMic;


uint32_t current;
uint32_t last;
uint32_t difference;
uint64_t SaveTime=0;

/**
 * @brief Démarre l'enregistrement des données dans un fichier.
 *
 * Cette fonction est appelée pour commencer l'enregistrement des données dans un fichier SD.
 * Le nom du fichier est généré de manière incrémentielle pour éviter les conflits de noms de fichiers existants.
 * Une fois le nom de fichier généré, un fichier est ouvert en mode écriture (FILE_WRITE) pour l'enregistrement des données.
 * Si aucun nom de fichier disponible n'a pu être généré, un message d'erreur est affiché sur le port série.
 */
uint8_t RawFile::Creat_The_File() {
  Serial.println("startRecording");

  while (SD.exists(fileName1)) {
    if (fileName1[BASE_NAME_SIZE + 1] != '9') {
      fileName1[BASE_NAME_SIZE + 1]++;
    } else if (fileName1[BASE_NAME_SIZE] != '9') {
      fileName1[BASE_NAME_SIZE + 1] = '0';
      fileName1[BASE_NAME_SIZE]++;
    } else {
      Serial.println(("Can't create file name"));
      return 0;
    }
  }

  frec = SD.open(fileName1, FILE_WRITE);
  return 1;
}


RawFile::RawFile() {}

/**
 * @brief Effectue l'acquisition des données du fichier brut (RawFile).
 *
 * Cette fonction est responsable d'acquérir les données des différents capteurs
 * et de les stocker dans la structure csvData.
 *
 * @param currentTime Le temps actuel utilisé pour mettre à jour le champ currentTime de csvData.
 * @return Retourne true si l'acquisition des données audio a réussi, sinon false.
 */
bool RawFile::acquire(int currentTime) {
  if (AudioMic.acquire()) {

    csvData.currentTime = currentTime;
    csvData.earHB = _SignalPPG.acquire();
    csvData.heartHB = _SignalECG.acquire();
    csvData.breath = _Breathing.acquire();
    csvData.therm = (int16_t)(analogRead(A3) * 2 - 200);
    _Accel.acquire();
    csvData.accelx = _Accel.xvar;
    csvData.accely = _Accel.yvar;
    csvData.accelz = _Accel.zvar;

    return true;
  }
  return false;
}

/**
 * @brief Enregistre les données dans un fichier et effectue certaines actions périodiques.
 *
 * Cette fonction est responsable d'enregistrer les données dans un fichier SD en appelant la fonction RawFile::acquire
 * pour obtenir les données à enregistrer. Si record_flag est activé, elle enregistre les données dans le fichier.
 * Elle effectue également des actions périodiques en utilisant un compteur statique (tx). Toutes les 20 itérations, les données
 * de la structure csvData sont imprimées sur le port série au format CSV. Ensuite, les données sont envoyées via la communication UART
 * à l'aide de la fonction _ComUART1.mainUART.
 *
 * @param currentTime Le temps actuel utilisé pour l'acquisition des données.
 */
void RawFile::Streaming_And_Recording_If(int currentTime) {

  if (RawFile::acquire(currentTime)) {
        
  current=micros();
    
    if (Record) 
    {
      byte buffer[SIZE_BUFFER];
      byte* ptr = buffer;

      memcpy(ptr, AudioMic.audio_buffer, sizeof(AudioMic.audio_buffer));
      ptr += sizeof(AudioMic.audio_buffer);
      memcpy(ptr, &csvData, sizeof(csvData));

      if(!frec.write(buffer, sizeof(buffer)))
      {
        Record=0;
        Start_Recording_Button_First_Clicked=1;
        SaveTime=0;
        return;
      }
      
      SaveTime++;
      if(SaveTime>=(Period_Of_Auto_Saving/2)) //every 5 mins
      {
        frec.flush();
        last=micros();
        difference=last-current;
        Serial.println(difference);
        SaveTime=0;
      } 
    }

    static long int tx = 0;
    char FileBuffer[50];
    // Faire la meme chose pour l'ecriture SD static int tx = 0;
    tx++;
    
    if (tx == (SamplingRateOfStreaminandRecording/SamplingRateOfWritingToTheTerminal)) {
      sprintf(FileBuffer, "%d,%d,%d,%d,%d,%f,%f,%f",
              csvData.currentTime,
              csvData.earHB,
              csvData.heartHB,
              csvData.breath,
              csvData.therm,
              csvData.accelx,
              csvData.accely,
              csvData.accelz);
      Serial.println(FileBuffer);
      tx = 0;
    }

    _ComUART1.mainUART(csvData.earHB, csvData.heartHB / 3, csvData.breath/3 , csvData.therm / 2, csvData.accelx * 15, csvData.accely * 15, csvData.accelz * 15);


        last=micros();
        difference=last-current;
        Serial.println(difference);
  }
}



/**
 * @brief Arrête l'enregistrement des données et effectue des actions de nettoyage.
 *
 * Cette fonction est appelée pour arrêter l'enregistrement des données. Elle effectue les étapes suivantes :
 * - Appelle la fonction AudioMic.cleaningBuffer() pour effectuer des actions de nettoyage liées au tampon audio.
 * - Désactive le drapeau record_flag pour arrêter l'enregistrement des données dans le fichier SD lors des appels ultérieurs à la fonction RawFile::Recording.
 * - Ferme le fichier actuellement ouvert (frec) pour l'enregistrement des données.
 * - Affiche un message sur le port série indiquant que l'enregistrement a été arrêté.
 */
void RawFile::CleanbufferAndCloseFile() {
  AudioMic.cleaningBuffer();
  frec.close();
  Serial.println("Stop Recording");
}

