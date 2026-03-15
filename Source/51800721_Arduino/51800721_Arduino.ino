#include <LiquidCrystal.h>
#include <SoftwareSerial.h>
SoftwareSerial esp(12,11);
#include <Servo.h>      // Thư viện điều khiển servo
Servo mysv;
LiquidCrystal lcd(5, 7, 8, 9, 10,13);      // rs en d4 d5 d6 d7

int   loa  =  3;
int   mb  =  2;
int   lm35=A1;
int   mq2=A0;
int   lua=A2;

int   ld=A3;
int   lv=A4;
int   lx=A5;

int sv = 4; 

int   chay=0;
long  adc,nd,i,ndt;

char luu[50];     // truyen gia tri nhiet do do am vao chuoi

int ttg=1;
char    data;
int   ttmb,tt,chayg,ttlua,ttloa;
int   ttmbt,ttloat,ttk;
signed long   quet,ttnm,ttnmt;
String textMessage;

void setup() 
{
  Serial.begin(9600);
  esp.begin(9600);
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
  pinMode(6,OUTPUT);
  digitalWrite(6,LOW);
  lcd.begin(16,2);
  lcd.setCursor(0, 0);
  lcd.print("KHOI DONG SIM...");
  lcd.setCursor(0, 1);
  lcd.print("VUI LONG CHO....");
  delay(15000);
  Serial.print("AT+CMGF=1\r\n"); 
  delay(100);
  Serial.print("AT+CNMI=2,2,0,0,0\r\n");
  delay(100);
  Serial.println("AT+CMGF=1");
  delay(1000);
  Serial.println("AT+CMGS=\"+84378079870\"\r\n");
  delay(1000);
  Serial.println("KHOI DONG HOAN TAT");
  delay(1000);
  Serial.println((char)26);
  delay(1000);
  chay=0;
  chayg=0;
  ttg=1;
  tt=0;
  ttmb=0;
  ttk=0;
  lcd.setCursor(0,0);
  lcd.print("                ");
  lcd.setCursor(0,1);
  lcd.print("                ");
  lcd.setCursor(0, 1);
  lcd.print("    AN TOAN     ");   
  quet=0;
  ttlua=0;
  ttnm=0;
}

void loop() 
{
  kiem_tra();
  guiesp();
  nhan_dl();
  if(ttlua==0)
  {
    if(quet<=180)
    {
      if(digitalRead(lua)==0)
      {
        digitalWrite(mb,1);
        ttmb=1;
        ttk=1;
        delay(200);
      }
      else
      {
        if(ttk==1)
        {
          ttk=0;
          ttmb=0;
        }
        if(ttmb==1)     digitalWrite(mb,1);
        else            digitalWrite(mb,0);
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
        ttmb=1;
        ttk=1;
        delay(200);
      }
      else
      {
        if(ttk==1)
        {
          ttk=0;
          ttmb=0;
        }
        if(ttmb==1)     digitalWrite(mb,1);
        else            digitalWrite(mb,0);
        quet--;
      }
    }
    else
    {
      ttlua=0;
      quet=0;
      ttloat=10;
    }
  }
  mysv.write(quet);
  // Đọc các cảm biến
  int mq2Status = digitalRead(mq2);   // Cảm biến khói/gas
  int luaStatus = digitalRead(lua);   // Cảm biến lửa                       
  doc_lm35();	// Đọc nhiệt độ từ LM35
  
  Serial.println(mq2Status);  // In giá trị mq2Status ra Serial monitor
  
  // Kiểm tra sự cố: khói/gas, nhiệt độ > 40°C, hoặc lửa
  if ((mq2Status == 0) || (nd > 40))
  {
    lcd.setCursor(0, 1);
    lcd.print("    CANH BAO    ");  // Hiển thị cảnh báo trên LCD
  }
  else
  {
    lcd.setCursor(0, 1);
    lcd.print("    AN TOAN     ");  // Hiển thị trạng thái an toàn trên LCD
  }
  
  if((nd>50)||(digitalRead(lua)==0))
  {
    lcd.setCursor(0, 1);
    lcd.print("    CANH BAO    ");
    digitalWrite(loa,1);
    ttloa=1;
    if(ttg==1)      //tt goi
    {
      ttg=0;
      goi();  
      tt=1;
      chay=0;  
    }
  }

  if((digitalRead(lua)==0))
  {
    digitalWrite(ld,1);
    digitalWrite(lv,0);
    digitalWrite(lx,0);
    digitalWrite(loa,1);
    ttloa=1;
  }
  else if((nd>40))
  {
    digitalWrite(ld,0);
    digitalWrite(lv,1);
    digitalWrite(lx,0);
    digitalWrite(loa,1);
    ttloa=1;
    ttnm=1;     // n = nd, m = mq2
  }
  else if((digitalRead(mq2)==0))
  {
    digitalWrite(ld,0);
    digitalWrite(lv,1);
    digitalWrite(lx,0);
    digitalWrite(loa,1);
    ttloa=1;
    ttnm=2;
  }
  else
  {
    digitalWrite(ld,0);
    digitalWrite(lv,0);
    digitalWrite(lx,1);
    digitalWrite(loa,0);
    ttloa=0;
    ttnm=0;
  }
}
void nhan_dl()
{
  if(esp.available() > 0)
  {
    data = esp.read(); 
    if(data=='1')
    {
      ttmb=1;
    }
    else if(data=='2')
    {
      ttmb=0;
    }
  }
}

