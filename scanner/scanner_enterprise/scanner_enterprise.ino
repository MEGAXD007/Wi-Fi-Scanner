#include <vector>
#include <WiFi.h>
#include <LiquidCrystal.h>
#include "esp_eap_client.h"
#include "arduino_secrets.h"   // SECRET_SSID, SECRET_USER, SECRET_PASS, SECRET_IP

char ssid[] = SECRET_SSID;
char user[] = SECRET_USER;
char pass[] = SECRET_PASS;
char ip[] = SECRET_IP;

uint16_t port = 7878;
WiFiClient client;
unsigned long lastBeat;
unsigned long messageUntil = 0;
bool showingMessage = false;
const unsigned long MESSAGE_MS = 2000;

LiquidCrystal lcd(32, 33, 25, 26, 27, 13);   // RS, E, D4, D5, D6, D7

std::vector<String> rooms;
int selected = 0;

struct Data {
  String ssid;
  String room;
  bool multifrequency;
  String frequency;
  int rssi;
  int channel;
  int speed;
};

const int button_lower = 16;
const int button_top = 21;
const int button_right = 17;
const int button_left = 19;
const int button_center = 18;

enum Button {NONE, LOWER, TOP, RIGHT, LEFT, CENTER};

Button readButton() {
  if (digitalRead(button_lower) == HIGH) return LOWER;
  if (digitalRead(button_top) == HIGH) return TOP;
  if (digitalRead(button_right) == HIGH) return RIGHT;
  if (digitalRead(button_left) == HIGH) return LEFT;
  if (digitalRead(button_center) == HIGH) return CENTER;
  return NONE;
}

Data measure() {
  Data d;
  d.ssid = WiFi.SSID();
  d.room = rooms[selected];
  d.multifrequency = false;
  d.frequency = "2.4"; //Hardcoded till multifrequency is implemented
  d.rssi = WiFi.RSSI();
  d.channel = WiFi.channel();
  d.speed = 404; //Hardcoded till speedtest is implemented
  return d;
}

String toLine(const Data &d, char sep = ';') {
  String s;
  s += d.ssid;                                  s += sep;
  s += d.room;                                  s += sep;
  s += (d.multifrequency ? "true" : "false");   s += sep;
  s += d.frequency;                             s += sep;
  s += d.rssi;                                  s += sep;
  s += d.channel;                               s += sep;
  s += d.speed;
  return s;
}

std::vector<String> split(String text, char sep) {
  std::vector<String> parts;
  int start = 0;

  while (true) {
    int end = text.indexOf(sep, start);
    if (end == -1) {                       // no separator left: the rest is the last part
      parts.push_back(text.substring(start));
      break;
    }
    parts.push_back(text.substring(start, end));
    start = end + 1;
  }

  return parts;
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  lcd.begin(16, 2);

  pinMode(button_lower, INPUT_PULLDOWN);
  pinMode(button_top, INPUT_PULLDOWN);
  pinMode(button_right, INPUT_PULLDOWN);
  pinMode(button_left, INPUT_PULLDOWN);
  pinMode(button_center, INPUT_PULLDOWN);

  WiFi.mode(WIFI_STA);

  esp_eap_client_set_identity((uint8_t *)user, strlen(user));
  esp_eap_client_set_username((uint8_t *)user, strlen(user));
  esp_eap_client_set_password((uint8_t *)pass, strlen(pass));
  esp_eap_client_set_ttls_phase2_method(ESP_EAP_TTLS_PHASE2_PAP);
  esp_wifi_sta_enterprise_enable();

  Serial.print("Connecting to: ");
  Serial.println(ssid);
  WiFi.begin(ssid);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Connected");
  show("WiFi Connected");
  printWifiData();
}

void loop() {
  if (!client.connected()) {
    Serial.println("Connecting to Server...");
    show("Connecting Server");
    if (!client.connect(ip, port)) {
      Serial.println("Connection failed");
      delay(5000);
      return;
    }
    Serial.println("Connected to Server");
    show("Connected Server");
    rooms = split(client.readStringUntil('\n'), ';');
    selected = 0;
    for (String room : rooms) {
      Serial.println(room);
    }
  }

  while (millis() - lastBeat < 5000) {
    Button pressed = readButton();

    switch(pressed) {
      case CENTER:
        client.println(toLine(measure()));
        lastBeat = millis();
        Serial.println("Send/Center");
        show("Sent Scan");
        showingMessage = true;
        messageUntil = millis() + MESSAGE_MS;
        break;

      case RIGHT:
        selected = (selected + 1) % rooms.size();
        Serial.println("right");
        show(rooms[selected]);
        break;

      case LEFT:
        selected = (selected + rooms.size() - 1) % rooms.size();
        Serial.println("left");
        show(rooms[selected]);
        break;

      case NONE:
        break;
    }

    if (showingMessage && (long)(millis() - messageUntil) >= 0) {
      showingMessage = false;
      show(rooms[selected]);
    }


    if (pressed != NONE) {
      while (readButton() != NONE) delay(10);
    }
  }

  client.println("ping");
  lastBeat = millis();
  Serial.println("Send Ping");
}

void printWifiData() {
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  Serial.print("MAC address: ");
  Serial.println(WiFi.macAddress());

  Serial.print("SSID: ");
  Serial.println(WiFi.SSID());
}

// Fix for the display internally working as a 16x2, while being a 16x1
void show(String text) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(text.substring(0, 8));
  lcd.setCursor(0, 1);
  lcd.print(text.substring(8, 16));
}