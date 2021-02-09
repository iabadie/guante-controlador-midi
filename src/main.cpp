#include <Arduino.h>
#include <MPU6050_tockn.h>
#include "WiFi.h"
#include <WiFiUdp.h>

#define BUZZER 25

const char* ssid     = "Nacho'sHouse";
const char* password = "Elanal1st4nro1";
int contconexion = 0;

WiFiUDP Udp;
MPU6050 mpu6050(Wire);

// void setup()
// {
//   Serial.begin(115200);
//   Serial.println();

//   // Inercial sensor begin
//   Wire.begin();
//   mpu6050.begin();
//   mpu6050.calcGyroOffsets(true);

//   // Wifi conecction Begin
//   WiFi.mode(WIFI_STA);
//   WiFi.begin(ssid, password);
//   while (WiFi.status() != WL_CONNECTED and contconexion <50) {
//     ++contconexion;
//     delay(250);
//     Serial.print(".");
//     delay(250);
//   }
//   if (contconexion <50) {
//       // IPAddress Ip(192,168,1,180); 
//       // IPAddress Gateway(192,168,1,1); 
//       // IPAddress Subnet(255,255,255,0); 
//       // WiFi.config(Ip, Gateway, Subnet); 
      
//       Serial.println("");
//       Serial.println("WiFi conectado");
//       Serial.println(WiFi.localIP());
//   }
//   else { 
//       Serial.println("");
//       Serial.println("Error de conexion");
//   }
//   Udp.begin(1234);
// }

// void loop()
// {
//   Udp.beginPacket("192.168.0.23", 1234);
//   int mils = millis();
//   // Get inertial sensor X data
//   mpu6050.update();
//   float acc = mpu6050.getAccX();
//   // Serial.print("X: ");Serial.print(acc);Serial.print("\n");

//   for(int i=0; i<1024;i++){
//     int old=micros();
//     float analog = abs(acc * 100);
//     // analog = ((analog / 1) - 385);
//     if (i > 512){
//       analog = 255;
//     }
//     else if (analog <= 512){
//       analog = 0;
//     }
//     // float generatedSound = 170 + analog * sin(2 * 3.1415 * 440 * i);
//     Udp.write(int(analog));
//     // Serial.print("----->   ");Serial.print(int(generatedSound));Serial.print("\n");
//     while(micros()-old<87); // 90uSec = 1Sec/11111Hz - 3uSec para los otros procesos
//   }
//   Udp.endPacket();
//   delay(5);
// }


// void loop()
// {
//   Udp.beginPacket("192.168.0.23", 1234);
//   // int mils = millis();
//   // Get inertial sensor X data
//   mpu6050.update();
//   float acc = mpu6050.getAccX() * 10;
//   Serial.print("X: ");Serial.print(acc);Serial.print("->");
//   if (acc > 5) acc = 5;
//   if (acc < -5) acc = -5;
//   acc = float(map(acc, -5, 5, 0, 1));
//   Serial.print(acc);Serial.print("\n");

//   for(int i=0; i<1024;i++){
//     // int old=micros();
//     float analog = 128 + 127 * sin(880 * 2 * PI * i);
//     // analog = map(analog, -1, 1, 0, 255);
//     // float generatedSound = 170 + analog * sin(2 * 3.1415 * 440 * i);
//     Udp.write(int(analog));
//     // Serial.print("----->   ");Serial.print(int(analog));Serial.print("\n");
//     // while(micros()-old<87); // 90uSec = 1Sec/11111Hz - 3uSec para los otros procesos
//   }
//   Udp.endPacket();
//   delay(5);
// }
const float notes[] = {
// C,  C#,    D,   D#,   E,   F,   F#,   G,   G#,   A,   A#,   B
// 131, 139, 147, 156, 165, 175, 185, 196, 208, 220, 233, 247, // Octave 3
// 262, 277, 294, 311, 330, 349, 370, 392, 415, 440, 466, 494, // Octave 4
// 523, 554, 587, 622, 659, 698, 740, 784, 831, 880, 932, 988  // Octave 5
// };
// 329.63, 349.23, 369.99, 392.00, 415.30, 440.00, 466.16, 493.88, 523.25, 554.37, 587.33, 622.25,
659.25, 698.46, 739.99, 783.99, 830.61, 880.00, 932.33, 987.77, 1046.50, 1108.73, 1174.66, 1244.51
// 1318.51, 1396.91, 1479.98, 1567.98, 1661.22, 1760.00, 1864.66, 1975.53, 2093.00, 2217.46, 2349.32, 2489.02
};
const int noteCount = sizeof notes / sizeof notes[0];

int freq = 2000;
int channel = 0;
int resolution = 8;

void setup() {
  Serial.begin(115200);
  Wire.begin();
  mpu6050.begin();
  mpu6050.calcGyroOffsets(true);
  ledcSetup(channel, freq, resolution);
  ledcAttachPin(BUZZER, channel);  
}

void loop() {
  float acc = 0;
  for (int i = 0; i < 10; i = i + 1) {
    mpu6050.update();
    acc += mpu6050.getAccX();
  }
  acc /= 10.0;
  acc *= 10.0;
  
  // float mappedtoFreq = notes[map(acc, -20, 20, 0, noteCount - 1)];
  float mappedtoFreq = map(acc, -20, 20, 659, 1245);
  Serial.print("\nX: ");Serial.print(acc);Serial.print(" -> ");Serial.print(mappedtoFreq);
  ledcWriteTone(channel, mappedtoFreq);
  // delay(5);
  // for (int dutyCycle = 0; dutyCycle <= 255; dutyCycle=dutyCycle+10){
  //   ledcWrite(channel, dutyCycle);
  //   delay(1000);
  // }
  // ledcWrite(channel, 125);
  // for (int freq = 255; freq < 10000; freq = freq + 250){
  //    ledcWriteTone(channel, freq);
  //    delay(1000);
  // }
}