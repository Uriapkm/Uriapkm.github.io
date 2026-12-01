void Options() {

  Serial.println("\n");
  Serial.println("|****************************|");
  Serial.println("|**|     Module 2&3       |**|");
  Serial.println("|**|        Menu          |**|");
  Serial.println("|****************************|");                       //Este código es muy sencillo, solo muestra en cada renglón una opción y el número a introducir en la consola del monitor serie
  Serial.println("");
  Serial.println("Select one of the following options:");
  Serial.println("");
  Serial.println("1 FIX Volume of pumps");
  Serial.println("2 SELECT pump order");
  Serial.println("3 LAUNCH all pumps");
  Serial.println("4 CALIBRATION");
  Serial.println("5 STOP all pumps\n\n\n");


}


void MainMenu() {

 Options();
  int i = 0;
  while (i == 0) {
    i = Serial.parseInt();
  }

  switch (i) {                                                  //Dependiendo de i, es decir, de lo que hayamos puesto en el monitor serie, entonces se seleccionará una de las opciones del menú.

    case 1:
      Serial.println("");
      Serial.println("VOLUME FIXING MENU...");                          //Si hemos pulsado la opción 2, se ordena al braccio ir a la posición segura, es decir, la posición 15 con la salida en la garrafa de residuo.
      delay(1000);
      Serial.println("");
      PumpParameters();
      break;
    case 2:
      Serial.println("");
      Serial.print("Please select the pump order : ");
      delay(1000);
      Serial.println("");
      break;
    case 3:
      Serial.println("");
      Serial.println("...Launching all pumps :\n");                          //Si hemos pulsado la opción 2, se ordena al braccio ir a la posición segura, es decir, la posición 15 con la salida en la garrafa de residuo.
      Manual = true;
      delay(1000);
      break;
    case 4:
      Serial.println("");
      Serial.println("CALIBRATION...");                          //Si hemos pulsado la opción 2, se ordena al braccio ir a la posición segura, es decir, la posición 15 con la salida en la garrafa de residuo.
      delay(1000);
      Serial.println("");
      Calibration();
      break;
    case 5:
      Serial.println("");
      Serial.println("STOPPING ALL PUMPS");                          //Si hemos pulsado la opción 2, se ordena al braccio ir a la posición segura, es decir, la posición 15 con la salida en la garrafa de residuo.
      delay(1000);
      Serial.println("");
      break;

  }
  //Options();
}
