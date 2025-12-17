# do.Voice.WT2003
<strong>⚠️ 주의 : 모듈에 전원을 인가한 상태로 PC(USB) 에 연결하지 마세요! ⚠️</strong>

<strong>⚠️ 주의 : 본 제품의 UART 및 GPIO 핀은 3.3V 로직 레벨을 사용합니다. 5V 로직 신호가 직접 입력될 경우 회로 손상 가능성이 있습니다. 타 시스템과 통신 시 로직 레벨이 다를 경우 적절한 level shifter 회로를 반드시 고려해야 합니다. ⚠️</strong>

## 'WT2003H4-16S (A02)' Module
* 특징
> * MP3/WAV 파일 재생
> * Voice IC 대비 고음질 & 고용량
> * 내장 128MB (1Gbit) Flash
> * 외장 32GB USB 메모리 지원
> * UART 로 간단히 제어 (default baud rate : 9600bps, Configurable by Uart command)
> * 하나의 signal line (NEXT Pin) 으로 음원 재생 가능
> * BUSY Pin 으로 재생 상태 알림 (High : Play 상태, Low : Pause or Stop 상태)
> * index playback, interstitial play, single track loop, all tracks loop, random play 지원
> * USB 를 통해 PC 에서 음원을 다운로드 또는 삭제
> * 파일 시스템 : FAT16, FAT32
> * 파일 포맷 : MP3 & WAV / 8K ~320Kbps (Mono), 8K ~128Kbps (stereo) / 8K ~ 44.1K sampling rates
> * 사운드 출력 : PWM AMP (PAM8304) / PWM OUT (0.5W) / D/A OUT
> * 볼륨 : 32 Levels (0 ~ 31)
> * Through Hole Type 과 Half Hole Type 을 모두 지원하여 브레드보드 장착 및 SMT 가능
> * 보드 크기 : 27 x 29 x 5.0mm

* 용도
> * 아두이노 MP3 플레이어
> * 고음질 Voice / 음원 재생
> * 다양한 전자기기의 안내 멘트 및 효과음 재생

* 전기적 사양
> * 동작전압 : 2.4V ~ 5.2V
> * 동작전류 : 33mA (100mA MAX)
> * PWM OUT : 0.5W (Built-in 0.5W Class D amplifier)
> * AMP OUT : 1W (PAM8304 External 3W MONO Class D amplifier)
> * GPIO (Busy/Next/RxD/TxD) Logic Level : -0.3V  ~ 3.6V

## Module Images
|Photo|Top|Bottom|Size|
|:--:|:--:|:--:|:--:|
|!["'do.Voice.WT2003' Photo"](./docs/images/pcb_photo_t.png)|!["'do.Voice.WT2003' Module Top View"](./docs/images/pcb_top.png)|!["'do.Voice.WT2003' Module Bottom View"](./docs/images/pcb_bottom.png)|!["'do.Voice.T2003' Module Size"](./docs/images/pcb_size.png)|

## Arduino Sketch
![ x "'do.Voice.WT2003' Arduino Sketch"](./docs/images/arduinoSketch.png )

## Arduino Test Function
|Pin No|Button|Short Key Action|Long Key Action|
|:--:|:--:|:--:|:--:|
|52|BUTTON_UP|Volume Up|-|
|50|BUTTON_DOWN|Volume Donw|-|
|48|BUTTON_LEFT|Previous Song|-|
|46|BUTTON_RIGHT|Next Song|-|
|44|BUTTON_CENTER|Play/Pause|Stop|
|42|BUTTON_SET|Trigger NEXT|Toggle PWM/SPK output|
|40|BUTTON_RESET|-|Toggle Internal Flash/USB|

## UART Protocol
* Packet Structure
  
|StartCode|Length|Command|Parameters|Checksum|EndCode|
|:--:|:--:|:--:|:--:|:--:|:--:|
|0x7E|Command~End|Look below|Look below|Length+Command+Para1+Para2+~|0xEF|

* Command Command List

|Command|Function|Paramter|
|:--:|:--:|:--:|
|0xA2|Specify TF card root directory index playback|File index|
|0xA3|Specify TF card filename playback|Track information|
|0xA4|Specify TF card folder index playback|File index|
|0xA5|Specify TF card folder - filename playback|Track information|
|0xA6|Specify U disk root directory index playback|File index|
|0xA7|Specify U disk filename playback|Track information|
|0xA8|Specify U disk root directory index playback|File index|
|0xA9|Specify U disk folder - filename playback|Track information|
|0xAA|Play pause command|none|
|0xAB|Stop command|none|
|0xAC|Next track command|none|
|0xAD|Previous track command|none|
|0xAE|Volume control command|Volume levels(0~31)|
|0xAF|Specify playback mode|Loop mode|
|0xB1|Insert play|Track information|
|0xB6|Switch audio output|0x00 (SPK)|
|0xB6|Switch audio output|0x01 (DAC)|

* Query Command List

|Command|Function|Paramter|
|:--:|:--:|:--:|
|0xC0|Query current software version|C0 XX XX XX XX|
|0xC1|Query current volume setting|C1 XX|
|0xC2|Read current working status|C2 XX|
|0xC5|Query total number of music files in TF card|C5 XX XX|
|0xC6|Query total number of music files in specified folder in TF card|C6 XX XX|
|0xC7|Query total number of music files in U disk|C7 XX XX|
|0xC8|Query total number of music files in specified folder in U disk|C8 XX XX|
|0xC9|Query current playing file address|C9 XX XX|
|0xCA|Query current external device connection status|CA XX|
|0xCB|Query current playing song name|CB XX.. (no more than 8 bytes)|
|0xFB|Baud rate switching command|FB XX XX XX|

## Version History
* V.01.00.01 : first released

## Related Links
||[SmartStore](https://smartstore.naver.com/diowiz/products/12838774787)|[github](https://github.com/diowiz/do.Voice.WT2003)|
|:--:|:--:|:--:|
|QR|!["'do.Voice.WT2003' smart store"](./docs/images/1MowQdiowiz.png)|!["'do.Voice.WT2003' github"](./docs/images/1Mop6git.png)|
