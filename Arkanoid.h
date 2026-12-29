byte playerX=12;
const byte playerW PROGMEM=14;
byte ballX=30;
byte ballY=50;
byte ballDirectionX=1;
byte ballDirectionY=1;
byte gameScore=0;
bool controler=0;

byte enX[14] ={4,16,28,40,52,8,20,32,44,16,28,40,20,32};
byte enY[14]={18,18,18,18,18,22,22,22,22,26,26,26,30,30};
 bool enL[14]={1,1,1,1,1,1,1,1,1,1,1,1,1,1};

 void drawGameAR()
  {
    display.clearDisplay();

    display.setCursor(40,0);
    display.print(gameScore);
    display.setCursor(2,0);
    display.print("Score:");
    display.drawLine(0,9,0,127,1);
    display.drawLine(63,9,63,127,1);
    display.drawLine(0,9,63,9,1);
    display.fillRect(playerX,118,playerW,2,1);
    display.fillCircle(ballX,ballY,1,1);

    for(int i=0;i<14;i++)
    if(enL[i]==1)
    display.fillRect(enX[i],enY[i],8,2,1);
    
    display.display();
    
    }

    void checkButtonsGame()
    {

         if(digitalRead(BTN_ENTER)==0){
         if(db3==0){
           db3=1;
           controler=!controler;
           //digitalWrite(3,controler);
         }
         }else db3=0;

        
        if(controler==1)
        {
          playerX=map(analogRead(A0),0,1023,1,63-playerW);
        }
        
        if(controler==0)
        {
        if(digitalRead(BTN_DOWN)==0)
        if(playerX>1)
        playerX--;

        if(digitalRead(BTN_UP)==0)
        if(playerX<62-playerW)
        playerX++;
        }
 
    }

    void GameReset()
    {
      ballX=random(10,50);
      ballY=50;
       ballDirectionX=1;
       ballDirectionY=1;
      gameScore=0;
      for(int i=0;i<14;i++)
      enL[i]=1;
    }

    void gameOverAR()
    {
    display.clearDisplay();
    display.setCursor(6,20);
    display.print(gameScore);
    display.setTextSize(2); 
    display.setCursor(6,40);
    display.print("GAME");
    display.setCursor(6,60);
    display.print("OVER");
    display.setTextSize(0); 
    display.display();
    delay(1500);
    GameReset();
    }

    void checkColision()
    {
     if(ballX<4 || ballX>62)
     ballDirectionX=ballDirectionX*-1;
     if(ballY<10)
     ballDirectionY=ballDirectionY*-1;

     if(ballY>116 && ballX>playerX && ballX<playerX+playerW)
     ballDirectionY=ballDirectionY*-1;

    for(int i=0;i<14;i++)
    if(ballX>enX[i] && ballX<enX[i]+8 && ballY>enY[i] && ballY<enY[i]+2 && enL[i]==1)
      {
       ballDirectionY=ballDirectionY*-1;
       enL[i]=0; gameScore++;
      }
     
     ballX=ballX+ballDirectionX; 
     ballY=ballY+ballDirectionY;

     if(ballY>124)
     gameOverAR();
     
     
     if(gameScore%14==0 && gameScore!=0)
     GameReset();
     
      
    }