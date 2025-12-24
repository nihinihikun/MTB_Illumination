#include <Adafruit_NeoPixel.h>
#include <WiFi.h>
#include <esp_now.h>

// ---------------------------------------------------
// 書き込むデバイスに合わせてどちらか一方のコメントを外す
// #define SLAVE_ONE // 前輪
#define SLAVE_TWO // 後輪
// ---------------------------------------------------

const int DIN1_PIN = D0;
const int DIN2_PIN = D1;
const int DIN3_PIN = D2;
const int DIN4_PIN = D3;
const int LED_COUNT = 11;

Adafruit_NeoPixel pixels1(LED_COUNT, DIN1_PIN, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel pixels2(LED_COUNT, DIN2_PIN, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel pixels3(LED_COUNT, DIN3_PIN, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel pixels4(LED_COUNT, DIN4_PIN, NEO_GRB + NEO_KHZ800);

Adafruit_NeoPixel* strips[] = {&pixels1, &pixels2, &pixels3, &pixels4};
const int NUM_STRIPS = 4;
uint32_t rainbow_colors[7];

// 状態管理
int currentMode = 0; 
uint32_t modeParam = 500; // 時間等のパラメータ
uint8_t manualColors[LED_COUNT * 3]; // RGB配列

unsigned long lastAnimationUpdate = 0;
int rainbowStep = 0; 
const unsigned long RAINBOW_SPEED = 100; 

// 通信データ構造
typedef struct struct_message {
    int mode;           // 0-7
    uint32_t param;     // 速度や時間用
    uint8_t colors[33]; // 11個分LEDのRGBデータ (11 * 3)
} struct_message;

struct_message incomingData;

void defineColor();
void OnDataRecv(const esp_now_recv_info_t * info, const uint8_t *data, int len);
void showRainbow();
void showWhite();
void showRed();
void showBlue();
void showGreen();
void showChristmasOne();
void showChristmasTwo();
void showManual();
void setAllStripsColor(uint32_t color);

void setup() {
    Serial.begin(115200);
    defineColor();
    for (int i = 0; i < NUM_STRIPS; i++) {
        strips[i]->begin();
        strips[i]->setBrightness(50);
        strips[i]->show(); 
    }
    WiFi.mode(WIFI_STA);
    if (esp_now_init() != ESP_OK) return;
    esp_now_register_recv_cb(OnDataRecv);
}

void loop() {
    switch (currentMode) {
        case 0: showRainbow(); break;
        case 1: showWhite();   break;
        case 2: showRed();     break;
        case 3: showBlue();    break;
        case 4: showGreen();   break;
        case 5: showChristmasOne(); break;
        case 6: showChristmasTwo(); break;
        case 7: showManual();       break;
    }
}

/***
 * @brief wifi経由でデータを受信したときのコールバック
 */
void OnDataRecv(const esp_now_recv_info_t * info, const uint8_t *data, int len) {
    memcpy(&incomingData, data, sizeof(incomingData));
    currentMode = incomingData.mode;
    modeParam = incomingData.param;
    if (currentMode == 7) {
        memcpy(manualColors, incomingData.colors, 33);
    }
    Serial.printf("Mode: %d, Param: %d\n", currentMode, modeParam);
}

/***
 * @brief クリスマス発光1
 * @details 連続した2つのLEDが赤，他は緑
 */
void showChristmasOne() {
    for (int s = 0; s < NUM_STRIPS; s++) {
        strips[s]->fill(strips[s]->Color(0, 128, 0)); // 全体緑
        strips[s]->setPixelColor(3, strips[s]->Color(128, 0, 0)); // 0番赤
        strips[s]->setPixelColor(4, strips[s]->Color(128, 0, 0)); // 1番赤
        strips[s]->show();
    }
}

/***
 * @brief クリスマス発光2
 * @details 赤が内側(0)から外側(10)へ移動（modeParam msで一周）
 */
void showChristmasTwo() {
    unsigned long currentTime = millis();
    int pos = (currentTime / modeParam) % LED_COUNT; // 0-10のインデックス

    for (int s = 0; s < NUM_STRIPS; s++) {
        strips[s]->fill(strips[s]->Color(0, 128, 0)); // 全体緑
        strips[s]->setPixelColor(pos, strips[s]->Color(128, 0, 0));
        strips[s]->setPixelColor((pos + 1) % LED_COUNT, strips[s]->Color(128, 0, 0));
        strips[s]->show();
    }
}

/**
 * @brief ユーザー定義の光り方
 */
void showManual() {
    for (int s = 0; s < NUM_STRIPS; s++) {
        for (int i = 0; i < LED_COUNT; i++) {
            strips[s]->setPixelColor(i, strips[s]->Color(manualColors[i*3], manualColors[i*3+1], manualColors[i*3+2]));
        }
        strips[s]->show();
    }
}

/***
 * @brief 虹色の定義
 */
void defineColor(){
    rainbow_colors[0] = pixels1.Color(128, 0, 0);
    rainbow_colors[1] = pixels1.Color(128, 82, 0);
    rainbow_colors[2] = pixels1.Color(128, 128, 0);
    rainbow_colors[3] = pixels1.Color(0, 128, 0);
    rainbow_colors[4] = pixels1.Color(0, 128, 128);
    rainbow_colors[5] = pixels1.Color(0, 0, 128);
    rainbow_colors[6] = pixels1.Color(128, 0, 128);
}

void showRainbow() {
    unsigned long currentTime = millis();
    if (currentTime - lastAnimationUpdate >= RAINBOW_SPEED) {
        rainbowStep++;
        lastAnimationUpdate = currentTime;
        for (int s = 0; s < NUM_STRIPS; s++) {
            for (int i = 0; i < LED_COUNT; i++) {
                int colorIndex = (i + rainbowStep) % 7;
                strips[s]->setPixelColor(i, rainbow_colors[colorIndex]);
            }
            strips[s]->show();
        }
    }
}

void setAllStripsColor(uint32_t color) {
    for (int s = 0; s < NUM_STRIPS; s++) { strips[s]->fill(color); strips[s]->show(); }
}

void showWhite() { setAllStripsColor(pixels1.Color(128, 128, 128)); }
void showRed()   { setAllStripsColor(pixels1.Color(128, 0, 0)); }
void showBlue()  { setAllStripsColor(pixels1.Color(0, 0, 128)); }
void showGreen() { setAllStripsColor(pixels1.Color(0, 128, 0)); }
