#include <Adafruit_NeoPixel.h>
#include <WiFi.h>
#include <esp_now.h>

// xiao esp32-C3 ピン設定
const int DIN1_PIN = D0;
const int DIN2_PIN = D1;

// masterのLED構成
const int LED_ONE_COUNT = 36;
const int LED_TWO_COUNT = 28;
const int LED_THREE_COUNT = 10;
const int LED_FOUR_COUNT = 19;
const int LED_FIVE_COUNT = 18;

// LEDテープのインスタンス
Adafruit_NeoPixel pixels1((LED_ONE_COUNT + LED_TWO_COUNT), DIN1_PIN, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel pixels2((LED_THREE_COUNT + LED_FOUR_COUNT + LED_FIVE_COUNT), DIN2_PIN, NEO_GRB + NEO_KHZ800);

// スレーブのアドレス設定
uint8_t slaveOneAddress[] = {0x10, 0x91, 0xA8, 0xxx, 0xxx, 0xxx};
uint8_t slaveTwoAddress[] = {0x10, 0x91, 0xA8, 0xxx, 0xxx, 0xxx};

// 通信データ構造
typedef struct struct_message
{
    int mode;
    uint32_t param;
    uint8_t colors[33];
} struct_message;

struct_message myData;
uint32_t rainbow_colors[7];

// Master用
int masterMode = 0;
uint32_t masterParam = 500;

// Slave1用 (初期値はMode 0: Rainbow)
int slave1Mode = 0;
uint32_t slave1Param = 500;

// Slave2用 (初期値はMode 0: Rainbow)
int slave2Mode = 0;
uint32_t slave2Param = 500;

unsigned long lastAnimationUpdate = 0;
unsigned long lastLEDShowTime = 0;
const unsigned long LED_REFRESH_INTERVAL = 33;
const unsigned long RAINBOW_SPEED = 100;
int rainbowStep = 0;

// 自動送信用タイマー変数
unsigned long lastSyncTime = 0;
const unsigned long SYNC_INTERVAL = 10000; // 10秒

// プロトタイプ宣言
void defineColor();
void handleSerialInput();
void sendToSlave(uint8_t *address, int mode, uint32_t param); // 引数を追加
void updateMasterLEDs();
void showRainbowMaster();
void setMasterSolidColor(uint32_t color);

void setup()
{
    Serial.begin(115200);

    defineColor();

    pixels1.begin();
    pixels2.begin();
    pixels1.setBrightness(50);
    pixels2.setBrightness(50);
    pixels1.show();
    pixels2.show();

    WiFi.mode(WIFI_STA);
    if (esp_now_init() != ESP_OK)
        return;

    esp_now_peer_info_t peerInfo;
    memset(&peerInfo, 0, sizeof(peerInfo));
    peerInfo.channel = 0;
    peerInfo.encrypt = false;

    memcpy(peerInfo.peer_addr, slaveOneAddress, 6);
    esp_now_add_peer(&peerInfo);

    memcpy(peerInfo.peer_addr, slaveTwoAddress, 6);
    esp_now_add_peer(&peerInfo);
}

void loop()
{
    handleSerialInput();

    // LED更新処理
    if (millis() - lastLEDShowTime >= LED_REFRESH_INTERVAL)
    {
        updateMasterLEDs();
        lastLEDShowTime = millis();
    }

    // 10秒おきの自動送信処理
    // ここで「それぞれのスレーブ用の状態」を送るように変更
    if (millis() - lastSyncTime >= SYNC_INTERVAL)
    {
        sendToSlave(slaveOneAddress, slave1Mode, slave1Param);
        sendToSlave(slaveTwoAddress, slave2Mode, slave2Param);
        lastSyncTime = millis();
        // Serial.println("Auto-sync: Sent individual modes to slaves.");
    }
}

/***
 * @brief 虹色の定義
 */
void defineColor()
{
    rainbow_colors[0] = pixels1.Color(128, 0, 0);
    rainbow_colors[1] = pixels1.Color(128, 82, 0);
    rainbow_colors[2] = pixels1.Color(128, 128, 0);
    rainbow_colors[3] = pixels1.Color(0, 128, 0);
    rainbow_colors[4] = pixels1.Color(0, 128, 128);
    rainbow_colors[5] = pixels1.Color(0, 0, 128);
    rainbow_colors[6] = pixels1.Color(128, 0, 128);
}

void showRainbowMaster()
{
    unsigned long currentTime = millis();
    if (currentTime - lastAnimationUpdate >= RAINBOW_SPEED)
    {
        rainbowStep++;
        lastAnimationUpdate = currentTime;
        for (int i = 0; i < pixels1.numPixels(); i++)
        {
            int colorIndex = (i + rainbowStep) % 7;
            pixels1.setPixelColor(i, rainbow_colors[colorIndex]);
        }
        for (int i = 0; i < pixels2.numPixels(); i++)
        {
            int colorIndex = (i + rainbowStep) % 7;
            pixels2.setPixelColor(i, rainbow_colors[colorIndex]);
        }
    }
}

/***
 * @brief MasterのLEDの光らせ方のモードを変更する
 */
void updateMasterLEDs()
{
    switch (masterMode)
    {
    case 0:
        showRainbowMaster();
        break;
    case 1:
        setMasterSolidColor(pixels1.Color(128, 128, 128));
        break;
    case 2:
        setMasterSolidColor(pixels1.Color(128, 0, 0));
        break;
    case 3:
        setMasterSolidColor(pixels1.Color(0, 0, 128));
        break;
    case 4:
        setMasterSolidColor(pixels1.Color(0, 128, 0));
        break;
    default:
        break;
    }
    pixels1.show();
    pixels2.show();
}

/***
 * @brief MasterのLEDセット
 */
void setMasterSolidColor(uint32_t color)
{
    pixels1.fill(color);
    pixels2.fill(color);
}

/***
 * @brief USBシリアル入力処理
 */
void handleSerialInput()
{
    if (Serial.available() > 0)
    {
        String input = Serial.readStringUntil(';');
        input.trim();
        if (input.length() == 0)
            return;

        int firstComma = input.indexOf(',');
        if (firstComma == -1)
            return;

        String target = input.substring(0, firstComma);
        String remaining = input.substring(firstComma + 1);
        int secondComma = remaining.indexOf(',');

        int tempMode = 0;
        uint32_t tempParam = 500;

        if (secondComma == -1)
        {
            tempMode = remaining.toInt();
            tempParam = 500;
        }
        else
        {
            tempMode = remaining.substring(0, secondComma).toInt();
            tempParam = remaining.substring(secondComma + 1).toInt();
        }

        if (target == "master")
        {
            masterMode = tempMode;
            masterParam = tempParam;
        }
        else if (target == "slave1")
        {
            // Slave1の状態変数を更新してから送信
            slave1Mode = tempMode;
            slave1Param = tempParam;
            sendToSlave(slaveOneAddress, slave1Mode, slave1Param);
        }
        else if (target == "slave2")
        {
            // Slave2の状態変数を更新してから送信
            slave2Mode = tempMode;
            slave2Param = tempParam;
            sendToSlave(slaveTwoAddress, slave2Mode, slave2Param);
        }
    }
}

/***
 * @brief slaveにデータを送信する
 * @param address スレーブのMacアドレス
 * @param mode 光らせるモード
 * @param param 光らせるのに必要なパラメータ(秒数など)
 */
void sendToSlave(uint8_t *address, int mode, uint32_t param)
{
    myData.mode = mode;
    myData.param = param;

    if (myData.mode == 7)
    {
        for (int i = 0; i < 33; i++)
            myData.colors[i] = random(0, 100);
    }
    esp_now_send(address, (uint8_t *)&myData, sizeof(myData));
}
