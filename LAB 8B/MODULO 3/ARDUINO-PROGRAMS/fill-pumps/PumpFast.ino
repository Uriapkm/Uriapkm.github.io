void PumpFast(int dir, int step_, long steps){
  
         digitalWrite(dir, LOW);
         
         for (long int i = 0; i < steps; i++) {             
            digitalWrite(step_, HIGH);                      
            delayMicroseconds(100);                         // 5910 are 7.55ml - 7550ul -- PUMP 1 
            digitalWrite(step_, LOW);                       // 391 are 0.5ml - 500ul  -- PUMP 2 
            delayMicroseconds(100);                         // 3914 are 5ml - 5000ul -- PUMP 3 
         }                                                   

}
