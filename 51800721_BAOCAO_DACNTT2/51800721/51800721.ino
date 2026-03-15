#include <LiquidCrystal.h>
#include <SoftwareSerial.h>
SoftwareSerial SIM(3,4);
#include <Servo.h>      // Thu vien dieu khien servo
Servo mysv;
LiquidCrystal lcd(7, 9, 10, 11, 12,13);      // rs en d4 d5 d6 d7

int   loa  =  5;
int   mb  =  2;
int   lm35=A0;
int   mq2=A1;
int   lua=A2;

int   ld=A3;
int   lv=A4;
int   lx=A5;

int sv = 6; 

int   chay=0;
long  adc,nd,i;

char luu[50];     // truyen gia tri nhiet do do am vao chuoi

int ttg=1;

int   ttmb,tt,chayg,ttlua;
signed long   quet;
String textMessage;

int canh_bao_nhiet_do = 0;
int canh_bao_khi_gas = 0;
int canh_bao_lua = 0;

void setup() 
{
  Serial.begin(9600);
  SIM.begin(9600);
  pinMode(mq2,INPUT);
  pinMode(lua,INPUT);
  pinMode(mb,OUTPUT);
  pinMode(sv,OUTPUT);

  pinMode(ld,OUTPUT);
  pinMode(lv,OUTPUT);
  pinMode(lx,OUTPUT);
  digitalWrite(ld,0);
  digitalWrite(lv,0);
  digitalWrite(lx,0);


  mysv.attach(sv); 
  mysv.write(0);

  pinMode(loa,OUTPUT);
  digitalWrite(loa,LOW);
  pinMode(8,OUTPUT);
  digitalWrite(8,LOW);
  lcd.begin(25,2);
  lcd.setCursor(0, 0);

  lcd.print("KHOI DONG SIM...");
  lcd.setCursor(0, 1);
  lcd.print("VUI LONG CHO....");
  delay(15000);
  SIM.print("AT+CMGF=1\r\n"); 
  delay(100);
  SIM.print("AT+CNMI=2,2,0,0,0\r\n");
  delay(100);
  SIM.println("AT+CMGF=1");
  delay(1000);
  SIM.println("AT+CMGS=\"+84378079870\"\r\n");
  delay(1000);
  SIM.println("KHOI DONG THANH CONG");
  delay(1000);
  SIM.println((char)26);
  delay(1000);
  chay=0;
  chayg=0;
  ttg=1;
  tt=0;
  lcd.setCursor(0,0);
  lcd.print("                ");
  lcd.setCursor(0,1);
  lcd.print("                ");
  lcd.setCursor(0, 1);
  lcd.print("    AN TOAN     ");   
  quet=0;
  ttlua=0;
}

void loop() 
{
  kiem_tra();
  if(ttlua==0)
  {
    if(quet<=180)
    {
      if(digitalRead(lua)==0)
      {
        digitalWrite(mb,1);
        delay(200);
      }
      else
      {
        digitalWrite(mb,0);
        quet++;
      }
    }
    else
    {
      ttlua=1;
      quet=180;
    }
  }
  else if(ttlua==1)
  {
    if(quet>1)
    {
      if(digitalRead(lua)==0)
      {
        digitalWrite(mb,1);
        delay(200);
      }
      else
      {
        digitalWrite(mb,0);
        quet--;
      }
    }
    else
    {
      ttlua=0;
      quet=0;
    }
  }
  mysv.write(quet);
  doc_lm35();
  if((nd>40)||(digitalRead(mq2)==0)||(digitalRead(lua)==0))
  {
    lcd.setCursor(0, 1);
    lcd.print("    CANH BAO    ");
    digitalWrite(loa,1);
    if(ttg==1)      //tt goi
    {
      ttg=0;
      goi();  
      tt=1;
      chay=0;  
    }
	
	if (nd > 40) {
      canh_bao_nhiet_do = 1;
    }
    if (digitalRead(mq2) == 0) {
      canh_bao_khi_gas = 1;
    }
    if (digitalRead(lua) == 0) {
      canh_bao_lua = 1;
    }
  }

  if((digitalRead(lua)==0))
  {
    digitalWrite(ld,1);
    digitalWrite(lv,0);
    digitalWrite(lx,0);
  }
  else if((nd>50)||(digitalRead(mq2)==0))
  {
    digitalWrite(ld,0);
    digitalWrite(lv,1);
    digitalWrite(lx,0);
  }
  else
  {
    digitalWrite(ld,0);
    digitalWrite(lv,0);
    digitalWrite(lx,1);
  }
}

void doc_lm35()
{
  adc=0;
  for(i=0;i<100;i++)
  {
    adc = adc + analogRead(lm35);
    delay(1);
  }
  adc=adc/100;       // chia trung binh
  adc = adc*5000/1023/10;     // Vref+ = 5v = 5000mV, 1023 = 2^10-1   // /10mV do phan giai cua lm35
  nd=adc;
  lcd.setCursor(0, 0);
  lcd.print("NHIET DO:");
  lcd.write(nd/100%10+0x30); 
  lcd.write(nd/10%10+0x30); 
  lcd.write(nd%10+0x30); 
  lcd.write(0xdf); 
  lcd.print("C  ");  
}

void gui()
{
  String noi_dung;
  if (canh_bao_nhiet_do) {
    noi_dung = "CANH BAO VUOT NGUONG NHIET DO CHO PHEP - NHIET DO: " + String(nd);
  } else if (canh_bao_khi_gas) {
    noi_dung = "CANH BAO CO KHI GAS RO RI TRONG KHONG KHI";
  } else if (canh_bao_lua) {
    noi_dung = "CANH BAO CO SU CO CHAY";
  }
  
  SIM.println("AT+CMGF=1");
  delay(1000);
  SIM.println("AT+CMGS=\"+84378079870\"\r\n");  
  delay(1000);
  SIM.println(noi_dung);
  delay(1000);
  SIM.println((char)26);
  delay(1000);
  
  canh_bao_nhiet_do = 0;
  canh_bao_khi_gas = 0;
  canh_bao_lua = 0;
}

void xoa_tin()
{
  SIM.print("AT+CMGF=1\r"); 
  delay(100);
  SIM.print("AT+CNMI=2,2,0,0,0\r");
  delay(100);  
}

void goi()
{
  SIM.println("AT");
  delay(300);
  SIM.print("ATD");
  SIM.print("+84378079870");// thay the sdt chi dinh vao.
  SIM.println(";"); 
}

void ket_thuc()
{
  SIM.println("ATH");   // ket thuc cuoc goi.
  delay(200);   
}

void kiem_tra()
{
  if(tt==1)
  {
    chayg++;    // dem 50 lan
    if(chayg<150) 
    {
      digitalWrite(loa,1); 
    }
    else if(chayg==150)
    {
      ket_thuc();
      delay(1000);
      gui();
    }
    else
    {
      if((nd>50)||(digitalRead(mq2)==0)||(digitalRead(lua)==0))
      {
        
      }
      else
      {
        ttg=1;
        tt=0;
        chayg=0; 
        lcd.setCursor(0, 1);
        lcd.print("    AN TOAN     ");   
      }
    }
  }
  else
  {
    digitalWrite(loa,0); 
    chayg=0; 
  }
}