void guiesp()
{
  if((ndt!=nd)||(ttloat!=ttloa)||(ttmbt!=ttmb))
  {
    ndt=nd;
    ttloat=ttloa;
    ttmbt=ttmb;
    esp.write(nd/10%10+0x30);
    esp.write(nd%10%10+0x30);
    if(ttloa==1)     esp.print('1'); 
    else             esp.print('0'); 
    if(ttmb==1)      esp.print('1'); 
    else             esp.print('0'); 
    esp.print('.');
  }

  if(ttnmt!=ttnm)
  {
    ttnmt=ttnm;
    if(ttnm==1)
    {
      gui_nd();
    }
    else if(ttnm==2)
    {
      gui_mq2();
    }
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

void gui_nd()
{
  sprintf(luu, "CANH BAO VUOT NGUONG - NHIET DO: %ld", nd);
  Serial.println("AT+CMGF=1");
  delay(1000);
  Serial.println("AT+CMGS=\"+84378079870\"\r\n");        // sdt can gui toi 
  delay(1000);
  Serial.println(luu);
  delay(1000);
  Serial.println((char)26);
  delay(1000);
}

void gui_mq2()
{
  sprintf(luu, "CANH BAO CO KHI GA");
  Serial.println("AT+CMGF=1");
  delay(1000);
  Serial.println("AT+CMGS=\"+84378079870\"\r\n");        // sdt can gui toi 
  delay(1000);
  Serial.println(luu);
  delay(1000);
  Serial.println((char)26);
  delay(1000);
}

void gui_lua()
{
  sprintf(luu, "CANH BAO CO LUA - NHIET DO: %ld", nd);
  Serial.println("AT+CMGF=1");
  delay(1000);
  Serial.println("AT+CMGS=\"+84378079870\"\r\n");        // sdt can gui toi
  delay(1000);
  Serial.println(luu);
  delay(1000);
  Serial.println((char)26);
  delay(1000);
}

void xoa_tin()
{
  Serial.print("AT+CMGF=1\r"); 
  delay(100);
  Serial.print("AT+CNMI=2,2,0,0,0\r");
  delay(100);  
}

void goi()
{
  Serial.println("AT");
  delay(300);
  Serial.print("ATD");
  Serial.print("+84378079870");// so dien thoai nguoi dung
  Serial.println(";"); 
}

void ket_thuc()
{
  Serial.println("ATH");   // kết thúc cuộc gọi.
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
      ttloa=1;
    }
    else if(chayg==150)
    {
      ket_thuc();
      delay(1000);
      gui_lua();
    }
    else
    {
      if((nd>50)||(digitalRead(lua)==0))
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
    //digitalWrite(loa,0); 
    ttloa=0;
    chayg=0; 
  }
}
