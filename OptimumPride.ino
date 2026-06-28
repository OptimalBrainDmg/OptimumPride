#include <DFMiniMp3.h>
#include <RTCZero.h>
#include "ArduinoLowPower.h"

#define BUTTON_PIN A1
#define PLAYING_LED A10
#define MODEL_LED A9

class Mp3Notify;
typedef DFMiniMp3<HardwareSerial, Mp3Notify> DfMp3;
DfMp3 dfmp3(Serial1);

RTCZero rtc;

static boolean playing = false;

class Mp3Notify {
public:
  static void PrintlnSourceAction(DfMp3_PlaySources source, const char* action) {
    if (source & DfMp3_PlaySources_Sd) {
      Serial.print("SD Card, ");
    }
    if (source & DfMp3_PlaySources_Usb) {
      Serial.print("USB Disk, ");
    }
    if (source & DfMp3_PlaySources_Flash) {
      Serial.print("Flash, ");
    }
    Serial.println(action);
  }
  static void OnError([[maybe_unused]] DfMp3& mp3, uint16_t errorCode) {
    // see DfMp3_Error for code meaning
    Serial.println();
    Serial.print("Com Error ");
    Serial.println(errorCode);
  }
  static void OnPlayFinished([[maybe_unused]] DfMp3& mp3, [[maybe_unused]] DfMp3_PlaySources source, uint16_t track) {
    playing = false;
    Serial.print("Play finished for #");
    Serial.println(track);
  }
  static void OnPlaySourceOnline([[maybe_unused]] DfMp3& mp3, DfMp3_PlaySources source) {
    PrintlnSourceAction(source, "online");
  }
  static void OnPlaySourceInserted([[maybe_unused]] DfMp3& mp3, DfMp3_PlaySources source) {
    PrintlnSourceAction(source, "inserted");
  }
  static void OnPlaySourceRemoved([[maybe_unused]] DfMp3& mp3, DfMp3_PlaySources source) {
    PrintlnSourceAction(source, "removed");
  }
};

void wakeUp() {
}

void setup() {
  Serial.begin(115200);
  dfmp3.begin();

  delay(1000);

  dfmp3.reset();
  dfmp3.setVolume(25);
  dfmp3.setRepeatPlayCurrentTrack(false);

  delay(3000);

  Serial.println("Feeling sleepy");
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(PLAYING_LED, OUTPUT);
  pinMode(MODEL_LED, OUTPUT);
  digitalWrite(PLAYING_LED, LOW);
  digitalWrite(MODEL_LED, LOW);
  LowPower.attachInterruptWakeup(BUTTON_PIN, wakeUp, FALLING);
}

void loop() {
  sleep();
  USBDevice.attach();

  dfmp3.reset();
  delay(2000);
  dfmp3.setVolume(25);

  playing = true;
  digitalWrite(PLAYING_LED, HIGH);
  digitalWrite(MODEL_LED, HIGH);
  dfmp3.playRandomTrackFromAll();

  while (playing) {
    dfmp3.loop();
    delay(10);
  }
  dfmp3.stop();
  digitalWrite(PLAYING_LED, LOW);
  digitalWrite(MODEL_LED, LOW);
}

void sleep() {
  dfmp3.sleep();
  delay(100);
  USBDevice.detach();
  LowPower.deepSleep();
}
