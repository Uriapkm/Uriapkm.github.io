//Función para ir hacia abajo en el eje Y
void StepperDown(int distance){

  // The Z axis goes down
  digitalWrite(dirPinY1, LOW);
  digitalWrite(dirPinY2, HIGH);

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
