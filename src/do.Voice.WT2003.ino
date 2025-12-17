#include <Arduino.h>
#include <LibPrintf.h>

void setup ()
{
    pinMode(LED_BUILTIN, OUTPUT);

    Serial.begin(115200);

    printf("[%08ld] started...(%s / %s)\r\n", millis(), __DATE__, __TIME__);

    initButtons();
    initWT2003();
}

void loop ()
{
    scanButtons();
    procWT2003();
}

/*-------------------------------------------------------------------------
  do.Voice.WT2003 Control Example
  -------------------------------------------------------------------------
  * This example is for do.Voice.WT2003 voice player module.
  * Where to buy: https://smartstore.naver.com/diowiz/products/8017469191
  -------------------------------------------------------------------------*/
#define oWT_NEXT 23
#define iWT_BUSY 25

#define MAX_VOLUME 31

#define WT_STATUS_PLAY 0x01
#define WT_STATUS_STOP 0x02
#define WT_STATUS_PAUSE 0x03

#define WT_START 0x7E
#define WT_END 0xEF

#define WT_PLAY_FILE_ID_SD 0xA2          // Specify TF card root directory index playback                         File index
#define WT_PLAY_FILE_NAME_SD 0xA3        // Specify TF card filename playback                                     Track information
#define WT_PLAY_FOLDER_ID_SD 0xA4        // Specify TF card folder index playback                                 File index
#define WT_PLAY_FOLDER_NAME_SD 0xA5      // Specify TF card folder - filename playback                            Track information
#define WT_PLAY_FILE_ID_USB 0xA6         // Specify U disk root directory index playback                          Track information
#define WT_PLAY_FILE_NAME_USB 0xA7       // Specify U disk filename playback                                      Track information
#define WT_PLAY_FOLDER_ID_USB 0xA8       // Specify U disk folder index playback                                  File index
#define WT_PLAY_FOLDER_NAME_USB 0xA9     // Specify U disk folder - filename playback                             Track information
#define WT_PLAY 0xAA                     // Play pause command                                                    None
#define WT_STOP 0xAB                     // Stop command                                                          None
#define WT_NEXT 0xAC                     // Next track command                                                    None
#define WT_PREV 0xAD                     // Previous track command                                                None
#define WT_VOLUME 0xAE                   // Volume control command                                                Volume levels
#define WT_PLAY_MODE 0xAF                // Specify playback mode                                                 Loop mode
#define WT_PLAY_INSERT 0xB1              // Insert play                                                           Track information
#define WT_SWITCH_AUDIO 0xB6             // Switch audio output                                                   SPK(0x00) or DAC(0x01)
#define WT_QUERY_VERSION 0xC0            // Query current software version                                        C0 XX XX XX XX
#define WT_QUERY_VOLUME 0xC1             // Query current volume setting                                          C1 XX
#define WT_QUERY_STATUS 0xC2             // Read current working status                                           C2 XX
#define WT_QUERY_TOTAL_FILE_SD 0xC5      // Query total number of music files in TF card                          C5 XX XX
#define WT_QUERY_FILE_IN_FOLDER_SD 0xC6  // Query total number of music files in specified folder in TF card      C6 XX XX
#define WT_QUERY_TOTAL_FILE_USB 0xC7     // Query total number of music files in USB                              C7 XX XX
#define WT_QUERY_FILE_IN_FOLDER_USB 0xC8 // Query total number of music files in specified folder in USB          C8 XX XX
#define WT_QUERY_CURRENT_FILE_ADDR 0xC9  // Query current playing file address                                    C9 XX XX
#define WT_QUERY_CONNET_STATUS 0xCA      // Query current external device connection status                       CA XX
#define WT_QUERY_CURRENT_FILE_NAME 0xCB  // Query current playing song name                                       CB XX.. (no more than 8 bytes)
#define WT_SWITCH_BAUDRATE 0xFB          // Baud rate switching command                                           FB XX XX XX

uint8_t volume = MAX_VOLUME / 2; // 0 to 31 (default level is 0x1F, which is the maximum volume. (This command has power-off memory))
uint8_t dacout = 0;              // 0: output to SPK, 1: output to DAC
uint8_t device = 0;              // 0: change to SD, 1: change to USB
bool busy      = false;
uint8_t buffTx[32];
uint8_t buffRx[32];

uint8_t wtStep       = 0;
uint32_t timerStatus = 0;

void initWT2003 ()
{
    digitalWrite(oWT_NEXT, LOW);
    pinMode(oWT_NEXT, INPUT);
    pinMode(iWT_BUSY, INPUT_PULLUP);
    Serial1.begin(9600); // TX1(18), RX1(19)

    wtSetOutput(dacout);
    wtSetVolume(volume);
}

