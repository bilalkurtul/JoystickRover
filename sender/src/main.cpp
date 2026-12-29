#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
constexpr int X=34,Y=35,DEAD=27; constexpr uint8_t CH=1;
struct __attribute__((packed)) Cmd{uint16_t magic;uint32_t seq;int16_t l,r;uint8_t enabled;};
uint8_t bcast[]={255,255,255,255,255,255};uint32_t seq=0;
int axis(int x){int v=map(x,0,4095,-255,255);if(abs(v)<24)v=0;return constrain(v,-255,255);}
void setup(){Serial.begin(115200);pinMode(DEAD,INPUT_PULLUP);WiFi.mode(WIFI_STA);WiFi.disconnect();esp_wifi_set_channel(CH,WIFI_SECOND_CHAN_NONE);if(esp_now_init()!=ESP_OK)while(true)delay(1000);esp_now_peer_info_t p{};memcpy(p.peer_addr,bcast,6);p.channel=CH;p.encrypt=false;if(esp_now_add_peer(&p)!=ESP_OK)while(true)delay(1000);}
void loop(){int f=axis(analogRead(Y)),t=axis(analogRead(X));bool en=digitalRead(DEAD)==LOW;Cmd c{0xA55A,++seq,(int16_t)constrain(f+t,-255,255),(int16_t)constrain(f-t,-255,255),(uint8_t)en};if(!en)c.l=c.r=0;esp_now_send(bcast,(uint8_t*)&c,sizeof(c));delay(40);}
