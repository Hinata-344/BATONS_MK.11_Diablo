/*

81DBC936↓   0らいのバイク
81DB0EF1↓　　1シップ
81DBD926↓   2キング

*/
#include <IRremote.h>  // ライブラリのインクルード
#include <Servo.h>
Servo RServo;  //R右
Servo LServo;  //L左

const int receiverPin = 5;     // 赤外線受信モジュール接続ピンをD2に
IRrecv receiver(receiverPin);  // IR受信オブジェクトの生成(使用ピンを指定)
decode_results results;        // 受信情報の格納先(メーカー名/受信したデータ&ビット数など)

int RServoPos;
int LServoPos;
int signal = 0;
long beforeM = 0;
long nowM;
const int MAX_RSERVO = 185;
const int MIN_RSERVO = 5;
const int HOME_RSERVO = 75;
const int MAX_LSERVO = 5;
const int MIN_LSERVO = 175;
const int HOME_LSERVO = 85;
const int WAIT = 500;
bool LightTrigger = true;
bool fusio = false;
bool canBlink = false;

void setup() {

  Serial.begin(115200);
  receiver.enableIRIn();  // 赤外線(IR)受信モジュールを有効に

  RServo.attach(2, 500, 2500);
  LServo.attach(3, 500, 2500);
  pinMode(6, OUTPUT);
  pinMode(7, OUTPUT);
  pinMode(8, OUTPUT);
  pinMode(9, OUTPUT);

  pinMode(4, OUTPUT);
  pinMode(13, OUTPUT);  //led

  delay(500);
  Serial.println("リモコンのキーを押して下さい！");

  RServoPos = HOME_RSERVO;
  LServoPos = HOME_LSERVO;
  RServo.write(RServoPos);
  LServo.write(LServoPos);
}

void (*resetFunc)(void) = 0;  //リセットするメソッド

void loop() {
  if (receiver.decode(&results)) {  // 赤外線受信モジュールからデータを受信したかの確認
    if (results.value == 0x81DBC936) {
      Serial.print("tankSignal");
      signal = 0;
    } else if (results.value == 0x81DB0EF1) {
      Serial.print("BikeSignalThis");
      signal = 1;
    } else if (results.value == 0x81DB0EF1) {
      Serial.print("Lion???");
      signal = 2;
    }

    oneSignal();

    canfusio();

    if (results.value == 0x81DB30CF) {
      Serial.println("reset");  //ONkey
      resetFunc();
    }

    if (results.value == 0x81DB807F) {
      Serial.println("LightUp");
      canBlink = false;
      if (LightTrigger) digitalWrite(4, HIGH);

      else digitalWrite(4, LOW);
      LightTrigger = !LightTrigger;
    }
    if (results.value == 0x81DBC03F) {
      Serial.println("blink");
      canBlink = !canBlink;
      beforeM = millis();
      digitalWrite(4, LOW);
    }

    if (results.value == 0x81DBF00F) {
      Serial.print("Fusio : ");  //合体
      Serial.print(fusio);
      fusio = !fusio;
      if (fusio) {
        canBlink = true;
        beforeM = millis();
        LightTrigger = true;
        RServoPos = MIN_RSERVO;
        LServoPos = MIN_LSERVO;
      } else {
        digitalWrite(4, LOW);
        canBlink = false;
        LightTrigger = false;
        RServoPos = HOME_RSERVO;
        LServoPos = HOME_LSERVO;
      }
    }
    //else Serial.println("未割り当てのキー");   // 未割り当てのキーが押された時
    Serial.print("IRコード: ");
    Serial.print(results.value, HEX);  // 16進数で受信値を出力
    Serial.print(",  ビット: ");
    Serial.println(results.bits);  // ビット数(受信値長)を出力
    Serial.println("");
    receiver.resume();
    digitalWrite(13, HIGH);
    delay(10);
    digitalWrite(13, LOW);
  }
  blink();
  delay(50);
}



