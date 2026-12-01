#include <AccelStepper.h>
#include <MultiStepper.h>

#include <Wire.h>                //enable I2C.
#include <SPI.h>

#define dirPinY1 29
#define stepPinY1 31

#define dirPinY2 51
#define stepPinY2 53

#define dirPinX 48
#define stepPinX 49

#define dirPinPump4 46
#define stepPinPump4 47

#define dirPinPump11 7
#define stepPinPump11 4

#define dirPinPumpAB1 36
#define stepPinPumpAB1 37

#define dirPinPumpAB2 34
#define stepPinPumpAB2 35

#define dirPinPumpAB3 38
#define stepPinPumpAB3 39

#define stepsPerRevolution 8   //Cuantos más pasos más avanza el eje 

#define Xendstop 1
#define Yendstop 2
#define Start 3
int estado_Xendstop;
int estado_Yendstop;
int estado_Start;

#define EN 8

#define motorInterfaceType 1                                                                //Definition of the motor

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
  

  pinMode(dirPinPump4, OUTPUT);
  pinMode(stepPinPump4, OUTPUT);
  pinMode(dirPinPump11, OUTPUT);
  pinMode(stepPinPump11, OUTPUT);

  pinMode(dirPinPumpAB1, OUTPUT);
  pinMode(stepPinPumpAB1, OUTPUT);
  pinMode(dirPinPumpAB2, OUTPUT);
  pinMode(stepPinPumpAB2, OUTPUT);
  pinMode(dirPinPumpAB3, OUTPUT);
  pinMode(stepPinPumpAB3, OUTPUT);
  
  pinMode(Xendstop, INPUT);
  pinMode(Yendstop, INPUT);
  pinMode(Start, INPUT);

  digitalWrite(Xendstop,HIGH);
  digitalWrite(Yendstop,HIGH);
  digitalWrite(Start,HIGH);
  digitalWrite(EN, LOW);

  Serial.begin(9600);           //enable serial port.
  Wire.begin();                 //enable I2C port.

}

