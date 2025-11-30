[English](/README.md) | [ 简体中文](/README_zh-Hans.md) | [繁體中文](/README_zh-Hant.md) | [日本語](/README_ja.md) | [Deutsch](/README_de.md) | [한국어](/README_ko.md)

<div align=center>
<img src="/doc/image/logo.svg" width="400" height="150"/>
</div>

## LibDriver HDC302X

[![MISRA](https://img.shields.io/badge/misra-compliant-brightgreen.svg)](/misra/README.md) [![API](https://img.shields.io/badge/api-reference-blue.svg)](https://www.libdriver.com/docs/hdc302x/index.html) [![License](https://img.shields.io/badge/license-MIT-brightgreen.svg)](/LICENSE)

HDC302x는 통합형 정전식 기반 상대 습도(RH) 및 온도 센서입니다. 이 장치는 2.5mm x 2.5mm x 0.8mm WSON 8핀 패키지에서 넓은 공급 범위(1.62V~5.5V)에서 고정밀 측정과 초저전력 소모를 제공합니다. 온도 및 습도 센서는 모두 NIST 추적 가능하고 ISO/IEC 17025 표준에 따라 교정된 장비로 검증된 생산 설정에서 100% 테스트 및 트리밍되었습니다. 오프셋 오류 수정은 노후화, 극한 작동 조건 노출 및 오염 물질로 인한 RH 센서 오프셋을 줄여 장치를 정확도 사양 내로 되돌립니다. 배터리 IoT 애플리케이션의 경우 자동 측정 모드와 ALERT 기능은 MCU 절전 시간을 최대화하여 시스템 전력을 낮춥니다. 최대 1MHz의 속도를 지원하는 4가지 I2C 주소가 있습니다. 응축 및 습기를 방출하기 위한 히터를 사용할 수 있습니다. HDC3020은 보호 커버가 없는 개방형 캐비티 패키지입니다. HDC3021과 HDC3022의 두 가지 모델에는 개방형 캐비티 RH 센서를 보호하는 커버 옵션이 있습니다. HDC3021에는 컨포멀 코팅 및 PCB 세척이 가능한 탈착식 보호 테이프가 있습니다. HDC3022에는 먼지와 결로로부터 보호하는 영구 IP67 필터 멤브레인이 있습니다.

LibDriver HDC302X은 LibDriver에서 출시한 HDC302X의 전체 기능 드라이버입니다. 온도, 상대 습도 및 인터럽트 기능을 읽는 기능을 제공합니다. LibDriver는 MISRA를 준수합니다.

### 콘텐츠

  - [설명](#설명)
  - [설치](#설치)
  - [사용](#사용)
    - [example basic](#example-basic)
    - [example shot](#example-shot)
    - [example interrupt](#example-interrupt)
  - [문서](#문서)
  - [기고](#기고)
  - [저작권](#저작권)
  - [문의하기](#문의하기)

### 설명

/src 디렉토리에는 LibDriver HDC302X의 소스 파일이 포함되어 있습니다.

/interface 디렉토리에는 LibDriver HDC302X용 플랫폼 독립적인 IIC버스 템플릿이 포함되어 있습니다.

/test 디렉토리에는 LibDriver HDC302X드라이버 테스트 프로그램이 포함되어 있어 칩의 필요한 기능을 간단히 테스트할 수 있습니다.

/example 디렉토리에는 LibDriver HDC302X프로그래밍 예제가 포함되어 있습니다.

/doc 디렉토리에는 LibDriver HDC302X오프라인 문서가 포함되어 있습니다.

/datasheet 디렉토리에는 HDC302X데이터시트가 있습니다.

/project 디렉토리에는 일반적으로 사용되는 Linux 및 마이크로컨트롤러 개발 보드의 프로젝트 샘플이 포함되어 있습니다. 모든 프로젝트는 디버깅 방법으로 셸 스크립트를 사용하며, 자세한 내용은 각 프로젝트의 README.md를 참조하십시오.

/misra 에는 LibDriver misra 코드 검색 결과가 포함됩니다.

### 설치

/interface 디렉토리에서 플랫폼 독립적인 IIC버스 템플릿을 참조하여 지정된 플랫폼에 대한 IIC버스 드라이버를 완성하십시오.

/src 디렉터리, 플랫폼용 인터페이스 드라이버 및 자체 드라이버를 프로젝트에 추가합니다. 기본 예제 드라이버를 사용하려면 /example 디렉터리를 프로젝트에 추가합니다.

### 사용

/example 디렉터리의 예제를 참조하여 자신만의 드라이버를 완성할 수 있습니다. 기본 프로그래밍 예제를 사용하려는 경우 사용 방법은 다음과 같습니다.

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

### 문서

온라인 문서: [https://www.libdriver.com/docs/hdc302x/index.html](https://www.libdriver.com/docs/hdc302x/index.html).

오프라인 문서: /doc/html/index.html.

### 기고

CONTRIBUTING.md 를 참조하십시오.

### 저작권

저작권 (c) 2015 - 지금 LibDriver 판권 소유

MIT 라이선스(MIT)

이 소프트웨어 및 관련 문서 파일("소프트웨어")의 사본을 얻은 모든 사람은 이에 따라 무제한 사용, 복제, 수정, 통합, 출판, 배포, 2차 라이선스를 포함하여 소프트웨어를 처분할 수 있는 권리가 부여됩니다. 소프트웨어의 사본에 대한 라이선스 및/또는 판매, 그리고 소프트웨어가 위와 같이 배포된 사람의 권리에 대한 2차 라이선스는 다음 조건에 따릅니다.

위의 저작권 표시 및 이 허가 표시는 이 소프트웨어의 모든 사본 또는 내용에 포함됩니다.

이 소프트웨어는 상품성, 특정 목적에의 적합성 및 비침해에 대한 보증을 포함하되 이에 국한되지 않는 어떠한 종류의 명시적 또는 묵시적 보증 없이 "있는 그대로" 제공됩니다. 어떤 경우에도 저자 또는 저작권 소유자는 계약, 불법 행위 또는 기타 방식에 관계없이 소프트웨어 및 기타 소프트웨어 사용으로 인해 발생하거나 이와 관련하여 발생하는 청구, 손해 또는 기타 책임에 대해 책임을 지지 않습니다.

### 문의하기

연락주세요lishifenging@outlook.com.