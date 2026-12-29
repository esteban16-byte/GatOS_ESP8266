//byte  dayS[12] ={31,28,31,30,31,30,31,31,30,31,30,31};
//byte startDay[12] ={6,2,2,5,7,3,5,1,4,6,2,4};
byte dayS[12] = {
  31,28,31,30,31,30,
  31,31,30,31,30,31
};

byte startDay[12] = {
  4,7,7,3,5,1,
  3,6,2,4,7,2
};
byte chosenMonth=0;

    void calendarDraw()
    {
      display.setRotation(0);
      display.clearDisplay();
      display.setCursor(0,0);
      display.print("Mo Tu We Th Fr Sa Su");
      int d=1;
      int dd=1;
      for(int i=0;i<6;i++)
      for(int j=0;j<7;j++)
      {
        if(dd<=dayS[chosenMonth] && d>=startDay[chosenMonth]){
        display.setCursor(j*18,(i+1)*9);
        display.print(dd);
        dd++;  
        }
        d++;
        
      }
      display.setCursor(70,55);
      display.print(chosenMonth+1);
      display.print("/2026"); //2022
      
      display.display(); 
      //delay(500);
       //Serial.println("calectf");
      }

      void checkButtonsCalendar()
      {
  if(digitalRead(BTN_UP)==0){
  if(db1==0){
  db1=1;
  if(chosenMonth>0)
  chosenMonth--;}
  }else db1=0;

  if(digitalRead(BTN_DOWN)==0){
  if(db2==0){
  db2=1;
   if(chosenMonth<11)
  chosenMonth++;}
  }else db2=0; 
        
      }