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
