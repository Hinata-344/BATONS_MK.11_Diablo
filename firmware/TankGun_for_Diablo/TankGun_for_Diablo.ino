/*

81DBC936↓   0らいのバイク
81DB0EF1↓　　1シップ
81DBD926↓   2キング

*/
#include <IRremote.h>  // ライブラリのインクルード
#include <Servo.h>
Servo RServo;  //R右  180のばす 90 初期
Servo LServo;  //L左

const int receiverPin = 9;     // 赤外線受信モジュール接続ピンをD2に
IRrecv receiver(receiverPin);  // IR受信オブジェクトの生成(使用ピンを指定)
decode_results results;        // 受信情報の格納先(メーカー名/受信したデータ&ビット数など)

int signal = 0;
bool fusio = false;
const int IN1 = 2;
const int IN2 = 3;
const int IN3 = 4;
const int IN4 = 5;
const int homePosR = 167;
const int homePosL = 13;
void setup() {

  Serial.begin(115200);
  receiver.enableIRIn();  // 赤外線(IR)受信モジュールを有効に

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  RServo.attach(7, 500, 2500);
  LServo.attach(6, 500, 2500);

  pinMode(13, OUTPUT);

  delay(500);
  Serial.println("リモコンのキーを押して下さい！");

  RServo.write(homePosR);
  LServo.write(homePosL);
}

void (*resetFunc)(void) = 0;  //リセットするメソッド

void loop() {
  if (receiver.decode(&results)) {  // 赤外線受信モジュールからデータを受信したかの確認
    if (results.value == 0x81DBC936) {
      Serial.print("tankSignalThis");
      signal = 0;
    } else if (results.value == 0x81DB0EF1) {
      Serial.print("BikeSignal");
      signal = 1;
    } else if (results.value == 0x81DB0EF1) {
      Serial.print("signal???");
      signal = 2;
    }

    zeroSignal();

    canfusio();
    if (results.value == 0x81DB30CF) {
      Serial.println("reset");  //ONkey
      resetFunc();
    }

    if (results.value == 0x81DBF00F) {
      Serial.print("Fusio : ");  //合体
      Serial.print(fusio);
      fusio = !fusio;
    }
    //else Serial.println("未割り当てのキー");   // 未割り当てのキーが押された時
    Serial.print("IRコード: ");
    Serial.print(results.value, HEX);  // 16進数で受信値を出力
    Serial.print(",  ビット: ");
    Serial.println(results.bits);  // ビット数(受信値長)を出力
    Serial.println("");
    receiver.resume();
    digitalWrite(13, HIGH);
    delay(50);
    digitalWrite(13, LOW);
  }

  delay(50);
}



void zeroSignal() {
  if (!fusio) {
    if (signal == 0) {
      if (results.value == 0x81DB40BF) {
        Serial.print("GO");
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, HIGH);
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, HIGH);
      } else if (results.value == 0x81DB10EF) {
        Serial.print("BACK");
        digitalWrite(IN1, HIGH);
        digitalWrite(IN2, LOW);
        digitalWrite(IN3, HIGH);
        digitalWrite(IN4, LOW);
      } else if (results.value == 0x81DB609F) {
        Serial.print("RIGHT");
        digitalWrite(IN1, HIGH);
        digitalWrite(IN2, LOW);
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, HIGH);
      } else if (results.value == 0x81DB20DF) {
        Serial.print("LEFT");
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, HIGH);
        digitalWrite(IN3, HIGH);
        digitalWrite(IN4, LOW);
      } else if (results.value == 0x81DBA05F) {
        Serial.print("STOP");
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, LOW);
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, LOW);
      } else if (results.value == 0x81DB6996) {
        Serial.print("RServo");  //12
        RServo.write(homePosR);  //溜めて溜めて
        delay(1000);
        RServo.write(45);  //開放
      } else if (results.value == 0x81DB31CE) {
        Serial.print("LServo");  //10
        LServo.write(homePosL);  //溜めて溜めて
        //elay(1000);
        LServo.write(135);  //開放
      } else if (results.value == 0x81DBCE31) {
        Serial.print("homeServo");  //11
        RServo.write(homePosR);
        LServo.write(homePosL);
      }
    }
  }
}



void canfusio() {
  if (fusio) {
    if (results.value == 0x81DB40BF) {
      Serial.print("GO");
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, HIGH);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, HIGH);
    } else if (results.value == 0x81DB10EF) {
      Serial.print("BACK");
      digitalWrite(IN1, HIGH);
      digitalWrite(IN2, LOW);
      digitalWrite(IN3, HIGH);
      digitalWrite(IN4, LOW);
    } else if (results.value == 0x81DB609F) {
      Serial.print("RIGHT");
      digitalWrite(IN1, HIGH);
      digitalWrite(IN2, LOW);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, HIGH);
    } else if (results.value == 0x81DB20DF) {
      Serial.print("LEFT");
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, HIGH);
      digitalWrite(IN3, HIGH);
      digitalWrite(IN4, LOW);
    } else if (results.value == 0x81DBA05F) {
      Serial.print("STOP");
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, LOW);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, LOW);
    } else if (results.value == 0x81DB6996) {
      Serial.print("RServo");  //12
      RServo.write(homePosR);  //溜めて溜めて
      delay(1000);
      RServo.write(45);  //開放
    } else if (results.value == 0x81DB31CE) {
      Serial.print("LServo");  //10
      LServo.write(homePosL);  //溜めて溜めて
      //elay(1000);
      LServo.write(135);  //開放
    } else if (results.value == 0x81DBCE31) {
      Serial.print("homeServo");  //11
      RServo.write(homePosR);
      LServo.write(homePosL);
    }
  }
}
