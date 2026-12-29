#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
constexpr uint8_t CH=1;constexpr int A1=18,A2=19,PA=23,B1=16,B2=17,PB=22,STBY=21;constexpr uint32_t LOST=350;
struct __attribute__((packed)) Cmd{uint16_t magic;uint32_t seq;int16_t l,r;uint8_t enabled;};
portMUX_TYPE mux=portMUX_INITIALIZER_UNLOCKED;volatile int16_t leftV=0,rightV=0;volatile bool en=false;volatile uint32_t lastMs=0;
void rx(const uint8_t*,const uint8_t*d,int n){if(n!=(int)sizeof(Cmd))return;Cmd c;memcpy(&c,d,sizeof(c));if(c.magic!=0xA55A)return;portENTER_CRITICAL(&mux);leftV=constrain(c.l,-255,255);rightV=constrain(c.r,-255,255);en=c.enabled==1;lastMs=millis();portEXIT_CRITICAL(&mux);}
void motor(int a,int b,int ch,int v){v=constrain(v,-255,255);digitalWrite(a,v>0);digitalWrite(b,v<0);ledcWrite(ch,abs(v));}
void setup(){Serial.begin(115200);for(int p:{A1,A2,B1,B2,STBY})pinMode(p,OUTPUT);digitalWrite(STBY,LOW);ledcSetup(0,18000,8);ledcSetup(1,18000,8);ledcAttachPin(PA,0);ledcAttachPin(PB,1);WiFi.mode(WIFI_STA);WiFi.disconnect();esp_wifi_set_channel(CH,WIFI_SECOND_CHAN_NONE);if(esp_now_init()!=ESP_OK)while(true)delay(1000);esp_now_register_recv_cb(rx);}
void loop(){int16_t l,r;bool e;uint32_t t;portENTER_CRITICAL(&mux);l=leftV;r=rightV;e=en;t=lastMs;portEXIT_CRITICAL(&mux);bool ok=e&&(uint32_t)(millis()-t)<LOST;digitalWrite(STBY,ok?HIGH:LOW);motor(A1,A2,0,ok?l:0);motor(B1,B2,1,ok?r:0);delay(5);}
