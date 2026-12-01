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
  
  }
   while (digitalRead(Xendstop) == HIGH);

//Y axis go home
  do {
  
  digitalWrite(dirPinY1, HIGH);
  digitalWrite(dirPinY2, LOW);

  
  digitalWrite(stepPinY1, HIGH);
  digitalWrite(stepPinY2, HIGH);
  delayMicroseconds(1000);
  digitalWrite(stepPinY1, LOW);
  digitalWrite(stepPinY2, LOW);
  delayMicroseconds(1000);
  
  }while (digitalRead(Yendstop) == HIGH);

  delay(1000);
  Position[1]=0;
  Position[2]=0;
}
