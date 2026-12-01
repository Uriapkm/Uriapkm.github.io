#include <AccelStepper.h>
#include <MultiStepper.h>

#include <Wire.h>                //enable I2C.
#include <SPI.h>

char computerdata[20];           //we make a 20 byte character array to hold incoming data from a pc/mac/other.
byte received_from_computer = 0; //we need to know how many characters have been received.
bool serial_event = false;       //a flag to signal when data has been received from the pc/mac/other.
byte i = 0;                      //counter used for ph_data array.
byte j = 0;
float s = 0.00;

int a = 0;

#define dirPinY1 49
#define stepPinY1 51

#define dirPinY2 53
#define stepPinY2 48

#define dirPinX 29
#define stepPinX 31

#define dirPinPump1 41    //41
#define stepPinPump1 2     //2


#define stepsPerRevolution 8   //Cuantos más pasos más avanza el eje 

#define Xendstop 37//33libre
#define Yendstop 35
#define Start 39
// 55, 57, 59, 61 las filas --> hay que probar como estan para saber, pero estan por filas
int estado_Xendstop;
int estado_Yendstop;
int estado_Start;

#define EN 8

#define motorInterfaceType 2                                                                //Definition of the motor

AccelStepper stepperX = AccelStepper(motorInterfaceType, stepPinY1, dirPinY1);                    //Definition of the X motor
AccelStepper stepperZ = AccelStepper(motorInterfaceType, stepPinY2, dirPinY2);                    //Definition of the X motor
AccelStepper stepperY = AccelStepper(motorInterfaceType, stepPinX, dirPinX);                    //Definition of the X motor
MultiStepper pareados;

void setup() {
  // Declare pins as output:
  pinMode(EN, OUTPUT);
  pinMode(dirPinX, OUTPUT);
  pinMode(stepPinX, OUTPUT);
  pinMode(dirPinY1, OUTPUT);
  pinMode(stepPinY1, OUTPUT);
  pinMode(dirPinY2, OUTPUT);
  pinMode(stepPinY2, OUTPUT);
  pinMode(dirPinPump1, OUTPUT); pinMode(stepPinPump1, OUTPUT);
    
  pinMode(Xendstop, INPUT);
  pinMode(Yendstop, INPUT);
  pinMode(Start, INPUT);
 // pinMode(Salida, INPUT); // enable filas bombas

  digitalWrite(Xendstop,HIGH);
  digitalWrite(Yendstop,HIGH);
  digitalWrite(Start,HIGH);
 // digitalWrite(Salida,HIGH); // enable filas bombas
  digitalWrite(EN, LOW);                                                 ////////revisar

  Serial.begin(9600);           //enable serial port.
  Wire.begin();                 //enable I2C port.

}

void loop() {
  estado_Start = digitalRead(Start);
    
   if (estado_Start == LOW){ Serial.println("3");
   
    GoHome();  
   
    delay(200); 
     
    //estado_Start = digitalRead(Start);
    
   if (estado_Start == LOW && estado_Xendstop == LOW && estado_Yendstop == LOW){
    Serial.println("Start,LOW2");  
     Serial.println(Start);                                                                                 
    
         FirstPositionPump(370,1360); //max 1920,2900
        Pump(dirPinPump1,stepPinPump1,500);
         delay(5000); // se queda quiero 10segundos
         GoHome();
         
   }
  }
}
