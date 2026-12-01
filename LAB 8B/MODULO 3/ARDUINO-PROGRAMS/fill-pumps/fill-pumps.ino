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
#define dirPinPump2 32    //32
#define stepPinPump2 4     //4
#define dirPinPump3 6   //34
#define stepPinPump3 34    //6
#define dirPinPump4 43    //36
#define stepPinPump4 45    //8
#define dirPinPump5 40  //38 
#define stepPinPump5 12//10
#define dirPinPump6 38   //40
#define stepPinPump6 10//12
#define dirPinPump7 36 //43   
#define stepPinPump7 8//45
#define dirPinPump8 42   //42 
#define stepPinPump8 44  //44
#define dirPinPump9 15    //47
#define stepPinPump9 13   //46
#define dirPinPump10 50   //50
#define stepPinPump10 52    //52
#define dirPinPump11 47  //15
#define stepPinPump11 46    //13
#define dirPinPump12 17   //17
#define stepPinPump12 11   //11
#define dirPinPump13 27  //19
#define stepPinPump13 3    //9
#define dirPinPump14 25  //23
#define stepPinPump14 5    //7
#define dirPinPump15 23  //25
#define stepPinPump15 7   //5
#define dirPinPump16 19    //19//27
#define stepPinPump16 9    //9//3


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
  pinMode(dirPinPump2, OUTPUT); pinMode(stepPinPump2, OUTPUT);
  pinMode(dirPinPump3, OUTPUT); pinMode(stepPinPump3, OUTPUT);
  pinMode(dirPinPump4, OUTPUT); pinMode(stepPinPump4, OUTPUT);
  pinMode(dirPinPump5, OUTPUT); pinMode(stepPinPump5, OUTPUT);
  pinMode(dirPinPump6, OUTPUT); pinMode(stepPinPump6, OUTPUT);
  pinMode(dirPinPump7, OUTPUT); pinMode(stepPinPump7, OUTPUT);
  pinMode(dirPinPump8, OUTPUT); pinMode(stepPinPump8, OUTPUT);
  pinMode(dirPinPump9, OUTPUT); pinMode(stepPinPump9, OUTPUT);
  pinMode(dirPinPump10, OUTPUT); pinMode(stepPinPump10, OUTPUT);
  pinMode(dirPinPump11, OUTPUT); pinMode(stepPinPump11, OUTPUT);
  pinMode(dirPinPump12, OUTPUT); pinMode(stepPinPump12, OUTPUT);
  pinMode(dirPinPump13, OUTPUT); pinMode(stepPinPump13, OUTPUT);
  pinMode(dirPinPump14, OUTPUT); pinMode(stepPinPump14, OUTPUT);
  pinMode(dirPinPump15, OUTPUT); pinMode(stepPinPump15, OUTPUT);
  pinMode(dirPinPump16, OUTPUT); pinMode(stepPinPump16, OUTPUT);
    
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
                                                                                    
        
       
        FirstPositionPump(770,230); //max 1920,2900 // coordenadas de las posiciones
        PumpFast(dirPinPump1,stepPinPump1,200000); // 8000 para llenar los tubos, 10000 para vaciar los tubos --> el vaciado hacerlo un par de veces para asegurar que no quede agua dentro
        PumpSlow(dirPinPump1,stepPinPump1,80);
        delay(1000);
        GoHome();
        delay(1000);
      
        FirstPositionPump(1120,230); //max 1920,2900 // coordenadas de las posiciones
        PumpFast(dirPinPump2,stepPinPump2,200000); // 8000 para llenar los tubos, 10000 para vaciar los tubos --> el vaciado hacerlo un par de veces para asegurar que no quede agua dentro
        PumpSlow(dirPinPump2,stepPinPump2,80);
        delay(1000);
        GoHome();
        delay(1000);
        
       /* FirstPositionPump(1480,230); //max 1920,2900 // coordenadas de las posiciones
        PumpFast(dirPinPump3,stepPinPump3,200000); // 8000 para llenar los tubos, 10000 para vaciar los tubos --> el vaciado hacerlo un par de veces para asegurar que no quede agua dentro
        PumpSlow(dirPinPump3,stepPinPump3,80);
        delay(1000);
        GoHome();
        delay(1000);
        
        FirstPositionPump(470,690); //max 1920,2900 // coordenadas de las posiciones
        PumpFast(dirPinPump4,stepPinPump4,200000); // 8000 para llenar los tubos, 10000 para vaciar los tubos --> el vaciado hacerlo un par de veces para asegurar que no quede agua dentro
        PumpSlow(dirPinPump4,stepPinPump4,80);
        delay(1000);
        GoHome();
        delay(1000);*/
        
        FirstPositionPump(820,680); //max 1920,2900 // coordenadas de las posiciones
        PumpFast(dirPinPump5,stepPinPump5,200000); // 8000 para llenar los tubos, 10000 para vaciar los tubos --> el vaciado hacerlo un par de veces para asegurar que no quede agua dentro
        PumpSlow(dirPinPump5,stepPinPump5,80);
        delay(1000);
        GoHome();
        delay(1000);
        
        FirstPositionPump(1680,570); //max 1920,2900 // coordenadas de las posiciones
        PumpFast(dirPinPump6,stepPinPump6,200000); // 8000 para llenar los tubos, 10000 para vaciar los tubos --> el vaciado hacerlo un par de veces para asegurar que no quede agua dentro
        PumpSlow(dirPinPump6,stepPinPump6,80);
        delay(1000);
        GoHome();
        delay(1000);
        
       /* FirstPositionPump(670,1010); //max 1920,2900 // coordenadas de las posiciones
        PumpFast(dirPinPump7,stepPinPump7,200000); // 8000 para llenar los tubos, 10000 para vaciar los tubos --> el vaciado hacerlo un par de veces para asegurar que no quede agua dentro
        PumpSlow(dirPinPump7,stepPinPump7,80);
        GoHome();
        delay(1000);
        
        FirstPositionPump(1030,1010); //max 1920,2900 // coordenadas de las posiciones
        PumpFast(dirPinPump8,stepPinPump8,200000); // 8000 para llenar los tubos, 10000 para vaciar los tubos --> el vaciado hacerlo un par de veces para asegurar que no quede agua dentro
        PumpSlow(dirPinPump8,stepPinPump8,80);
        GoHome();
        delay(1000);
        
        /*FirstPositionPump(1370,1010); //max 1920,2900 // coordenadas de las posiciones
        PumpFast(dirPinPump9,stepPinPump9,200000); // 8000 para llenar los tubos, 10000 para vaciar los tubos --> el vaciado hacerlo un par de veces para asegurar que no quede agua dentro
        PumpSlow(dirPinPump9,stepPinPump9,80);
        GoHome();
        delay(1000);*/
        
       /* FirstPositionPump(370,120); //max 1920,2900 // coordenadas de las posiciones
        PumpFast(dirPinPump10,stepPinPump10,200000); // 8000 para llenar los tubos, 10000 para vaciar los tubos --> el vaciado hacerlo un par de veces para asegurar que no quede agua dentro
        PumpSlow(dirPinPump10,stepPinPump10,80);
        GoHome();
        delay(1000);
        

            */      
         
   }
  }
}
