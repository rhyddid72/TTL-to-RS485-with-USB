#include <SoftwareSerial.h>

// RS485: RO->D8 (RX), DI->D9 (TX)
SoftwareSerial RS(8, 9);

const int RE_DE = 4;  // nối chung DE và /RE

void setup() {
  pinMode(RE_DE, OUTPUT);
  digitalWrite(RE_DE, LOW);   // mặc định ở chế độ NHẬN

  RS.begin(9600);             // tốc độ RS485
  Serial.begin(9600);         // Monitor qua USB
  Serial.println("RS485 test ready. Type on Hercules to send to Arduino.");
}

void rs485Send(const String& s) {
  digitalWrite(RE_DE, HIGH);  // bật phát
  delayMicroseconds(50);      // thời gian chuyển mạch
  RS.print(s);
  RS.flush();                 // đợi gửi xong
  delayMicroseconds(50);
  digitalWrite(RE_DE, LOW);   // về nhận
}

void loop() {
  // 1) Gửi định kỳ từ Arduino -> PC (Hercules)
  static unsigned long t0 = 0;
  if (millis() - t0 > 1000) {
    t0 = millis();
    rs485Send("Hello RS485\r\n");
    Serial.println("Arduino -> PC: Hello RS485");
  }

  // 2) Nhận từ PC (Hercules) -> Arduino rồi echo in HOA ngược lại
  if (RS.available()) {
    char c = RS.read();
    Serial.print("PC -> Arduino: ");
    Serial.println(c);

    // Echo lại (uppercase) để xác nhận chiều ngược
    if (c >= 'a' && c <= 'z') c = c - 'a' + 'A';
    rs485Send(String(c));
  }
}