void loop() {
  
  //if (digitalRead(Start) == LOW){  //TAL Y COMO ESTÁ CONECTADO, CUANDO PULSAS SE MUEVE
  // Serial.print("Xboton");
  // GoHome();
   
    
   //if (digitalRead(Start) == LOW){

         ////////////////////////////////////////////////////////////////////////PUMP AB1 POSICION 1
                                                                               
         FirstPositionPump(665,140);     // coordenadas de la mesa XY

         //PumpSlow(dirPinPumpAB1,stepPinPumpAB1,5526);  // steps para calibrar los ml que necesites
       //  delay(1000);

         GoHome();

         ////////////////////////////////////////////////////////////////////////PUMP AB1 POSICION 2
                                                                                             
       //  FirstPositionPump(1110,140);         

         /*PumpSlow(dirPinPumpAB1,stepPinPumpAB1,5526); 

         delay(1000);

         GoHome();
         
                  ////////////////////////////////////////////////////////////////////////PUMP AB1 POSICION 3
                                                                                             
         FirstPositionPump(1555,140);         

         PumpSlow(dirPinPumpAB1,stepPinPumpAB1,5526); 
         delay(1000);

         GoHome();
         
          ////////////////////////////////////////////////////////////////////////PUMP AB1  POSICION 4
                                                                                             
        FirstPositionPump(665,1065);         

         PumpSlow(dirPinPumpAB1,stepPinPumpAB1,5526); 
         
       
        delay(1000);

        GoHome();

            ////////////////////////////////////////////////////////////////////////PUMP AB1 POSICION 5
                                                                                             
        FirstPositionPump(1110,1065);         

         PumpSlow(dirPinPumpAB1,stepPinPumpAB1,4837); 
         delay(1000);

         GoHome();
                  ////////////////////////////////////////////////////////////////////////PUMP AB1 POSICION 6
                                                                                             
         FirstPositionPump(1555,1065);         

         PumpSlow(dirPinPumpAB1,stepPinPumpAB1,4837); 
         delay(1000);

         GoHome();

         ////////////////////////////////////////////////////////////////////////PUMP AB1 POSICION 7
                                                                                             
         FirstPositionPump(665,1970);         

         PumpSlow(dirPinPumpAB1,stepPinPumpAB1,4837); 

         delay(1000);

         GoHome();
         
                  ////////////////////////////////////////////////////////////////////////PUMP AB1 POSICION 8
                                                                                             
         FirstPositionPump(1100,1970);         

         PumpSlow(dirPinPumpAB1,stepPinPumpAB1,4140); 
         delay(1000);

         GoHome();
         
          ////////////////////////////////////////////////////////////////////////PUMP AB1  POSICION 9
                                                                                             
        FirstPositionPump(1560,1975);         

         PumpSlow(dirPinPumpAB1,stepPinPumpAB1,4140); 
         
       
        delay(1000);

        GoHome();

            ////////////////////////////////////////////////////////////////////////PUMP AB1 POSICION 10
                                                                                             
        FirstPositionPump(665,2900);         

        PumpSlow(dirPinPumpAB1,stepPinPumpAB1,4140); 
         delay(1000);

         GoHome();*/

         ////////////////////////////////////////////////////////////////////////PUMP AB2 POSICION 1

        /* FirstPositionPump(675,380);
         
         PumpSlow(dirPinPumpAB2,stepPinPumpAB2,1820);                             
         
         delay(1000);

         GoHome();

         ////////////////////////////////////////////////////////////////////////PUMP AB2 POSICION 2

         FirstPositionPump(1100,380);
         
         PumpSlow(dirPinPumpAB2,stepPinPumpAB2,1820); //                        
         
         delay(1000);

         GoHome();
         
        ////////////////////////////////////////////////////////////////////////PUMP AB2 POSICION 3
                                                                                             
         FirstPositionPump(1555,380);         

         PumpSlow(dirPinPumpAB2,stepPinPumpAB2,1820); 
         delay(1000);

         GoHome();

          ////////////////////////////////////////////////////////////////////////PUMP AB2 POSICION 4

         FirstPositionPump(675,1330);
         
         PumpSlow(dirPinPumpAB2,stepPinPumpAB2,1820); //                           
         
         delay(1000);

         GoHome();
         
          ////////////////////////////////////////////////////////////////////////PUMP AB2 POSICION 5

         FirstPositionPump(1100,1330);
         
         PumpSlow(dirPinPumpAB2,stepPinPumpAB2,1220); //                       
         
         delay(1000);

         GoHome();
         
          ////////////////////////////////////////////////////////////////////////PUMP AB2 POSICION 6

         FirstPositionPump(1555,1330);
         
         PumpSlow(dirPinPumpAB2,stepPinPumpAB2,1220); //                        
         
         delay(1000);

         GoHome();

          ////////////////////////////////////////////////////////////////////////PUMP AB2 POSICION 7

         FirstPositionPump(675,2220);
         
         PumpSlow(dirPinPumpAB2,stepPinPumpAB2,1220); //                           
         
         delay(1000);

         GoHome();
           ////////////////////////////////////////////////////////////////////////PUMP AB2 POSICION 8

         FirstPositionPump(1100,2220);
         
         PumpSlow(dirPinPumpAB2,stepPinPumpAB2,620); //                           
         
         delay(1000);

         GoHome();
         
          ////////////////////////////////////////////////////////////////////////PUMP AB2 POSICION 9

         FirstPositionPump(1555,2220);
         
         PumpSlow(dirPinPumpAB2,stepPinPumpAB2,620); //                       
         
         delay(1000);

         GoHome();
          ////////////////////////////////////////////////////////////////////////PUMP AB2 POSICION 10

         FirstPositionPump(665,3170);
         
         PumpSlow(dirPinPumpAB2,stepPinPumpAB2,620); //                        
         
         delay(1000);

         GoHome();*/

         ////////////////////////////////////////////////////////////////////////PUMP AB3 POSICION 1

       /*  FirstPositionPump(800,140);   

         PumpSlow(dirPinPumpAB3,stepPinPumpAB3,3155);  //    

         delay(1000);
         
         GoHome();

        ////////////////////////////////////////////////////////////////////////PUMP AB3 POSICION 2

        FirstPositionPump(1230,140);   

        PumpSlow(dirPinPumpAB3,stepPinPumpAB3,3155);  //

        delay(1000);
         
         GoHome();
         
          ////////////////////////////////////////////////////////////////////////PUMP AB3 POSICION 3

        FirstPositionPump(1660,140);   

        PumpSlow(dirPinPumpAB3,stepPinPumpAB3,3155);  //3584 steps - 5ml     2329 steps - 3ml    

         delay(1000);
        
         GoHome();

        
        ////////////////////////////////////////////////////////////////////////PUMP AB3 POSICION 4

        FirstPositionPump(800,1065);   

        PumpSlow(dirPinPumpAB3,stepPinPumpAB3,3155);  //3584 steps - 5ml     2329 steps - 3ml    

         delay(1000);
        
         GoHome();

        ////////////////////////////////////////////////////////////////////////PUMP AB3 POSICION 5

        FirstPositionPump(1230,1065);   

         PumpSlow(dirPinPumpAB3,stepPinPumpAB3,3155);  //3584 steps - 5ml     2329 steps - 3ml    

         delay(1000);
         
         GoHome();
          ////////////////////////////////////////////////////////////////////////PUMP AB3 POSICION 6

        FirstPositionPump(1660,1065);   

        PumpSlow(dirPinPumpAB3,stepPinPumpAB3,3155);  //

        delay(1000);
         
         GoHome();
         
          ////////////////////////////////////////////////////////////////////////PUMP AB3 POSICION 7

        /*FirstPositionPump(800,1970);   

        PumpSlow(dirPinPumpAB3,stepPinPumpAB3,3950);  //3584 steps - 5ml     2329 steps - 3ml    

         delay(1000);
        
         GoHome();

        
        ////////////////////////////////////////////////////////////////////////PUMP AB3 POSICION 8

        FirstPositionPump(1230,1970);   

        PumpSlow(dirPinPumpAB3,stepPinPumpAB3,3950);  //3584 steps - 5ml     2329 steps - 3ml    

         delay(1000);
        
         GoHome();

        ////////////////////////////////////////////////////////////////////////PUMP AB3 POSICION 9

        FirstPositionPump(1680,1970);   

         PumpSlow(dirPinPumpAB3,stepPinPumpAB3,3950);  //3584 steps - 5ml     2329 steps - 3ml    

         delay(1000);
         
         GoHome();
         
          ////////////////////////////////////////////////////////////////////////PUMP AB3 POSICION 10

        FirstPositionPump(800,2900);   

         PumpSlow(dirPinPumpAB3,stepPinPumpAB3,3950);  //3584 steps - 5ml     2329 steps - 3ml    

         delay(1000);
         
         GoHome();

         ////////////////////////////////////////////////////////////////////////PUMP 4 AGUA Posicion 1
         
        /* //FirstPositionPump(285,340);    

         //Pump(dirPinPump4,stepPinPump4,2638);  //
         
         //delay(1000);

          //GoHome();

         ////////////////////////////////////////////////////////////////////////PUMP 4 AGUA Posicion 2
         
         //FirstPositionPump(730,340);    

         //Pump(dirPinPump4,stepPinPump4,2638);  
         
         //delay(1000);

         //GoHome();

         ////////////////////////////////////////////////////////////////////////PUMP 4 AGUA Posicion 4
         
         //FirstPositionPump(285,1290);    

        //Pump(dirPinPump4,stepPinPump4,2638);  
         
        // delay(1000);

        // GoHome();

         ////////////////////////////////////////////////////////////////////////PUMP 4 AGUA Posicion 5
         
        //FirstPositionPump(730,1290);    

         //Pump(dirPinPump4,stepPinPump4,2638);  
         
        // delay(1000);

        // GoHome();

         ////////////////////////////////////////////////////////////////////////PUMP 11 ETANOL Posicion 1
         
         //FirstPositionPump(790,375);    

        // Pump(dirPinPump11,stepPinPump11,3940);  
         
         //delay(1000);

         //GoHome();

         ////////////////////////////////////////////////////////////////////////PUMP 11 ETANOL Posicion 2
         
         //FirstPositionPump(1230,380);    

        // Pump(dirPinPump11,stepPinPump11,3940);  
         
         //delay(1000);

         //GoHome();

         ////////////////////////////////////////////////////////////////////////PUMP 11 ETANOL Posicion 4
         
         //FirstPositionPump(790,1290);    

        // Pump(dirPinPump11,stepPinPump11,3940);  
         
       //  delay(1000);

        // GoHome();

         ////////////////////////////////////////////////////////////////////////PUMP 11 ETANOL Posicion 5
         
         //FirstPositionPump(1240,1300);    

         //Pump(dirPinPump11,stepPinPump11,3940);  
         
        // delay(1000);

        // GoHome();*/
        // }
   // }
}

