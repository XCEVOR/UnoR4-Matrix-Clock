#include "WiFiS3.h"
#include "ArduinoGraphics.h"
#include "Arduino_LED_Matrix.h"

// 와이파이 설정 (본인의 환경에 맞게 수정)
char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";
const char* server = "google.com";

WiFiClient client;
ArduinoLEDMatrix matrix;

// 시간 변수
int currentHour = 0, currentMinute = 0, currentSecond = 0;
unsigned long lastSecondTick = 0;
unsigned long lastSyncTime = 0;

void setup() {
  Serial.begin(115200);
  matrix.begin();
  
  while (WiFi.begin(ssid, pass) != WL_CONNECTED) delay(500);
  
  fetchTimeFromGoogle(); // 시작 시 동기화
  lastSecondTick = millis();
  lastSyncTime = millis();
}

void loop() {
  unsigned long now = millis();
  unsigned long loopStart = millis(); // 현재 루프의 시작 시간 기록

  // 1. 내부 시계 갱신
  // 루프 한 번에 2.5초가 걸리므로 if 대신 while을 사용하여 지나간 초만큼 모두 더함.
  while (now - lastSecondTick >= 1000) {
    lastSecondTick += 1000; 
    currentSecond++;
    if (currentSecond >= 60) {
      currentSecond = 0;
      currentMinute++;
      if (currentMinute >= 60) {
        currentMinute = 0;
        currentHour = (currentHour + 1) % 24;
      }
    }
  }

  // 2. 1분(60,000ms)마다 구글 시간 동기화
  if (now - lastSyncTime >= 60000) {
    fetchTimeFromGoogle();
    lastSyncTime = millis();
  }

  // 3. 현재 시간 표기 (HH:MM:SS)
  char timeBuffer[9];
  sprintf(timeBuffer, "%02d:%02d:%02d", currentHour, currentMinute, currentSecond);
  
  // 4. LED 매트릭스에 출력 (약 2.4초 동안 스크롤)
  matrix.beginDraw();
  matrix.stroke(0xFFFFFFFF);
  
  // [스크롤 속도 계산]
  // 약 72픽셀 이동 / 2400ms(2.4초) = 1픽셀당 약 33.3ms
  // 속도를 33으로 설정하면 스크롤에 약 2.37초가 소요되어 2.4초 안에 끝.
  matrix.textScrollSpeed(33); 
  matrix.textFont(Font_5x7);
  matrix.beginText(0, 1, 0xFFFFFF);
  matrix.print(" " + String(timeBuffer) + " ");
  matrix.endText(SCROLL_LEFT); // 스크롤이 끝날 때까지 대기
  matrix.endDraw();

  // 5. 남은 시간 대기 (스크롤 2.4초 + 대기 0.1초 = 총 2.5초)
  // 루프 시작점(loopStart) 기준으로 2500ms(2.5초)가 채워질 때까지 대기.
  while (millis() - loopStart < 2500) {
    // 0.1초가량 빈 루프를 돌며 기다림.
  }
}

// 구글 서버로부터 시간 가져오기 함수
void fetchTimeFromGoogle() {
  if (client.connect(server, 80)) {
    client.println("HEAD / HTTP/1.1");
    client.println("Host: google.com");
    client.println("Connection: close");
    client.println();

    unsigned long timeout = millis();
    while (client.connected() || client.available()) {
      if (client.available()) {
        String line = client.readStringUntil('\n');
        if (line.startsWith("Date: ")) {
          int gmtIndex = line.indexOf(" GMT");
          if (gmtIndex > 8) {
            String timeStr = line.substring(gmtIndex - 8, gmtIndex);
            int gmtHour = timeStr.substring(0, 2).toInt();
            currentMinute = timeStr.substring(3, 5).toInt();
            currentSecond = timeStr.substring(6, 8).toInt();
            currentHour = (gmtHour + 9) % 24; // 한국 시간
            break;
          }
        }
      }
      if (millis() - timeout > 2000) break;
    }
    client.stop();
  }
}