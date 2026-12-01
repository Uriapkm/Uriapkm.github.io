void PumpParameters(){

  char *token;
  char *token2;
  const char* HMI;
  String Info;
  int j = 0;
  int k = -1;
  int l = 0;
  int Nb_pump = 0;
  int temp = 0;
  String Param[4];


  for(int i=0; i<=15; i++)
  {
    for(int j=0; j<=16; j++)
    {
      Param_Position[i][j][1] = 0;
      Param_Position[i][j][2] = 0;
    }
  }

  for(int i=0; i<=16; i++)
  {
    Pump_array[i]=0;
  }

  Serial.print("Enter : Position/Pump/Volume/Order;Position/Pump/Volume/Order; etc...");

  Info = "0,00";

  while (Info.toInt() == 0) {
    Info = Serial.readString();
  }
  
  HMI = Info.c_str();                 //Convert the string Info into the char HMI

  /* Separate all the ";" in the char HMI  */
  token = strtok(HMI, ";");
  while( token != NULL ) {
    Pump_array[Nb_pump] = token;

    token = strtok(NULL, ";");
    Nb_pump++;
  }
  

  while(j<Nb_pump)
  {
    /* Separate all the "/" in Pump[l]  */
    token2 = strtok(Pump_array[l], "/");
    l++;

    while( token2 != NULL ){
      k++;
      Param[k] = token2;
      token2 = strtok(NULL, "/");
      if(k==3)
      {
        Param_Position[Param[0].toInt()][Param[1].toInt()][1] = Param[2].toFloat();
        Param_Position[Param[0].toInt()][Param[1].toInt()][2] = Param[3].toFloat();
        k=0;

        Serial.print(F(" { Pump :"));
        Serial.print(Param[1]);
        Serial.print(F(" | Volume :"));
        Serial.print(Param[2]);
        Serial.print(F(" | Order :"));
        Serial.print(Param[3]);
        Serial.print(F(" }"));
      }

      if(temp != l)
      {
        Serial.println("");
        Serial.print(F("Position :"));
        Serial.print(Param[0]);
        temp = l;
      }
    }

    k=-1;
    j++;
  }
  delay(1000);

  Menu = true;
}