void procWT2003 ()
{
    if (digitalRead(iWT_BUSY) == HIGH)
    {
        if (busy == false)
        {
            busy = true;
            printf("[%08ld] busy = %d\r\n", millis(), busy);

            digitalWrite(LED_BUILTIN, HIGH);
        }
    }
    else
    {
        if (busy == true)
        {
            busy = false;
            printf("[%08ld] busy = %d\r\n", millis(), busy);

            digitalWrite(LED_BUILTIN, LOW);
        }
    }
}

uint8_t wtCheckSum (uint8_t len)
{
    uint8_t sum = 0;

    for (int i = 1; i < len; i++)
    {
        sum += buffTx[i];
    }

    return (sum);
}

void wtNext ()
{
    buffTx[0] = WT_START;
    buffTx[1] = 3;
    buffTx[2] = WT_NEXT;
    buffTx[3] = wtCheckSum(buffTx[1]);
    buffTx[4] = WT_END;
    Serial1.write(buffTx, buffTx[1] + 2);

    printf("[%08ld] %s()\r\n", millis(), __func__);
}

void wtPrev ()
{
    buffTx[0] = WT_START;
    buffTx[1] = 3;
    buffTx[2] = WT_PREV;
    buffTx[3] = wtCheckSum(buffTx[1]);
    buffTx[4] = WT_END;
    Serial1.write(buffTx, buffTx[1] + 2);

    printf("[%08ld] %s()\r\n", millis(), __func__);
}

void wtPlayPause ()
{
    buffTx[0] = WT_START;
    buffTx[1] = 3;
    buffTx[2] = WT_PLAY;
    buffTx[3] = wtCheckSum(buffTx[1]);
    buffTx[4] = WT_END;
    Serial1.write(buffTx, buffTx[1] + 2);

    printf("[%08ld] %s()\r\n", millis(), __func__);
}

void wtStop ()
{
    buffTx[0] = WT_START;
    buffTx[1] = 3;
    buffTx[2] = WT_STOP;
    buffTx[3] = wtCheckSum(buffTx[1]);
    buffTx[4] = WT_END;
    Serial1.write(buffTx, buffTx[1] + 2);

    printf("[%08ld] %s()\r\n", millis(), __func__);
}

void wtSetVolume (uint8_t volume)
{
    buffTx[0] = WT_START;
    buffTx[1] = 4;
    buffTx[2] = WT_VOLUME;
    buffTx[3] = volume;
    buffTx[4] = wtCheckSum(buffTx[1]);
    buffTx[5] = WT_END;
    Serial1.write(buffTx, buffTx[1] + 2);

    printf("[%08ld] %s(%d)\r\n", millis(), __func__, volume);
}

void wtSetOutput (uint8_t type)
{
    buffTx[0] = WT_START;
    buffTx[1] = 4;
    buffTx[2] = WT_SWITCH_AUDIO;
    buffTx[3] = type;
    buffTx[4] = wtCheckSum(buffTx[1]);
    buffTx[5] = WT_END;
    Serial1.write(buffTx, buffTx[1] + 2);

    // printf("[%08ld] %s(%s)\r\n", millis(), __func__, type==0 ? "SPK" : "DAC"); // WT2003 output
    printf("[%08ld] %s(%s)\r\n", millis(), __func__, type == 0 ? "PWM" : "SPK"); // do.Voice.WT2003 module output

    delay(200);
}

void wtChangeToUsbSd (uint8_t type)
{
    buffTx[0] = WT_START;
    buffTx[1] = 5;
    if (type == 0)
        buffTx[2] = WT_PLAY_FILE_ID_SD;
    else
        buffTx[2] = WT_PLAY_FILE_ID_USB;
    buffTx[3] = 0x00;
    buffTx[4] = 0x01;
    buffTx[5] = wtCheckSum(buffTx[1]);
    buffTx[6] = WT_END;
    Serial1.write(buffTx, buffTx[1] + 2);

    printf("[%08ld] %s(%s)\r\n", millis(), __func__, type == 0 ? "SD" : "USB");

    delay(200);
}

void wtGetStatus ()
{
    buffTx[0] = WT_START;
    buffTx[1] = 3;
    buffTx[2] = WT_QUERY_STATUS;
    buffTx[3] = wtCheckSum(buffTx[1]);
    buffTx[4] = WT_END;
    Serial1.write(buffTx, buffTx[1] + 2);

    printf("[%08ld] %s()\r\n", millis(), __func__);
}

