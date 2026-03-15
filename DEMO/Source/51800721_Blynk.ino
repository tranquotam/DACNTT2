#include<SoftwareSerial.h>
SoftwareSerial esp(12,14);

#define BLYNK_PRINT Serial
#define BLYNK_TEMPLATE_ID "TMPL6WO--sjyl"
#define BLYNK_TEMPLATE_NAME "esp"
#define BLYNK_AUTH_TOKEN "SzFWXqo0Qy_XJoC4C4H7bI1sHeT7e8QR"
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>  

char auth[] = "SzFWXqo0Qy_XJoC4C4H7bI1sHeT7e8QR";
char ssid[] = "esp";
char pass[] = "123456789";

char data,chay,l;
char    dl[16]="";
int   nd;
int  ttmb;
int   ttloa;

WidgetLED loa(V0);
BLYNK_CONNECTED() 
{
  Blynk.syncAll();
}

BLYNK_WRITE(V1)
{
  ttmb= param.asInt();
  if(ttmb==1)       esp.print(1);
  else              esp.print(2);
}

void setup()
{
  Serial.begin(9600);
  esp.begin(9600); 
  pinMode(16,OUTPUT);
  
  digitalWrite(16,LOW);        delay(500);
  digitalWrite(16,HIGH);       delay(500);
  digitalWrite(16,LOW);        delay(500);
  digitalWrite(16,HIGH);       delay(500);
  digitalWrite(16,LOW);        delay(500);
  digitalWrite(16,HIGH);       delay(500);
  Blynk.begin(auth, ssid, pass);
  digitalWrite(16,LOW);        delay(500);

  for(l=0;l<16;l++)
  {
    dl[l]=0x20;
  }
  chay=0;
}
void loop()
{
  Blynk.run();   // khoi tao
  nhan_dl();  
}

void nhan_dl()
{
  if(esp.available() > 0)      // co du lieu tu pic gui qua khong
  {
    data = esp.read();
    if(data=='.')
    {
      nd=(dl[0]-0x30)*10+(dl[1]-0x30);  // '3' - 0x30 = 3*10=30
      Blynk.virtualWrite(V2, nd); 
      if(dl[2]=='1')     
      {
        ttloa=1;
        loa.on();
      }
      else if(dl[2]=='0')     
      {
        ttloa=0;
        loa.off();
      }
      if(dl[3]=='1')     
      {
        ttmb=1;
        Blynk.virtualWrite(V1, 1); 
      }
      else if(dl[3]=='0')     
      {
        ttmb=0;
        Blynk.virtualWrite(V1, 0); 
      }
      Serial.print("Nhiet do:");
      Serial.println(nd);
      
      for(l=0;l<16;l++)
      {
        dl[l]=0x20;     // 0x20 la khoang trang
      }
      chay=0;
    }
    else
    {
      dl[chay]=data;
      chay++;
    }
  }    
}