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