void oneSignal() {
  if (!fusio) {
    if (signal == 1) {
      if (results.value == 0x81DB40BF) {
        Serial.print("GO");
        digitalWrite(6, HIGH);
        digitalWrite(7, LOW);
        digitalWrite(8, LOW);
        digitalWrite(9, HIGH);
      } else if (results.value == 0x81DB10EF) {
        Serial.print("BACK");
        digitalWrite(6, LOW);
        digitalWrite(7, HIGH);
        digitalWrite(8, HIGH);
        digitalWrite(9, LOW);
      } else if (results.value == 0x81DB609F) {
        Serial.print("RIGHT");
        digitalWrite(6, LOW);
        digitalWrite(7, HIGH);
        digitalWrite(8, LOW);
        digitalWrite(9, HIGH);
      } else if (results.value == 0x81DB20DF) {
        Serial.print("LEFT");
        digitalWrite(6, HIGH);
        digitalWrite(7, LOW);
        digitalWrite(8, HIGH);
        digitalWrite(9, LOW);
      } else if (results.value == 0x81DBA05F) {
        Serial.print("STOP");
        digitalWrite(6, LOW);
        digitalWrite(7, LOW);
        digitalWrite(8, LOW);
        digitalWrite(9, LOW);
      } else if (results.value == 0x81DB48B7) {
        Serial.print("RightHandUP");
        RServoPos += 10;
        if (RServoPos == MAX_RSERVO + 10) RServoPos = MAX_RSERVO;
      } else if (results.value == 0x81DBC837) {
        Serial.print("RightHandDOWN");
        RServoPos -= 10;
        if (RServoPos == MIN_RSERVO - 10) RServoPos = MIN_RSERVO;
      } else if (results.value == 0x81DB28D7) {
        Serial.print("LeftHandUP");
        LServoPos -= 10;
        if (LServoPos == MAX_LSERVO - 10) LServoPos = MAX_LSERVO;
      } else if (results.value == 0x81DBA857) {
        Serial.print("LeftHandDOWN");
        LServoPos += 10;
        if (LServoPos == MIN_LSERVO + 10) LServoPos = MIN_LSERVO;
      } else if (results.value == 0x81DB8976) {
        Serial.print("servo : home");
        RServoPos = HOME_RSERVO;
        LServoPos = HOME_LSERVO;
      }
      RServo.write(RServoPos);
      LServo.write(LServoPos);
    }
  }
}



void canfusio() {
  if (fusio) {
    if (results.value == 0x81DB48B7) {
      Serial.print("RightHandUP");
      RServoPos += 10;
      if (RServoPos == MAX_RSERVO + 10) RServoPos = MAX_RSERVO;
    } else if (results.value == 0x81DBC837) {
      Serial.print("RightHandDOWN");
      RServoPos -= 10;
      if (RServoPos == MIN_RSERVO - 10) RServoPos = MIN_RSERVO;
    } else if (results.value == 0x81DB28D7) {
      Serial.print("LeftHandUP");
      LServoPos -= 10;
      if (LServoPos == MAX_LSERVO - 10) LServoPos = MAX_LSERVO;
    } else if (results.value == 0x81DBA857) {
      Serial.print("LeftHandDOWN");
      LServoPos += 10;
      if (LServoPos == MIN_LSERVO + 10) LServoPos = MIN_LSERVO;
    } else if (results.value == 0x81DB906F) {
      Serial.print("Right : brandish");
      RServoPos = MIN_RSERVO;
    } else if (results.value == 0x81DBE01F) {
      Serial.print("Left : brandish");
      LServoPos = MIN_LSERVO;
    } else if (results.value == 0x81DB8976) {
      Serial.print("Right : Uping");
      RServoPos = MAX_RSERVO;
    } else if (results.value == 0x81DB4DB2) {
      Serial.print("Right&Left : Uping");
      RServoPos = MAX_RSERVO;
      LServoPos = MAX_LSERVO;
    }
    RServo.write(RServoPos);
    LServo.write(LServoPos);
  }
}
void blink() {
  if (canBlink) {
    if (nowM - beforeM >= WAIT - 100 && nowM - beforeM <= WAIT + 100) {
      digitalWrite(4, HIGH);
      Serial.println("Blink");
    } else if (nowM - beforeM >= WAIT * 2 - 100 && nowM - beforeM <= WAIT * 2 + 100) {
      digitalWrite(4, LOW);
      beforeM = millis();
    }
    nowM = millis();
  }
}
