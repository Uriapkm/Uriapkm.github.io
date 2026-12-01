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
 
  //Serial.println(Xendstop);
 // digitalWrite(Salida, HIGH); // para el enable de las bombas por filas, cuando este en HIGH NO van a funcionar, y si esta en low SI que va a funcionar
  if (digitalRead(Start) == LOW){                  //TAL Y COMO ESTÁ CONECTADO, CUANDO PULSAS SE MUEVE
   // delay(500);
    GoHome();
    
   if (digitalRead(Start) == LOW){
                                                                                  
        
        FirstPositionPump(300,300); //max 1920,2900
           // PROGRAMA PARA ORDEN AB1,AB2,AB3, H2O EN POSICIÓN 1  
         //Pump(dirPinPump13,stepPinPump13,230);  ////////////////////////////////////////////////////// PUMP AB1
        
        //
         StepperDown(290);
        // Pump(dirPinPump14,stepPinPump14,213); //
         delay(1000);
         
         GoHome();
        // delay(120000);   //Wait 2 minutes    1000 = 1 second

       //  FirstPositionPump(795,140);
       //  Pump(dirPinPump15,stepPinPump15,225); //
         delay(1000);
        // StepperLeft(530);
       //  StepperDown(220);
        // Pump(dirPinPump8,stepPinPump8,220);  //
       //  delay(1000);

         GoHome();

        // FirstPositionPump(1100,140);    // PROGRAMA PARA ORDEN AB1,AB2,AB3, ETHANOL EN POSICION 2 
        // if (digitalRead(Start) == LOW) {   //POSICIÓN 2
        // Pump(dirPinPump11,stepPinPump11,201); 
        // delay(1000);
        // StepperDown(300);
        // Pump(dirPinPump12,stepPinPump12,213);  
        // delay(1000);
         
       // GoHome();
        //delay(120000);   //Wait 2 minutes    1000 = 1 second

        // FirstPositionPump(1230,140);
        // Pump(dirPinPumpAB3,stepPinPumpAB3,2285);  
        // delay(1000);
        // StepperDown(300);
        // Pump(dirPinPump11,stepPinPump11,2370);  
        // delay(1000);

         //GoHome();
    
        // FirstPositionPump(790,1070);       // PROGRAMA PARA ORDEN AB3,AB2,AB1, H2O EN POSICION 4 
        // if (digitalRead(Start) == LOW){      //FILL VIAL 3
        // Pump(dirPinPumpAB3,stepPinPumpAB3,2285);  //3584 steps - 5ml     2329 steps - 3ml    //PUMP 3
        // delay(1000);
        // StepperLeft(140); 
        // StepperDown(230);
        // Pump(dirPinPumpAB2,stepPinPumpAB2,2130); 
        // delay(1000);
         
        //  GoHome();
        //delay(120000);   //Wait 2 minutes    1000 = 1 second
        
        // FirstPositionPump(665,1070);
        // Pump(dirPinPumpAB1,stepPinPumpAB1,2301);   
        // delay(1000);
        // StepperLeft(380); // comprobar que cuadre la bomba del agua en el vial
        // StepperDown(230);
        // Pump(dirPinPump4,stepPinPump4,2790);  
        // delay(1000);
        
        // GoHome();
        
         //  FirstPositionPump(1230,1090); // PROGRAMA PARA ORDEN AB3,AB2,AB1, ETHANOL   EN POSICION 5 
        // if (digitalRead(Start) == LOW){      //FILL VIAL 4
        // Pump(dirPinPumpAB3,stepPinPumpAB3,2285); 
          // delay(2000);
          // StepperLeft(130); // hay que comprobar que cuadre esta posicion la bomba 2 en el vial
          // StepperDown(230);
        // Pump(dirPinPumpAB2,stepPinPumpAB2,2130); 
           //delay(1000);
         
           //GoHome();
        // delay(120000);   //Wait 2 minutes    1000 = 1 second
            
           //FirstPositionPump(1100,1070);
        // Pump(dirPinPumpAB1,stepPinPumpAB1,2301);
           //delay(2000);
           //StepperDown(230);
           //StepperRight(130); // comprobar que el etahnol este en el vial
        // Pump(dirPinPump11,stepPinPump11,2370);  
           //delay(2000);
          
           //GoHome();
            
        // FirstPositionPump(1010,610);
        // if (digitalRead(Start) == LOW){      //FILL VIAL 5
        // Pump(dirPinPump3,stepPinPump3,3584);  //3584 steps - 5ml     2329 steps - 3ml    //PUMP 3
        // delay(1000);
        // StepperLeft(255);
        // Pump(dirPinPump2,stepPinPump2,3110); //385 steps - 0.5ml   2300 steps - 3ml   3110 steps - 4ml 
        // delay(1000);
         
        // GoHome();        
        // delay(120000);   //Wait 2 minutes    1000 = 1 second
        // FirstPositionPump(755,1090);
        // Pump(dirPinPump1,stepPinPump1,4210); //5500 steps - 7.5ml     5123 - 7ml     4753 steps - 6.5ml  4390 - 6ml  4027 - 5.5ml  3960 - 5ml  3153 - 4ml ////PUMP 1 
        // delay(1000);
        // StepperUp(280);
        // Pump(dirPinPump4,stepPinPump4,2790);  //1920 steps - 2.66ml  1083 - 1.5ml 1520 - 2ml  1857 steps - 2.5 ml  2210 - 3ml  2615 - 3.5ml  3005 - 4ml ////PUMP 4
        // delay(1000);
                
        // GoHome();
        // FirstPositionPump(1480,610);
        // if (digitalRead(Start) == LOW){      //FILL VIAL 6
        // Pump(dirPinPump3,stepPinPump3,3584);  //3584 steps - 5ml     2329 steps - 3ml    //PUMP 3
        // delay(1000);
        // StepperLeft(255);
        // Pump(dirPinPump2,stepPinPump2,3110); //385 steps - 0.5ml   2300 steps - 3ml   3110 steps - 4ml 
        // delay(1000);
         
        // GoHome();
        // delay(120000);   //Wait 2 minutes    1000 = 1 second
                         
        // FirstPositionPump(1225,1090);
        // Pump(dirPinPump1,stepPinPump1,4210); //5500 steps - 7.5ml     5123 - 7ml     4753 steps - 6.5ml  4390 - 6ml  4027 - 5.5ml  3960 - 5ml  3153 - 4ml //PUMP 1
        // delay(1000);
        // StepperUp(280);
        // Pump(dirPinPump4,stepPinPump4,2790);  //1920 steps - 2.66ml  1083 - 1.5ml 1520 - 2ml  1857 steps - 2.5 ml  2210 - 3ml  2615 - 3.5ml  3005 - 4ml //PUMP 4
        // delay(1000);
                   
        // GoHome();
        // FirstPositionPump(1010,1080);
                          
//              }
//            }
//          }
//        }
//      } 
            
    }
  }
}
