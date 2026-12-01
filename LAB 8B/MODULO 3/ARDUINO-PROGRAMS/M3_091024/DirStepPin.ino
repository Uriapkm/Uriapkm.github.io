void DirStepPin(int npump)
{
  switch(npump)
  {
    case 1 :              //PumpAB1
      dirPin = 41;
      stepPin = 2;
    break;

    case 2 : 
      dirPin = 32;
      stepPin = 4;
    break;

    case 3 : 
      dirPin = 6;
      stepPin = 34;
    break;

    case 4 : 
      dirPin = 43;
      stepPin = 45;
    break;

    case 5 : 
      dirPin = 40;
      stepPin = 12;
    break;

    case 6 : 
      dirPin = 38;
      stepPin = 10;
    break;

    case 7 : 
      dirPin = 36;
      stepPin = 8;
    break;

    case 8 : 
      dirPin = 42;
      stepPin = 44;
    break;

    case 9 : 
      dirPin = 15;
      stepPin = 13;
    break;

    case 10 : 
      dirPin = 50;
      stepPin = 52;
    break;

    case 11 : 
      dirPin = 47;
      stepPin = 46;
    break;

    case 12 : 
      dirPin = 17;
      stepPin = 11;
    break;

    case 13 : 
      dirPin = 27;
      stepPin = 3;
    break;

    case 14 : 
      dirPin = 25;
      stepPin = 5;
    break;

    case 15 : 
      dirPin = 23;
      stepPin = 7;
    break;

    case 16 : 
      dirPin = 19;
      stepPin = 9;
    break;
  }
}