void wtGetConnect ()
{
    buffTx[0] = WT_START;
    buffTx[1] = 3;
    buffTx[2] = WT_QUERY_CONNET_STATUS;
    buffTx[3] = wtCheckSum(buffTx[1]);
    buffTx[4] = WT_END;
    Serial1.write(buffTx, buffTx[1] + 2);

    printf("[%08ld] %s()\r\n", millis(), __func__);
}

/*-------------------------------------------------------------------------
  Button Processor
  -------------------------------------------------------------------------*/
#define DEBOUNCE_MS 20
#define LONG_PRESS_MS 1000

#define BUTTON_UP 52
#define BUTTON_DOWN 50
#define BUTTON_LEFT 48
#define BUTTON_RIGHT 46
#define BUTTON_CENTER 44
#define BUTTON_SET 42
#define BUTTON_RESET 40

struct BtnState
{
    uint8_t pin;          // PinNumber
    const char *name;     // PinName
    bool lastStable;      //
    bool lastReading;     //
    uint32_t lastChange;  // millis (ms)
    uint32_t pressedTime; // millis (ms)
    bool longPressed;     // longpress event
};

BtnState buttons[] = {{BUTTON_UP, "BUTTON_UP", HIGH, HIGH, 0, 0, false},         {BUTTON_DOWN, "BUTTON_DOWN", HIGH, HIGH, 0, 0, false},
                      {BUTTON_LEFT, "BUTTON_LEFT", HIGH, HIGH, 0, 0, false},     {BUTTON_RIGHT, "BUTTON_RIGHT", HIGH, HIGH, 0, 0, false},
                      {BUTTON_CENTER, "BUTTON_CENTER", HIGH, HIGH, 0, 0, false}, {BUTTON_SET, "BUTTON_SET", HIGH, HIGH, 0, 0, false},
                      {BUTTON_RESET, "BUTTON_RESET", HIGH, HIGH, 0, 0, false}};

const uint8_t BUTTON_COUNT = sizeof(buttons) / sizeof(buttons[0]);

void initButtons ()
{
    for (uint8_t i = 0; i < BUTTON_COUNT; ++i)
    {
        pinMode(buttons[i].pin, INPUT_PULLUP);
        buttons[i].lastChange = millis();
    }
}
void scanButtons ()
{
    uint32_t now = millis();

    for (uint8_t i = 0; i < BUTTON_COUNT; ++i)
    {
        BtnState &b = buttons[i];

        bool reading = digitalRead(b.pin);

        if (reading != b.lastReading)
        {
            b.lastReading = reading;
            b.lastChange  = now;
        }

        if (((now - b.lastChange) >= DEBOUNCE_MS) && (reading != b.lastStable))
        {
            b.lastStable = reading;
            if (reading == LOW)
            {
                b.pressedTime = now;
                b.longPressed = false;
                onPress(b.pin, b.name);
            }
            else
            {
                onRelease(b.pin, b.name);
            }
        }

        if (b.lastStable == LOW && !b.longPressed)
        {
            if ((now - b.pressedTime) >= LONG_PRESS_MS)
            {
                b.longPressed = true;
                onLongPress(b.pin, b.name);
            }
        }
    }
}

void onPress (uint8_t pin, const char *name)
{
    // printf("Pressed  : [%02u] %s\r\n", pin, name);

    switch (pin)
    {
    case (BUTTON_UP):
        if (volume < MAX_VOLUME)
        {
            wtSetVolume(++volume);
        }
        break;

    case (BUTTON_DOWN):
        if (volume)
        {
            wtSetVolume(--volume);
        }
        break;

    case (BUTTON_LEFT):
        wtPrev();
        break;

    case (BUTTON_RIGHT):
        wtNext();
        break;

    case (BUTTON_CENTER):
        wtPlayPause();
        break;

    case (BUTTON_SET):
        pinMode(oWT_NEXT, OUTPUT);
        delay(50);
        pinMode(oWT_NEXT, INPUT);
        break;

    case (BUTTON_RESET):
        break;
    }
}

void onRelease (uint8_t pin, const char *name)
{
    // printf("Released : [%02u] %s\r\n", pin, name);
}

void onLongPress (uint8_t pin, const char *name)
{
    // printf("LongPres : [%02u] %s\r\n", pin, name);

    switch (pin)
    {
    case (BUTTON_CENTER):
        wtStop();
        break;

    case (BUTTON_SET):
        if (dacout == 0)
        {
            dacout = 1;
        }
        else
        {
            dacout = 0;
        }
        wtSetOutput(dacout);
        wtNext();
        delay(200);
        break;

    case (BUTTON_RESET):
        if (device == 0)
        {
            device = 1;
        }
        else
        {
            device = 0;
        }
        wtChangeToUsbSd(device);
        break;
    }
}