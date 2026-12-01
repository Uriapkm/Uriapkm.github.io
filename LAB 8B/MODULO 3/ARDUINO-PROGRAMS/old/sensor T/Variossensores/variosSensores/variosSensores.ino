#include <OneWire.h>                
#include <DallasTemperature.h>
 
OneWire ourWire(2);                //Se establece el pin 2  como bus OneWire
 
DallasTemperature sensors(&ourWire); //Se declara una variable u objeto para nuestro sensor

//DeviceAddress address1 = {0x28, 0xC2, 0x7E, 0x57, 0x4, 0xE1, 0x3C, 0x4C};//dirección del sensor 1
DeviceAddress address2 = {0x28, 0x9A, 0xFC, 0x57, 0x4, 0xE1, 0x3C, 0x8B};//dirección del sensor 2
DeviceAddress address3 = {0x28, 0x3D, 0x6, 0x57, 0x4, 0xE1, 0x3C, 0x49};//dirección del sensor 3
DeviceAddress address4 = {0x28, 0x70, 0x48, 0x57, 0x4, 0xE1, 0x3C, 0x3D};// direccion del sensor 4
DeviceAddress address5 = {0x28, 0xA4, 0x1B, 0x57, 0x4, 0xE1, 0x3C, 0xFE}; // direccion del sensor 5



void setup() {
delay(1000);
Serial.begin(9600);
sensors.begin();   //Se inicia el sensor
}
 
void loop() {
  
sensors.requestTemperatures();   //envía el comando para obtener las temperaturas
//float temp1= sensors.getTempC(address1);//Se obtiene la temperatura en °C del sensor 1
float temp2= sensors.getTempC(address2);//Se obtiene la temperatura en °C del sensor 2
float temp3= sensors.getTempC(address3);//Se obtiene la temperatura en °C del sensor 3
float temp4= sensors.getTempC(address4);//Se obtiene la temperatura en °C del sensor 4
float temp5= sensors.getTempC(address5);//Se obtiene la temperatura en °C del sensor 5

//Serial.print("Temperatura 1 = ");
//Serial.print(temp1);
//Serial.print(" C");
//Serial.print("Temperatura 2 = ");
//Serial.print(temp2);
//Serial.print(" C");
Serial.print("   Temperatura 3 = ");
Serial.print(temp3);
Serial.print(" C");
Serial.print("   Temperatura 4 = ");
Serial.print(temp4);
Serial.println(" C");
//Serial.print("   Temperatura 5 = ");
//Serial.print(temp5);
//Serial.println(" C");
delay(1000);                         
}
