#include <AccelStepper.h>
#include <MultiStepper.h>
#include <EEPROM.h>

#include <Wire.h>                //enable I2C.
#include <SPI.h>

char computerdata[20];           //we make a 20 byte character array to hold incoming data from a pc/mac/other.
byte received_from_computer = 0; //we need to know how many characters have been received.
bool serial_event = false;       //a flag to signal when data has been received from the pc/mac/other.
byte i = 0;                      
byte j = 0;
float s = 0.00;
bool Menu = false;               //flag for menu
bool Manual = false;             //flag to launch the pumps
bool fNext = true;
const char* Pump_array[90];      
byte Pump_per_position[17];     
byte Pump_order[17];
float Param_Position[16][17][3];
int CoordX[16][17];
int CoordY[16][17];
int Position[3];
int dirPin, stepPin;

const short MenuPin = 2;

//void DirStepPin(int npump, int* dirPin, int* stepPin);

int a = 0;

#define dirPinY1 49
#define stepPinY1 51

#define dirPinY2 53
#define stepPinY2 48

#define dirPinX 29
#define stepPinX 31

#define stepsPerRevolution 8   //Cuantos más pasos más avanza el eje 

#define Xendstop 37//33libre
#define Yendstop 35
//#define Start 39
// 55, 57, 59, 61 las filas --> hay que probar como estan para saber, pero estan por filas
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
  
  for(int i=1; i<=16; i++)
  {
    DirStepPin(i);
    pinMode(dirPin, OUTPUT);
    pinMode(stepPin, OUTPUT);
  }
  
  //Coordinates of pumps in each position
  CoordX[1][1] = 790;   //1 [position][pump]
  CoordY[1][1] = 215;
  CoordX[2][1] = 1235;   //2
  CoordY[2][1] = 210;
  CoordX[3][1] = 1685;   //3 
  CoordY[3][1] = 205;
  CoordX[4][1] = 795;   //4
  CoordY[4][1] = 660;
  CoordX[5][1] = 1245;   //5
  CoordY[5][1] = 655;
  CoordX[6][1] = 1700;   //6
  CoordY[6][1] = 655;
  CoordX[7][1] = 795;   //7
  CoordY[7][1] = 1120;
  CoordX[8][1] = 1235;   //8
  CoordY[8][1] = 1110;
  CoordX[9][1] = 1685;   //9
  CoordY[9][1] = 1110;
  CoordX[10][1] = 800;  //10
  CoordY[10][1] = 1560;
  CoordX[11][1] = 1250;  //11
  CoordY[11][1] = 1560;
  CoordX[12][1] = 1690;  //12
  CoordY[12][1] = 1550;
  CoordX[13][1] = 770;  //13
  CoordY[13][1] = 2010;
  CoordX[14][1] = 1220;  //14
  CoordY[14][1] = 2010;
  CoordX[15][1] = 1680;  //15
  CoordY[15][1] = 2010;

  CoordX[1][2] = 685;   //1
  CoordY[1][2] = 220;
  CoordX[2][2] = 1130;   //2
  CoordY[2][2] = 220;
  CoordX[3][2] = 1575;   //3 
  CoordY[3][2] = 240;
  CoordX[4][2] = 695;   //4
  CoordY[4][2] = 670;
  CoordX[5][2] = 1140;   //5
  CoordY[5][2] = 670;
  CoordX[6][2] = 1595;   //6
  CoordY[6][2] = 670;
  CoordX[7][2] = 695;   //7
  CoordY[7][2] = 1120;
  CoordX[8][2] = 1145;   //8
  CoordY[8][2] = 1120;
  CoordX[9][2] = 1595;   //9
  CoordY[9][2] = 1120;
  CoordX[10][2] = 700;  //10
  CoordY[10][2] = 1570;
  CoordX[11][2] = 1150;  //11
  CoordY[11][2] = 1570;
  CoordX[12][2] = 1600;  //12
  CoordY[12][2] = 1570;
  CoordX[13][2] = 670;  //13
  CoordY[13][2] = 2020;
  CoordX[14][2] = 1120;  //14
  CoordY[14][2] = 2020;
  CoordX[15][2] = 1570;  //15
  CoordY[15][2] = 2020;

  CoordX[1][3] = 580;   //1
  CoordY[1][3] = 215;
  CoordX[2][3] = 1030;   //2
  CoordY[2][3] = 215;
  CoordX[3][3] = 1485;   //3 
  CoordY[3][3] = 220;
  CoordX[4][3] = 585;   //4
  CoordY[4][3] = 670;
  CoordX[5][3] = 1030;   //5
  CoordY[5][3] = 670;
  CoordX[6][3] = 1495;   //6
  CoordY[6][3] = 670;
  CoordX[7][3] = 585;   //7
  CoordY[7][3] = 1120;
  CoordX[8][3] = 1030;   //8
  CoordY[8][3] = 1100;
  CoordX[9][3] = 1480;   //9
  CoordY[9][3] = 1100;
  CoordX[10][3] = 590;  //10
  CoordY[10][3] = 1560;
  CoordX[11][3] = 1045;  //11
  CoordY[11][3] = 1540;
  CoordX[12][3] = 1495;  //12
  CoordY[12][3] = 1540;
  CoordX[13][3] = 560;  //13
  CoordY[13][3] = 2010;
  CoordX[14][3] = 1030;  //14
  CoordY[14][3] = 2010;
  CoordX[15][3] = 1480;  //15
  CoordY[15][3] = 2010;

  CoordX[1][4] = 485;   //1
  CoordY[1][4] = 215;
  CoordX[2][4] = 935;   //2
  CoordY[2][4] = 215;
  CoordX[3][4] = 1390;   //3 
  CoordY[3][4] = 220;
  CoordX[4][4] = 490;   //4
  CoordY[4][4] = 670;
  CoordX[5][4] = 940;   //5
  CoordY[5][4] = 670;
  CoordX[6][4] = 1390;   //6
  CoordY[6][4] = 675;
  CoordX[7][4] = 490;   //7
  CoordY[7][4] = 1115;
  CoordX[8][4] = 940;   //8
  CoordY[8][4] = 1115;
  CoordX[9][4] = 1390;   //9
  CoordY[9][4] = 1115;
  CoordX[10][4] = 515;  //10
  CoordY[10][4] = 1570;
  CoordX[11][4] = 945;  //11
  CoordY[11][4] = 1570;
  CoordX[12][4] = 1395;  //12
  CoordY[12][4] = 1570;
  CoordX[13][4] = 470;  //13
  CoordY[13][4] = 2040;
  CoordX[14][4] = 920;  //14
  CoordY[14][4] = 2040;
  CoordX[15][4] = 1370;  //15
  CoordY[15][4] = 2040;

  CoordX[1][5] = 385;   //1
  CoordY[1][5] = 220;
  CoordX[2][5] = 835;   //2
  CoordY[2][5] = 220;
  CoordX[3][5] = 1295;   //3 
  CoordY[3][5] = 210;
  CoordX[4][5] = 390;   //4
  CoordY[4][5] = 670;
  CoordX[5][5] = 840;   //5
  CoordY[5][5] = 670;
  CoordX[6][5] = 1290;   //6
  CoordY[6][5] = 670;
  CoordX[7][5] = 395;   //7
  CoordY[7][5] = 1130;
  CoordX[8][5] = 845;   //8
  CoordY[8][5] = 1130;
  CoordX[9][5] = 1290;   //9
  CoordY[9][5] = 1120;
  CoordX[10][5] = 395;  //10
  CoordY[10][5] = 1570;
  CoordX[11][5] = 835;  //11
  CoordY[11][5] = 1570;
  CoordX[12][5] = 1295;  //12
  CoordY[12][5] = 1570;
  CoordX[13][5] = 370;  //13
  CoordY[13][5] = 2020;
  CoordX[14][5] = 820;  //14
  CoordY[14][5] = 2020;
  CoordX[15][5] = 1270;  //15
  CoordY[15][5] = 2020;

  CoordX[1][6] = 805;   //1
  CoordY[1][6] = 120;
  CoordX[2][6] = 1265;   //2
  CoordY[2][6] = 120;
  CoordX[3][6] = 1715;   //3 
  CoordY[3][6] = 120;
  CoordX[4][6] = 815;   //4
  CoordY[4][6] = 580;
  CoordX[5][6] = 1255;   //5
  CoordY[5][6] = 570;
  CoordX[6][6] = 1715;   //6
  CoordY[6][6] = 570;
  CoordX[7][6] = 815;   //7
  CoordY[7][6] = 1030;
  CoordX[8][6] = 1265;   //8
  CoordY[8][6] = 1030;
  CoordX[9][6] = 1715;   //9
  CoordY[9][6] = 1030;
  CoordX[10][6] = 815;  //10
  CoordY[10][6] = 1475;
  CoordX[11][6] = 1265;  //11
  CoordY[11][6] = 1475;
  CoordX[12][6] = 1715;  //12
  CoordY[12][6] = 1460;
  CoordX[13][6] = 770;  //13
  CoordY[13][6] = 2040;
  CoordX[14][6] = 1220;  //14
  CoordY[14][6] = 2040;
  CoordX[15][6] = 1680;  //15
  CoordY[15][6] = 2040;

  CoordX[1][7] = 670;   //1
  CoordY[1][7] = 120;
  CoordX[2][7] = 1120;   //2
  CoordY[2][7] = 120;
  CoordX[3][7] = 1570;   //3 
  CoordY[3][7] = 120;
  CoordX[4][7] = 670;   //4
  CoordY[4][7] = 630;
  CoordX[5][7] = 1120;   //5
  CoordY[5][7] = 630;
  CoordX[6][7] = 1570;   //6
  CoordY[6][7] = 630;
  CoordX[7][7] = 670;   //7
  CoordY[7][7] = 1010;
  CoordX[8][7] = 1120;   //8
  CoordY[8][7] = 1010;
  CoordX[9][7] = 1570;   //9
  CoordY[9][7] = 1010;
  CoordX[10][7] = 670;  //10
  CoordY[10][7] = 1460;
  CoordX[11][7] = 1120;  //11
  CoordY[11][7] = 1460;
  CoordX[12][7] = 1570;  //12
  CoordY[12][7] = 1460;
  CoordX[13][7] = 670;  //13
  CoordY[13][7] = 2040;
  CoordX[14][7] = 1120;  //14
  CoordY[14][7] = 2040;
  CoordX[15][7] = 1570;  //15
  CoordY[15][7] = 2040;

  CoordX[1][8] = 580;   //1
  CoordY[1][8] = 120;
  CoordX[2][8] = 1030;   //2
  CoordY[2][8] = 120;
  CoordX[3][8] = 1480;   //3 
  CoordY[3][8] = 120;
  CoordX[4][8] = 580;   //4
  CoordY[4][8] = 630;
  CoordX[5][8] = 1030;   //5
  CoordY[5][8] = 630;
  CoordX[6][8] = 1480;   //6
  CoordY[6][8] = 630;
  CoordX[7][8] = 580;   //7
  CoordY[7][8] = 1010;
  CoordX[8][8] = 1030;   //8
  CoordY[8][8] = 1010;
  CoordX[9][8] = 1480;   //9
  CoordY[9][8] = 1010;
  CoordX[10][8] = 580;  //10
  CoordY[10][8] = 1460;
  CoordX[11][8] = 1030;  //11
  CoordY[11][8] = 1460;
  CoordX[12][8] = 1480;  //12
  CoordY[12][8] = 1460;
  CoordX[13][8] = 580;  //13
  CoordY[13][8] = 2040;
  CoordX[14][8] = 1030;  //14
  CoordY[14][8] = 2040;
  CoordX[15][8] = 1480;  //15
  CoordY[15][8] = 2040;

  CoordX[1][9] = 480;   //1
  CoordY[1][9] = 120;
  CoordX[2][9] = 930;   //2
  CoordY[2][9] = 120;
  CoordX[3][9] = 1380;   //3 
  CoordY[3][9] = 120;
  CoordX[4][9] = 480;   //4
  CoordY[4][9] = 620;
  CoordX[5][9] = 930;   //5
  CoordY[5][9] = 620;
  CoordX[6][9] = 1380;   //6
  CoordY[6][9] = 620;
  CoordX[7][9] = 480;   //7
  CoordY[7][9] = 1010;
  CoordX[8][9] = 930;   //8
  CoordY[8][9] = 1010;
  CoordX[9][9] = 1380;   //9
  CoordY[9][9] = 1010;
  CoordX[10][9] = 480;  //10
  CoordY[10][9] = 1460;
  CoordX[11][9] = 930;  //11
  CoordY[11][9] = 1460;
  CoordX[12][9] = 1380;  //12
  CoordY[12][9] = 1460;
  CoordX[13][9] = 480;  //13
  CoordY[13][9] = 2040;
  CoordX[14][9] = 930;  //14
  CoordY[14][9] = 2040;
  CoordX[15][9] = 1380;  //15
  CoordY[15][9] = 2040;

  CoordX[1][10] = 370;   //1
  CoordY[1][10] = 120;
  CoordX[2][10] = 820;   //2
  CoordY[2][10] = 120;
  CoordX[3][10] = 1270;   //3 
  CoordY[3][10] = 120;
  CoordX[4][10] = 370;   //4
  CoordY[4][10] = 690;
  CoordX[5][10] = 820;   //5
  CoordY[5][10] = 690;
  CoordX[6][10] = 1270;   //6
  CoordY[6][10] = 690;
  CoordX[7][10] = 370;   //7
  CoordY[7][10] = 1010;
  CoordX[8][10] = 820;   //8
  CoordY[8][10] = 1010;
  CoordX[9][10] = 1270;   //9
  CoordY[9][10] = 1010;
  CoordX[10][10] = 370;  //10
  CoordY[10][10] = 1460;
  CoordX[11][10] = 820;  //11
  CoordY[11][10] = 1460;
  CoordX[12][10] = 1270;  //12
  CoordY[12][10] = 1460;
  CoordX[13][10] = 370;  //13
  CoordY[13][10] = 2040;
  CoordX[14][10] = 820;  //14
  CoordY[14][10] = 2040;
  CoordX[15][10] = 1270;  //15
  CoordY[15][10] = 2040;

  CoordX[1][11] = 770;   //1
  CoordY[1][11] = 30;
  CoordX[2][11] = 1230;   //2
  CoordY[2][11] = 30;
  CoordX[3][11] = 1680;   //3 
  CoordY[3][11] = 30;
  CoordX[4][11] = 770;   //4
  CoordY[4][11] = 460;
  CoordX[5][11] = 1230;   //5
  CoordY[5][11] = 460;
  CoordX[6][11] = 1680;   //6
  CoordY[6][11] = 460;
  CoordX[7][11] = 770;   //7
  CoordY[7][11] = 920;
  CoordX[8][11] = 1230;   //8
  CoordY[8][11] = 920;
  CoordX[9][11] = 1680;   //9
  CoordY[9][11] = 920;
  CoordX[10][11] = 770;  //10
  CoordY[10][11] = 1360;
  CoordX[11][11] = 1230;  //11
  CoordY[11][11] = 1360;
  CoordX[12][11] = 1680;  //12
  CoordY[12][11] = 1360;
  CoordX[13][11] = 770;  //13
  CoordY[13][11] = 1810;
  CoordX[14][11] = 1230;  //14
  CoordY[14][11] = 1810;
  CoordX[15][11] = 1680;  //15
  CoordY[15][11] = 1810;

  CoordX[1][12] = 670;   //1
  CoordY[1][12] = 30;
  CoordX[2][12] = 1120;   //2
  CoordY[2][12] = 30;
  CoordX[3][12] = 1360;   //3 
  CoordY[3][12] = 30;
  CoordX[4][12] = 670;   //4
  CoordY[4][12] = 460;
  CoordX[5][12] = 1120;   //5
  CoordY[5][12] = 460;
  CoordX[6][12] = 1360;   //6
  CoordY[6][12] = 460;
  CoordX[7][12] = 670;   //7
  CoordY[7][12] = 920;
  CoordX[8][12] = 1120;   //8
  CoordY[8][12] = 920;
  CoordX[9][12] = 1360;   //9
  CoordY[9][12] = 920;
  CoordX[10][12] = 670;  //10
  CoordY[10][12] = 1360;
  CoordX[11][12] = 1120;  //11
  CoordY[11][12] = 1360;
  CoordX[12][12] = 1360;  //12
  CoordY[12][12] = 1360;
  CoordX[13][12] = 670;  //13
  CoordY[13][12] = 1810;
  CoordX[14][12] = 1120;  //14
  CoordY[14][12] = 1810;
  CoordX[15][12] = 1360;  //15
  CoordY[15][12] = 1810;

  CoordX[1][13] = 580;   //1
  CoordY[1][13] = 30;
  CoordX[2][13] = 1030;   //2
  CoordY[2][13] = 30;
  CoordX[3][13] = 1480;   //3 
  CoordY[3][13] = 30;
  CoordX[4][13] = 580;   //4
  CoordY[4][13] = 460;
  CoordX[5][13] = 1030;   //5
  CoordY[5][13] = 460;
  CoordX[6][13] = 1480;   //6
  CoordY[6][13] = 460;
  CoordX[7][13] = 580;   //7
  CoordY[7][13] = 920;
  CoordX[8][13] = 1030;   //8
  CoordY[8][13] = 920;
  CoordX[9][13] = 1480;   //9
  CoordY[9][13] = 920;
  CoordX[10][13] = 580;  //10
  CoordY[10][13] = 1360;
  CoordX[11][13] = 1030;  //11
  CoordY[11][13] = 1360;
  CoordX[12][13] = 1480;  //12
  CoordY[12][13] = 1360;
  CoordX[13][13] = 580;  //13
  CoordY[13][13] = 1810;
  CoordX[14][13] = 1030;  //14
  CoordY[14][13] = 1810;
  CoordX[15][13] = 1480;  //15
  CoordY[15][13] = 1810;

  CoordX[1][14] = 470;   //1
  CoordY[1][14] = 30;
  CoordX[2][14] = 920;   //2
  CoordY[2][14] = 30;
  CoordX[3][14] = 1370;   //3 
  CoordY[3][14] = 30;
  CoordX[4][14] = 470;   //4
  CoordY[4][14] = 460;
  CoordX[5][14] = 920;   //5
  CoordY[5][14] = 460;
  CoordX[6][14] = 1370;   //6
  CoordY[6][14] = 460;
  CoordX[7][14] = 470;   //7
  CoordY[7][14] = 920;
  CoordX[8][14] = 920;   //8
  CoordY[8][14] = 920;
  CoordX[9][14] = 1370;   //9
  CoordY[9][14] = 920;
  CoordX[10][14] = 470;  //10
  CoordY[10][14] = 1360;
  CoordX[11][14] = 920;  //11
  CoordY[11][14] = 1360;
  CoordX[12][14] = 1370;  //12
  CoordY[12][14] = 1360;
  CoordX[13][14] = 470;  //13
  CoordY[13][14] = 1810;
  CoordX[14][14] = 920;  //14
  CoordY[14][14] = 1810;
  CoordX[15][14] = 1370;  //15
  CoordY[15][14] = 1810;

  CoordX[1][15] = 370;   //1
  CoordY[1][15] = 30;
  CoordX[2][15] = 820;   //2
  CoordY[2][15] = 30;
  CoordX[3][15] = 1270;   //3 
  CoordY[3][15] = 30;
  CoordX[4][15] = 370;   //4
  CoordY[4][15] = 460;
  CoordX[5][15] = 820;   //5
  CoordY[5][15] = 460;
  CoordX[6][15] = 1270;   //6
  CoordY[6][15] = 460;
  CoordX[7][15] = 370;   //7
  CoordY[7][15] = 920;
  CoordX[8][15] = 820;   //8
  CoordY[8][15] = 920;
  CoordX[9][15] = 1270;   //9
  CoordY[9][15] = 920;
  CoordX[10][15] = 370;  //10
  CoordY[10][15] = 1360;
  CoordX[11][15] = 820;  //11
  CoordY[11][15] = 1360;
  CoordX[12][15] = 1270;  //12
  CoordY[12][15] = 1360;
  CoordX[13][15] = 370;  //13
  CoordY[13][15] = 1810;
  CoordX[14][15] = 820;  //14
  CoordY[14][15] = 1810;
  CoordX[15][15] = 1270;  //15
  CoordY[15][15] = 1810;

  pinMode(Xendstop, INPUT);
  pinMode(Yendstop, INPUT);
  //pinMode(Start, INPUT);
 // pinMode(Salida, INPUT); // enable filas bombas

  digitalWrite(Xendstop,HIGH);
  digitalWrite(Yendstop,HIGH);
  //digitalWrite(Start,HIGH);
 // digitalWrite(Salida,HIGH); // enable filas bombas
  digitalWrite(EN, LOW);                                                

  Serial.begin(9600);           //enable serial port.
  Wire.begin();                 //enable I2C port.

  pinMode(MenuPin, INPUT);
  attachInterrupt(digitalPinToInterrupt(MenuPin), ISR_button_pressed, FALLING);
}

