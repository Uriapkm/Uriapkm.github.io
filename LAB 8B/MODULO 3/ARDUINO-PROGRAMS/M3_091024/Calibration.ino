void Calibration() {

  char *token;
  char *token2;
  const char* HMI;
  int j = 0;
  int k = 0;
  int l = 0;
  String Info;
  int Nb_pump = 0;
  String Cal[3];


  for(int i=0; i<=60; i++)
  {
    Pump_array[i]=0;
  }

  Serial.print("Enter : Pump/Theretical_Volume/Real_Volume;Pump/Theretical_Volume/Real_Volume; etc...");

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
  
  while(l<Nb_pump){
    /* Separate all the "/" in Pump[l]  */
    token2 = strtok(Pump_array[l], "/");
    while( token2 != NULL ){
      Cal[k] = token2;
      if(k == 2)
      {
        float temp = (Cal[1].toFloat()*100)/Cal[2].toFloat();
        float FirstHalf = (int) temp;
        float SecondHalf = (temp - FirstHalf)*1000;
        EEPROM.write((Cal[0].toInt()-1)*2, FirstHalf);
        EEPROM.write(((Cal[0].toInt()-1)*2)+1, SecondHalf);
        Serial.print("\nCalibration Pump ");
        Serial.print(Cal[0]);
        Serial.print(" : ");
        double test = (FirstHalf/100) + (SecondHalf/100000);
        Serial.print(test);
        Serial.println("      ... Done");
        k=-1;
      }
      k++;
      token2 = strtok(NULL, "/");
    }
    l++;
  }
}
