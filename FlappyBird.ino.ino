#include <TFT_eSPI.h>
#include <SPI.h>
#include <Preferences.h>

TFT_eSPI tft = TFT_eSPI();
Preferences prefs;

#define W 128
#define H 160
#define BTN_JUMP 26
#define BUZZER 25

float birdY=70;
float velocity=0;

float gravity=0.35;
float jumpPower=-5.5;

int wingFrame=0;

int pipeX=150;
int pipeGap=45;
int pipeTop=40;

int score=0;
int highScore=0;

bool gameOver=false;

int cloud1=120;
int cloud2=60;

int mountainX=0;

bool night=false;
int cycleTimer=0;

void drawBird(int x,int y)
{
  uint16_t body=TFT_YELLOW;

  tft.fillCircle(x,y,6,body);

  if(wingFrame==0)
    tft.fillTriangle(x-1,y,x-8,y+2,x-4,y+6,TFT_ORANGE);
  else
    tft.fillTriangle(x-1,y,x-8,y-2,x-4,y-6,TFT_ORANGE);

  tft.fillCircle(x+2,y-2,2,TFT_WHITE);
  tft.fillCircle(x+2,y-2,1,TFT_BLACK);
}

void drawCloud(int x,int y)
{
  tft.fillCircle(x,y,5,TFT_WHITE);
  tft.fillCircle(x+6,y,6,TFT_WHITE);
  tft.fillCircle(x+12,y,5,TFT_WHITE);
}

void drawMountains()
{
  int x=mountainX;

  tft.fillTriangle(x,120,x+20,90,x+40,120,TFT_DARKGREEN);
  tft.fillTriangle(x+40,120,x+65,85,x+90,120,TFT_DARKGREEN);
  tft.fillTriangle(x+90,120,x+110,95,x+130,120,TFT_DARKGREEN);
}

void drawStars()
{
  for(int i=0;i<12;i++)
  {
    int x=random(W);
    int y=random(70);
    tft.drawPixel(x,y,TFT_WHITE);
  }
}

void drawSunMoon()
{
  if(night)
    tft.fillCircle(100,25,8,TFT_WHITE);
  else
    tft.fillCircle(100,25,8,TFT_YELLOW);
}

void drawPipe()
{
  tft.fillRect(pipeX,0,16,pipeTop,TFT_GREEN);
  tft.fillRect(pipeX-2,pipeTop-8,20,8,TFT_GREEN);

  tft.fillRect(pipeX,pipeTop+pipeGap,16,H,TFT_GREEN);
  tft.fillRect(pipeX-2,pipeTop+pipeGap,20,8,TFT_GREEN);
}

void drawBackground()
{
  if(night)
    tft.fillScreen(TFT_BLACK);
  else
    tft.fillScreen(TFT_CYAN);

  drawSunMoon();

  if(night)
    drawStars();

  drawMountains();

  drawCloud(cloud1,30);
  drawCloud(cloud2,45);

  tft.fillRect(0,120,W,40,TFT_GREEN);
}

void jumpSound()
{
  tone(BUZZER,1200,50);
}

void resetGame()
{
  birdY=70;
  velocity=0;

  pipeX=150;
  pipeTop=random(25,80);

  score=0;
  gameOver=false;
}

void updateGame()
{
  if(digitalRead(BTN_JUMP)==LOW)
  {
    velocity=jumpPower;
    jumpSound();
  }

  velocity+=gravity;
  birdY+=velocity;

  pipeX-=2;

  cloud1-=1;
  cloud2-=1;

  if(cloud1<-20) cloud1=W;
  if(cloud2<-20) cloud2=W;

  mountainX-=1;
  if(mountainX<-120) mountainX=0;

  if(pipeX<-20)
  {
    pipeX=W;
    pipeTop=random(25,85);

    score++;

    if(score>highScore)
    {
      highScore=score;
      prefs.putInt("high",highScore);
    }
  }

  if((20>pipeX && 20<pipeX+16))
  {
    if(birdY<pipeTop || birdY>pipeTop+pipeGap)
      gameOver=true;
  }

  if(birdY>120 || birdY<0)
    gameOver=true;

  wingFrame=!wingFrame;

  cycleTimer++;

  if(cycleTimer>900)
  {
    night=!night;
    cycleTimer=0;
  }
}

void drawGame()
{
  drawBackground();
  drawPipe();
  drawBird(20,birdY);

  tft.setTextColor(TFT_WHITE,night?TFT_BLACK:TFT_CYAN);
  tft.drawString("Score:"+String(score),5,5,2);
  tft.drawString("High:"+String(highScore),5,20,2);
}

void setup()
{
  pinMode(BTN_JUMP,INPUT_PULLUP);
  pinMode(BUZZER,OUTPUT);

  tft.init();
  tft.setRotation(1);

  prefs.begin("flappy",false);
  highScore=prefs.getInt("high",0);

  randomSeed(analogRead(0));

  resetGame();
}

void loop()
{
  if(!gameOver)
  {
    updateGame();
    drawGame();
  }
  else
  {
    tft.fillScreen(TFT_RED);

    tft.setTextColor(TFT_WHITE);
    tft.drawString("GAME OVER",25,60,2);
    tft.drawString("Score:"+String(score),30,80,2);
    tft.drawString("High:"+String(highScore),30,95,2);
    tft.drawString("Press Jump",20,115,2);

    if(digitalRead(BTN_JUMP)==LOW)
    {
      delay(500);
      resetGame();
    }
  }

  delay(30);
}
