int s_sec=0;
int s_min=0;
float s_milis=0;

long tt=0;
long tt2=0;

String Seconds_string;
String Minutes_string;
int s_fase=0;

 void drawStop()
  {
    display.setFont();
    display.clearDisplay();
    display.setTextColor(1);
    display.setCursor(0,0);
    display.print("STOPWATCH");
    
    

  
    
    display.setCursor(0,20);
    display.setTextSize(2);
    display.print(s_min);
    display.setCursor(24,20);
    display.print(":");
    display.setCursor(34,20);
    display.print(s_sec);
    
    display.setTextSize(4);
    display.setCursor(6,64);
    display.print((int)s_milis);

    
    
    display.display();

    if(s_fase==1){
     s_milis=s_milis+3.5;

       if(s_milis>99)
      {
        s_sec++;
        s_milis=0;
      }

        if(s_sec>59)
      {
        s_min++;
        s_sec=0;
      }
    }
   display.setTextSize(0);   
  }  

  void checkButtonsStop()
  {
      if(digitalRead(BTN_UP)==0){
  if(db3==0){
  db3=1;
  s_fase++;
  if(s_fase==3)
  { s_fase=0; s_milis=0; s_sec=0; s_min=0;}
  }
  }else db3=0;

  
  }
