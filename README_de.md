[English](/README.md) | [ 简体中文](/README_zh-Hans.md) | [繁體中文](/README_zh-Hant.md) | [日本語](/README_ja.md) | [Deutsch](/README_de.md) | [한국어](/README_ko.md)

<div align=center>
<img src="/doc/image/logo.svg" width="400" height="150"/>
</div>

## LibDriver HDC302X
[![MISRA](https://img.shields.io/badge/misra-compliant-brightgreen.svg)](/misra/README.md) [![API](https://img.shields.io/badge/api-reference-blue.svg)](https://www.libdriver.com/docs/hdc302x/index.html) [![License](https://img.shields.io/badge/license-MIT-brightgreen.svg)](/LICENSE) 

Der HDC302x ist ein integrierter, kapazitiver Sensor für relative Luftfeuchtigkeit (rF) und Temperatur. Er bietet hochpräzise Messungen über einen weiten Versorgungsspannungsbereich (1,62 V – 5,5 V) und einen extrem niedrigen Stromverbrauch in einem kompakten 2,5 mm × 2,5 mm × 0,8 mm WSON 8-Pin-Gehäuse. Sowohl der Temperatur- als auch der Luftfeuchtigkeitssensor werden zu 100 % getestet und in einer NIST-rückführbaren Produktionsumgebung justiert. Die Verifizierung erfolgt mit Geräten, die nach ISO/IEC 17025 kalibriert sind. Die Offset-Fehlerkorrektur reduziert den rF-Sensor-Offset aufgrund von Alterung, extremen Betriebsbedingungen und Verunreinigungen und stellt so die Einhaltung der Genauigkeitsspezifikationen sicher. Für batteriebetriebene IoT-Anwendungen ermöglichen der automatische Messmodus und die ALERT-Funktion einen geringen Systemstromverbrauch durch maximale MCU-Schlafzeit. Vier verschiedene I²C-Adressen unterstützen Geschwindigkeiten bis zu 1 MHz. Eine Heizung dient zur Ableitung von Kondenswasser und Feuchtigkeit. Der HDC302x ist ein offenes Gehäuse ohne Schutzabdeckung. Zwei Gerätevarianten, HDC3021 und HDC3022, verfügen über eine Abdeckung zum Schutz des offenen RH-Sensors. HDC3021 besitzt ein abnehmbares Schutzband, das das Auftragen von Schutzlackierungen und die Reinigung der Leiterplatte ermöglicht. HDC3022 ist mit einer permanenten IP67-Filtermembran ausgestattet, die vor Staub und Kondenswasser schützt.

LibDriver HDC302X ist der voll funktionsfähige Treiber von HDC302X, der von LibDriver eingeführt wurde. Er bietet die Funktion zum Lesen von Temperatur, relativer Luftfeuchtigkeit und eine Interrupt-Funktion. LibDriver ist MISRA-kompatibel.

### Inhaltsverzeichnis

  - [Anweisung](#Anweisung)
  - [Installieren](#Installieren)
  - [Nutzung](#Nutzung)
    - [example basic](#example-basic)
    - [example shot](#example-shot)
    - [example interrupt](#example-interrupt)
  - [Dokument](#Dokument)
  - [Beitrag](#Beitrag)
  - [Lizenz](#Lizenz)
  - [Kontaktieren Sie uns](#Kontaktieren-Sie-uns)

### Anweisung

/src enthält LibDriver HDC302X-Quelldateien.

/interface enthält die plattformunabhängige Vorlage LibDriver HDC302X IIC.

/test enthält den Testcode des LibDriver HDC302X-Treibers und dieser Code kann die erforderliche Funktion des Chips einfach testen.

/example enthält LibDriver HDC302X-Beispielcode.

/doc enthält das LibDriver HDC302X-Offlinedokument.

/Datenblatt enthält HDC302X-Datenblatt.

/project enthält den allgemeinen Beispielcode für Linux- und MCU-Entwicklungsboards. Alle Projekte verwenden das Shell-Skript, um den Treiber zu debuggen, und die detaillierten Anweisungen finden Sie in der README.md jedes Projekts.

/misra enthält die Ergebnisse des LibDriver MISRA Code Scans.

### Installieren

Verweisen Sie auf eine plattformunabhängige IIC-Schnittstellenvorlage und stellen Sie Ihren Plattform-IIC-Treiber fertig.

Fügen Sie das Verzeichnis /src, den Schnittstellentreiber für Ihre Plattform und Ihre eigenen Treiber zu Ihrem Projekt hinzu. Wenn Sie die Standardbeispieltreiber verwenden möchten, fügen Sie das Verzeichnis /example zu Ihrem Projekt hinzu.

### Nutzung

Sie können auf die Beispiele im Verzeichnis /example zurückgreifen, um Ihren eigenen Treiber zu vervollständigen. Wenn Sie die Standardprogrammierbeispiele verwenden möchten, erfahren Sie hier, wie Sie diese verwenden.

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

### Dokument

Online-Dokumente: [https://www.libdriver.com/docs/hdc302x/index.html](https://www.libdriver.com/docs/hdc302x/index.html).

Offline-Dokumente: /doc/html/index.html.

### Beitrag

Bitte beachten Sie CONTRIBUTING.md.

### Lizenz

Urheberrechte © (c) 2015 - Gegenwart LibDriver Alle Rechte vorbehalten



Die MIT-Lizenz (MIT)



Hiermit wird jeder Person kostenlos die Erlaubnis erteilt, eine Kopie zu erhalten

dieser Software und zugehörigen Dokumentationsdateien (die „Software“) zu behandeln

in der Software ohne Einschränkung, einschließlich, aber nicht beschränkt auf die Rechte

zu verwenden, zu kopieren, zu modifizieren, zusammenzuführen, zu veröffentlichen, zu verteilen, unterzulizenzieren und/oder zu verkaufen

Kopien der Software und Personen, denen die Software gehört, zu gestatten

dazu eingerichtet werden, unter folgenden Bedingungen:



Der obige Urheberrechtshinweis und dieser Genehmigungshinweis müssen in allen enthalten sein

Kopien oder wesentliche Teile der Software.



DIE SOFTWARE WIRD "WIE BESEHEN" BEREITGESTELLT, OHNE JEGLICHE GEWÄHRLEISTUNG, AUSDRÜCKLICH ODER

STILLSCHWEIGEND, EINSCHLIESSLICH, ABER NICHT BESCHRÄNKT AUF DIE GEWÄHRLEISTUNG DER MARKTGÄNGIGKEIT,

EIGNUNG FÜR EINEN BESTIMMTEN ZWECK UND NICHTVERLETZUNG VON RECHTEN DRITTER. IN KEINEM FALL DARF DAS

AUTOREN ODER URHEBERRECHTSINHABER HAFTEN FÜR JEGLICHE ANSPRÜCHE, SCHÄDEN ODER ANDERE

HAFTUNG, OB AUS VERTRAG, DELIKT ODER ANDERWEITIG, ENTSTEHEND AUS,

AUS ODER IM ZUSAMMENHANG MIT DER SOFTWARE ODER DER VERWENDUNG ODER ANDEREN HANDLUNGEN MIT DER

SOFTWARE.

### Kontaktieren Sie uns

Bitte senden Sie eine E-Mail an lishifenging@outlook.com.