//*************************************************************************************************************************
//************************************** FUNCTIONS ************************************************************************
//*************************************************************************************************************************

void GoHome(){
  
  estado_Xendstop = digitalRead(Xendstop);
  estado_Yendstop = digitalRead(Yendstop);

//X axis go home
  do {
  
  digitalWrite(dirPinX, LOW);

  digitalWrite(stepPinX, HIGH);
  delayMicroseconds(1000);
  digitalWrite(stepPinX, LOW);
  delayMicroseconds(1000);
  
  } while (digitalRead(Xendstop) == HIGH);

//Y axis go home
  do {
  
  digitalWrite(dirPinY1, HIGH);
  digitalWrite(dirPinY2, HIGH);

  
  digitalWrite(stepPinY1, HIGH);
  digitalWrite(stepPinY2, HIGH);
  delayMicroseconds(1000);
  digitalWrite(stepPinY1, LOW);
  digitalWrite(stepPinY2, LOW);
  delayMicroseconds(1000);
  
  }while (digitalRead(Yendstop) == HIGH);

  delay(1000);
}

//Función para ir al primer tubo con la bomba 1
void FirstPositionPump(int distanceX, int distanceY){

    //Va hacia la derecha
    digitalWrite(dirPinX, HIGH);
    
    for (int i = 0; i < distanceX; i++) {    
      digitalWrite(stepPinX, HIGH);
      delayMicroseconds(1000);
      digitalWrite(stepPinX, LOW);
      delayMicroseconds(1000);
    }

    //Va hacia abajo
    digitalWrite(dirPinY1, LOW);
    digitalWrite(dirPinY2, LOW);

    // These four lines result in 1 step:
    for (int i = 0; i < distanceY; i++) { 
      digitalWrite(stepPinY1, HIGH);
      digitalWrite(stepPinY2, HIGH);
      delayMicroseconds(1000);
      digitalWrite(stepPinY1, LOW);
      digitalWrite(stepPinY2, LOW);
      delayMicroseconds(1000);
    }
    delay(1000);
}


