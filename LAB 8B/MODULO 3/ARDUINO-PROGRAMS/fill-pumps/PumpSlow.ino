void PumpSlow(int dir, int step_, int steps){
  
         digitalWrite(dir, LOW);
         
         for (long int i = 0; i < steps; i++) {             
            digitalWrite(step_, HIGH);                      
            delayMicroseconds(10000);                         // velocidad de giro de la bomba
            digitalWrite(step_, LOW);                       
            delayMicroseconds(10000);                        
         }                                                   
}