void loop() {
 
  if(Menu)
  {
    MainMenu();
    Menu = false;
  }
  
  if(Manual)
  {
    /*GoHome();    // esto era para moverlo un poco por si arreglaba lo de que fallaba
    delay(1000);
    StepperRight(200);
    delay(1000);
    StepperDown(200);
    delay(1000);
    */
    GoHome();
    delay(1000);

    bool Normal_Pumps = true;
    while (Normal_Pumps)
    {
      while(j<=16) // se refiere a bombas
      {
        for(int i=1;i<=15;i++) // se refiere a las posiciones
        {
          if((Param_Position[i][j][1] > 0) & (Param_Position[i][j][2] == 1))
          {
            int X=0;
            int Y=0;

            X=CoordX[i][j] - Position[1];
            Y=-(CoordY[i][j] - Position[2]); // es negativo por como esta conectado (diferente al modulo2)


            if(X>0)
            {StepperRight(X); Position[1] = CoordX[i][j];}
            else if(X<0)
            {StepperLeft(-X); Position[1] = CoordX[i][j];}
            
            if(Y>0)
            {StepperUp(Y); Position[2] = CoordY[i][j];}
            else if(Y<0)
            {StepperDown(-Y); Position[2] = CoordY[i][j];}

            long steps;
            DirStepPin(j);
            //Calibration
            float temp1 = EEPROM.read((j-1)*2);
            float temp2 = EEPROM.read(((j-1)*2)+1);
            float Real_V = ((temp1/100)+(temp2/100000)) * Param_Position[i][j][1];
            steps = (27032*Real_V);
            Pump(dirPin, stepPin, steps);
            Serial.print("Launching :");
            Serial.print(j);
            Serial.print(" at :");
            Serial.println(i);
            Param_Position[i][j][2]--;
            fNext = true;
          
            delay(3000);

            Normal_Pumps = false;
            for(int p=1;p<=15;p++)
            {
              for(int k=1;k<=16;k++) // no he visto el k definido antes, es el orden?
              {
                if(Param_Position[p][k][2]==1)
                {
                  fNext = false;
                }
              }
            }
            
            if(fNext==true)
            {
              for(int p=1;p<=15;p++)
              {
                for(int k=1;k<=16;k++) // no he visto el k definido antes, es el orden?
                {
                  Param_Position[p][k][2]--;
                  if(Param_Position[p][k][2]>0)
                  {
                    Normal_Pumps = true;
                  }
                }
              }
            }
          }
        }

        Normal_Pumps = false;
        for(int k=1;k<=16;k++)
        {
          for(int p=1; p<=15; p++)
          {
            if((Param_Position[p][k][2]>0) & (Param_Position[p][k][2]<50))
            {Normal_Pumps = true;}

            if(Param_Position[p][k][2]==1)
            {
              j=k-1;
              k=16;
              p=15;
            }
          }
        }
        j++;
      }
      if((Position[1]!=0) | (Position[2]!=0))
      {
        GoHome();
      }
    }

  }
  Manual = false;
  Menu = true;
}

void ISR_button_pressed(){
  Menu = true;
}