//Función para ir hacia la derecha en el eje X
void StepperRight(int distance){
    
    //Va hacia la derecha
    digitalWrite(dirPinX, HIGH);

    for (int i = 0; i < distance; i++) {    
      digitalWrite(stepPinX, HIGH);
      delayMicroseconds(1000);
      digitalWrite(stepPinX, LOW);
      delayMicroseconds(1000);
    }
    delay(1000);
}

//Función para ir hacia la izquierda en el eje X
void StepperLeft(int distance){
  
    //Va hacia la izquierda
    digitalWrite(dirPinX, LOW);

    for (int i = 0; i < distance; i++) {    
      digitalWrite(stepPinX, HIGH);
      delayMicroseconds(1000);
      digitalWrite(stepPinX, LOW);
      delayMicroseconds(1000);
    
    }
    delay(1000);
}

//Función para ir hacia abajo en el eje Y
void StepperDown(int distance){

  // The Z axis goes down
  digitalWrite(dirPinY1, LOW);
  digitalWrite(dirPinY2, LOW);

  //Spin the stepper motor 5 revolutions fast:
  for (int i = 0; i < distance; i++) {
    // These four lines result in 1 step:
    digitalWrite(stepPinY1, HIGH);
    digitalWrite(stepPinY2, HIGH);
    delayMicroseconds(1000);
    digitalWrite(stepPinY1, LOW);
    digitalWrite(stepPinY2, LOW);
    delayMicroseconds(1000);
  }
  delay(1000);
}

//Función para ir hacia arriba en el eje Y
void StepperUp(int distance){

  // The Z axis goes up
  digitalWrite(dirPinY1, HIGH);
  digitalWrite(dirPinY2, HIGH);

  // Spin the stepper motor 5 revolutions fast:
  for (int i = 0; i < distance; i++) {
    // These four lines result in 1 step:
    digitalWrite(stepPinY1, HIGH);
    digitalWrite(stepPinY2, HIGH);
    delayMicroseconds(1000);
    digitalWrite(stepPinY1, LOW);
    digitalWrite(stepPinY2, LOW);
    delayMicroseconds(1000);
  }
  delay(1000);
}

void PumpSlow(int dir, int step_, int steps){
  
         digitalWrite(dir, LOW);
         
         for (long int i = 0; i < steps; i++) {             
            digitalWrite(step_, HIGH);
            //delayMicroseconds(1000);                      
            delayMicroseconds(16300);                         // 5910 are 7.55ml - 7550ul -- PUMP 1 
            digitalWrite(step_, LOW);                       // 391 are 0.5ml - 500ul  -- PUMP 2 
            //delayMicroseconds(1000);
            delayMicroseconds(16300);                         // 3914 are 5ml - 5000ul -- PUMP 3 
         }                                                   
  

}

void PumpFast(int dir, int step_, int steps){
  
         digitalWrite(dir, LOW);
         
         for (long int i = 0; i < steps; i++) {             
            digitalWrite(step_, HIGH);
            delayMicroseconds(5000);                      
            //delayMicroseconds(16300);                         // 5910 are 7.55ml - 7550ul -- PUMP 1 
            digitalWrite(step_, LOW);                       // 391 are 0.5ml - 500ul  -- PUMP 2 
            delayMicroseconds(5000);
            //delayMicroseconds(16300);                         // 3914 are 5ml - 5000ul -- PUMP 3 
         }                                                   
  

}
