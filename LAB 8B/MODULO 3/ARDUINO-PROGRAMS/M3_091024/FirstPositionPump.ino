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
    digitalWrite(dirPinY2, HIGH);
    digitalWrite(dirPinY1, LOW);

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
