[English](/README.md) | [ 简体中文](/README_zh-Hans.md) | [繁體中文](/README_zh-Hant.md) | [日本語](/README_ja.md) | [Deutsch](/README_de.md) | [한국어](/README_ko.md)

<div align=center>
<img src="/doc/image/logo.svg" width="400" height="150"/>
</div>

## LibDriver HDC302X

[![MISRA](https://img.shields.io/badge/misra-compliant-brightgreen.svg)](/misra/README.md) [![API](https://img.shields.io/badge/api-reference-blue.svg)](https://www.libdriver.com/docs/hdc302x/index.html) [![License](https://img.shields.io/badge/license-MIT-brightgreen.svg)](/LICENSE)

HDC302x是一款基於集成式電容的相對濕度（RH）和溫度感測器。 它能够在寬電源電壓範圍（1.62V至5.5V）內提供高測量精度，並能以2.5mm×2.5mm的小巧封裝尺寸實現超低功耗。 溫度感測器和濕度感測器在量產階段均經過100%測試和修正，可通過NIST進行追溯，且使用經ISO/IEC 17025標準校準的設備進行了驗證。 偏移誤差校正功能可减少RH感測器因老化、暴露於極端工作條件和污染物環境所產生的偏移，使器件恢復到精度規格內。 在電池供電的物聯網應用中，自動量測模式和警報功能可通過更大程度减少MCU睡眠時間來降低系統功耗。 有四種不同I 2C地址支持高達1MHz的速度。 加熱元件用於消散冷凝和濕氣。 HDC3020採用不帶保護套的空腔封裝。 以下兩個器件型號提供保護套選項，以保護空腔RH感測器：HDC3021和HDC3022。 HDC3021具有可拆卸保護膠帶，可用於保形塗層和PCB清洗。 HDC3022配有可靠的IP67濾膜，可防塵防水並免於PCB清洗。

LibDriver HDC302X是LibDriver推出的HDC302X全功能驅動，該驅動提供溫度、相對濕度讀取和中斷等功能並且它符合MISRA標準。

### 目錄

  - [說明](#說明)
  - [安裝](#安裝)
  - [使用](#使用)
    - [example basic](#example-basic)
    - [example shot](#example-shot)
    - [example interrupt](#example-interrupt)
  - [文檔](#文檔)
  - [貢獻](#貢獻)
  - [版權](#版權)
  - [聯繫我們](#聯繫我們)

### 說明

/src目錄包含了LibDriver HDC302X的源文件。

/interface目錄包含了LibDriver HDC302X與平台無關的IIC總線模板。

/test目錄包含了LibDriver HDC302X驅動測試程序，該程序可以簡單的測試芯片必要功能。

/example目錄包含了LibDriver HDC302X編程範例。

/doc目錄包含了LibDriver HDC302X離線文檔。

/datasheet目錄包含了HDC302X數據手冊。

/project目錄包含了常用Linux與單片機開發板的工程樣例。所有工程均採用shell腳本作為調試方法，詳細內容可參考每個工程裡面的README.md。

/misra目錄包含了LibDriver MISRA程式碼掃描結果。

### 安裝

參考/interface目錄下與平台無關的IIC總線模板，完成指定平台的IIC總線驅動。

將/src目錄，您使用平臺的介面驅動和您開發的驅動加入工程，如果您想要使用默認的範例驅動，可以將/example目錄加入您的工程。

### 使用

您可以參考/example目錄下的程式設計範例完成適合您的驅動，如果您想要使用默認的程式設計範例，以下是它們的使用方法。

#### example basic

```C
#include "driver_hdc302x_basic.h"

uint8_t res;
uint8_t id[6];
uint32_t i;
float temperature;
float humidity;

/* basic init */
res = hdc302x_basic_init(HDC302X_ADDRESS_00);
if (res != 0)
{
    return 1;
}

...
    
/* get nist id */
res = hdc302x_basic_get_nist_id(id);
if (res != 0)
{
    (void)hdc302x_basic_deinit();

    return 1;
}

/* output */
hdc302x_interface_debug_print("hdc302x: nist id is 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X.\n",
                              id[0], id[1], id[2], id[3], id[4], id[5]);

...
    
/* loop */
for (i = 0; i < 3; i++)
{
    /* delay 1000ms */
    hdc302x_interface_delay_ms(1000);

    /* read data */
    res = hdc302x_basic_read((float *)&temperature, (float *)&humidity);
    if (res != 0)
    {
        (void)hdc302x_basic_deinit();

        return 1;
    }

    /* output */
    hdc302x_interface_debug_print("hdc302x: %d/%d.\n", (uint32_t)(i + 1), (uint32_t)3);
    hdc302x_interface_debug_print("hdc302x: temperature is %0.2fC.\n", temperature);
    hdc302x_interface_debug_print("hdc302x: humidity is %0.2f%%.\n", humidity);

    /* read humidity min */
    res = hdc302x_basic_read_humidity_min(&humidity);
    if (res != 0)
    {
        (void)hdc302x_basic_deinit();

        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: humidity min is %0.2f%%.\n", humidity);

    /* read humidity max */
    res = hdc302x_basic_read_humidity_max(&humidity);
    if (res != 0)
    {
        (void)hdc302x_basic_deinit();

        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: humidity max is %0.2f%%.\n", humidity);

    /* read temperature min */
    res = hdc302x_basic_read_temperature_min(&temperature);
    if (res != 0)
    {
        (void)hdc302x_basic_deinit();

        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: temperature min is %0.2fC.\n", temperature);

    /* read temperature max */
    res = hdc302x_basic_read_temperature_max(&temperature);
    if (res != 0)
    {
        (void)hdc302x_basic_deinit();

        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: temperature max is %0.2fC.\n", temperature);
    
    ...
}

...
    
/* basic deinit */
(void)hdc302x_basic_deinit();

return 0;
```
#### example shot

```C
#include "driver_hdc302x_shot.h"

uint8_t res;
uint32_t i;
float temperature;
float humidity;

/* shot init */
res = hdc302x_shot_init(HDC302X_ADDRESS_00);
if (res != 0)
{
    return 1;
}

...
    
/* read data */
res = hdc302x_shot_read((float *)&temperature, (float *)&humidity);
if (res != 0)
{
    (void)hdc302x_shot_deinit();

    return 1;
}

/* loop */
for (i = 0; i < 3; i++)
{
    /* delay 1000ms */
    hdc302x_interface_delay_ms(1000);

    /* read data */
    res = hdc302x_shot_read((float *)&temperature, (float *)&humidity);
    if (res != 0)
    {
        (void)hdc302x_shot_deinit();

        return 1;
    }

    /* output */
    hdc302x_interface_debug_print("hdc302x: %d/%d.\n", (uint32_t)(i + 1), (uint32_t)3);
    hdc302x_interface_debug_print("hdc302x: temperature is %0.2fC.\n", temperature);
    hdc302x_interface_debug_print("hdc302x: humidity is %0.2f%%.\n", humidity);
    
    ...
}

...
    
/* shot deinit */
(void)hdc302x_shot_deinit();

return 0;
```
#### example interrupt

```C
#include "driver_hdc302x_interrupt.h"

uint8_t res;
uint32_t i;
float humidity_high = 50.0f;
float humidity_low = 30.0f;
float temperature_high = 30.0f;
float temperature_low = 20.0f;
float temperature;
float humidity;

static void a_callback(uint16_t type)
{
    switch (type)
    {
        case HDC302X_STATUS_OVERALL_ALERT :
        {
            hdc302x_interface_debug_print("hdc302x: irq overall alert.\n");
            
            break;
        }
        case HDC302X_STATUS_HEATER :
        {
            hdc302x_interface_debug_print("hdc302x: irq heater.\n");
            
            break;
        }
        case HDC302X_STATUS_RH_TRACKING_ALERT :
        {
            hdc302x_interface_debug_print("hdc302x: irq rh tracking alert.\n");
            
            break;
        }
        case HDC302X_STATUS_T_TRACKING_ALERT :
        {
            hdc302x_interface_debug_print("hdc302x: irq t tracking alert.\n");
            
            break;
        }
        case HDC302X_STATUS_RH_HIGH_TRACKING_ALERT :
        {
            hdc302x_interface_debug_print("hdc302x: irq rh high tracking alert.\n");
            
            break;
        }
        case HDC302X_STATUS_RH_LOW_TRACKING_ALERT :
        {
            hdc302x_interface_debug_print("hdc302x: irq rh low tracking alert.\n");
            
            break;
        }
        case HDC302X_STATUS_T_HIGH_TRACKING_ALERT :
        {
            hdc302x_interface_debug_print("hdc302x: irq t high tracking alert.\n");
            
            break;
        }
        case HDC302X_STATUS_T_LOW_TRACKING_ALERT :
        {
            hdc302x_interface_debug_print("hdc302x: irq t low tracking alert.\n");
            
            break;
        }
        case HDC302X_STATUS_DEVICE_RESET_DETECTED :
        {
            hdc302x_interface_debug_print("hdc302x: irq device reset detected.\n");
            
            break;
        }
        case HDC302X_STATUS_CHECKSUM_VERY :
        {
            hdc302x_interface_debug_print("hdc302x: irq checksum.\n");
            
            break;
        }
        default :
        {
            hdc302x_interface_debug_print("hdc302x: unknown code.\n");
            
            break;
        }
    }
}

/* interrupt init */
res = hdc302x_interrupt_init(HDC302X_ADDRESS_00, temperature_low, temperature_high,
                             humidity_low, humidity_high, a_callback);
if (res != 0)
{
    return 1;
}

...
    
/* loop */
for (i = 0; i < 3; i++)
{
    /* delay 1000ms */
    hdc302x_interface_delay_ms(1000);

    /* read data */
    res = hdc302x_interrupt_read((float *)&temperature, (float *)&humidity);
    if (res != 0)
    {
        (void)hdc302x_interrupt_deinit();

        return 1;
    }

    /* output */
    hdc302x_interface_debug_print("hdc302x: %d/%d.\n", (uint32_t)(i + 1), (uint32_t)3);
    hdc302x_interface_debug_print("hdc302x: temperature is %0.2fC.\n", temperature);
    hdc302x_interface_debug_print("hdc302x: humidity is %0.2f%%.\n", humidity);

    /* run irq */
    hdc302x_interrupt_irq_handler();
    
    ...
}

...
    
/* interrupt deinit */
(void)hdc302x_interrupt_deinit();

return 0;
```

### 文檔

在線文檔: [https://www.libdriver.com/docs/hdc302x/index.html](https://www.libdriver.com/docs/hdc302x/index.html)。

離線文檔: /doc/html/index.html。

### 貢獻

請參攷CONTRIBUTING.md。

### 版權

版權 (c) 2015 - 現在 LibDriver 版權所有

MIT 許可證（MIT）

特此免費授予任何獲得本軟件副本和相關文檔文件（下稱“軟件”）的人不受限制地處置該軟件的權利，包括不受限制地使用、複製、修改、合併、發布、分發、轉授許可和/或出售該軟件副本，以及再授權被配發了本軟件的人如上的權利，須在下列條件下：

上述版權聲明和本許可聲明應包含在該軟件的所有副本或實質成分中。

本軟件是“如此”提供的，沒有任何形式的明示或暗示的保證，包括但不限於對適銷性、特定用途的適用性和不侵權的保證。在任何情況下，作者或版權持有人都不對任何索賠、損害或其他責任負責，無論這些追責來自合同、侵權或其它行為中，還是產生於、源於或有關於本軟件以及本軟件的使用或其它處置。

### 聯繫我們

請聯繫lishifenging@outlook.com。
