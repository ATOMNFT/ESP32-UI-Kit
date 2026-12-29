// Flex_ESP32_UI_Kit | Created by ATOMNFT
/* Library example - extracted from tested v1.0.4
 * #005 Real-time scrolling graph | CYD / TTGO T-Display
 * Arduino ESP32 core 2.0.10 tested standalone; 3.x CI target
 * TFT_eSPI 2.5.x; configure User_Setup for your board.
 * CYD: ILI9341 MOSI13 MISO12 SCLK14 CS15 DC2 RST-1 BL21.
 * TTGO original: ST7789 135x240 MOSI19 SCLK18 CS5 DC16 RST23 BL4.
 * This example targets Original TTGO T-Display (240 x 135 landscape). No touch required.
 */
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <math.h>
#include <Flex_ESP32_UI_Kit_TFT.h>
#define USE_TTGO 1
TFT_eSPI tft;

// ---- Reusable library widget ----
ATOMNFT::TFT::ScrollingGraph graph(tft);
uint32_t lastSample=0;
bool graphReady=false;
void setup();
void loop();

// ---- Board setup ----
void setup(){
  Serial.begin(115200);tft.init();tft.setRotation(1);
  const int bl=USE_TTGO?4:21;pinMode(bl,OUTPUT);digitalWrite(bl,HIGH);
  tft.fillScreen(TFT_BLACK);tft.setTextColor(TFT_WHITE,TFT_BLACK);tft.drawString("#005 Scrolling Graph",4,3,2);
  graphReady=graph.begin(4,24,tft.width()-8,tft.height()-28);
  if(!graphReady){Serial.println("Graph allocation/geometry failed");tft.drawString("Graph init failed",4,30,2);}
}

// ---- Nonblocking synthetic telemetry demo ----
void loop(){
  uint32_t now=millis();
  if(graphReady){uint32_t interval=graph.style.sampleMs?graph.style.sampleMs:1;
    if(uint32_t(now-lastSample)>=interval){lastSample=now;float v=50+25*sinf(float(now%20000)*0.0006283185f)+float(random(-5,6));graph.push(v);}
    graph.update(millis());
  }
  delay(1); // yield to ESP32 scheduler
}
