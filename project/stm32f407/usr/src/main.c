/**
 * Copyright (c) 2015 - present LibDriver All rights reserved
 * 
 * The MIT License (MIT)
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE. 
 *
 * @file      main.c
 * @brief     main source file
 * @version   1.0.0
 * @author    Shifeng Li
 * @date      2025-12-25
 *
 * <h3>history</h3>
 * <table>
 * <tr><th>Date        <th>Version  <th>Author      <th>Description
 * <tr><td>2025/12/25  <td>1.0      <td>Shifeng Li  <td>first upload
 * </table>
 */

#include "driver_hdc302x_register_test.h"
#include "driver_hdc302x_read_test.h"
#include "driver_hdc302x_interrupt_test.h"
#include "driver_hdc302x_basic.h"
#include "driver_hdc302x_shot.h"
#include "driver_hdc302x_interrupt.h"
#include "shell.h"
#include "clock.h"
#include "delay.h"
#include "uart.h"
#include "getopt.h"
#include <stdlib.h>

/**
 * @brief global var definition
 */
uint8_t g_buf[256];             /**< uart buffer */
volatile uint16_t g_len;        /**< uart buffer length */

/**
 * @brief     interface receive callback
 * @param[in] type irq type
 * @note      none
 */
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
        case HDC302X_STATUS_CHECKSUM_VERIFY :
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

/**
 * @brief     hdc302x full function
 * @param[in] argc arg numbers
 * @param[in] **argv arg address
 * @return    status code
 *            - 0 success
 *            - 1 run failed
 *            - 5 param is invalid
 * @note      none
 */
uint8_t hdc302x(uint8_t argc, char **argv)
{
    int c;
    int longindex = 0;
    const char short_options[] = "hipe:t:";
    const struct option long_options[] =
    {
        {"help", no_argument, NULL, 'h'},
        {"information", no_argument, NULL, 'i'},
        {"port", no_argument, NULL, 'p'},
        {"example", required_argument, NULL, 'e'},
        {"test", required_argument, NULL, 't'},
        {"addr", required_argument, NULL, 1},
        {"humidity-high", required_argument, NULL, 2},
        {"humidity-low", required_argument, NULL, 3},
        {"temperature-high", required_argument, NULL, 4},
        {"temperature-low", required_argument, NULL, 5},
        {"times", required_argument, NULL, 6},
        {NULL, 0, NULL, 0},
    };
    char type[33] = "unknown";
    hdc302x_address_t addr = HDC302X_ADDRESS_00;
    uint32_t times = 3;
    float humidity_high = 50.0f;
    float humidity_low = 30.0f;
    float temperature_high = 30.0f;
    float temperature_low = 20.0f;
    
    /* if no params */
    if (argc == 1)
    {
        /* goto the help */
        goto help;
    }
    
    /* init 0 */
    optind = 0;
    
    /* parse */
    do
    {
        /* parse the args */
        c = getopt_long(argc, argv, short_options, long_options, &longindex);
        
        /* judge the result */
        switch (c)
        {
            /* help */
            case 'h' :
            {
                /* set the type */
                memset(type, 0, sizeof(char) * 33);
                snprintf(type, 32, "h");
                
                break;
            }
            
            /* information */
            case 'i' :
            {
                /* set the type */
                memset(type, 0, sizeof(char) * 33);
                snprintf(type, 32, "i");
                
                break;
            }
            
            /* port */
            case 'p' :
            {
                /* set the type */
                memset(type, 0, sizeof(char) * 33);
                snprintf(type, 32, "p");
                
                break;
            }
            
            /* example */
            case 'e' :
            {
                /* set the type */
                memset(type, 0, sizeof(char) * 33);
                snprintf(type, 32, "e_%s", optarg);
                
                break;
            }
            
            /* test */
            case 't' :
            {
                /* set the type */
                memset(type, 0, sizeof(char) * 33);
                snprintf(type, 32, "t_%s", optarg);
                
                break;
            }
            
            /* address */
            case 1 :
            {
                if (strcmp("0", optarg) == 0)
                {
                    addr = HDC302X_ADDRESS_00;
                }
                else if (strcmp("1", optarg) == 0)
                {
                    addr = HDC302X_ADDRESS_01;
                }
                else if (strcmp("2", optarg) == 0)
                {
                    addr = HDC302X_ADDRESS_10;
                }
                else if (strcmp("3", optarg) == 0)
                {
                    addr = HDC302X_ADDRESS_11;
                }
                else
                {
                    return 5;
                }
                
                break;
            }
            
            /* humidity high */
            case 2 :
            {
                /* convert humidity high */
                humidity_high = (float)atof(optarg);
                
                break;
            }
            
            /* humidity low */
            case 3 :
            {
                /* convert humidity low */
                humidity_low = (float)atof(optarg);
                
                break;
            }
            
            /* temperature high */
            case 4 :
            {
                /* convert temperature high */
                temperature_high = (float)atof(optarg);
                
                break;
            }
            
            /* temperature low */
            case 5 :
            {
                /* convert temperature low */
                temperature_low = (float)atof(optarg);
                
                break;
            }
            
            /* running times */
            case 6 :
            {
                /* set the times */
                times = atol(optarg);
                
                break;
            }
            
            /* the end */
            case -1 :
            {
                break;
            }
            
            /* others */
            default :
            {
                return 5;
            }
        }
    } while (c != -1);

    /* run functions */
    if (strcmp("t_reg", type) == 0)
    {
        /* run register test */
        if (hdc302x_register_test(addr) != 0)
        {
            return 1;
        }
        
        return 0;
    }
    else if (strcmp("t_read", type) == 0)
    {
        /* run read test */
        if (hdc302x_read_test(addr, times) != 0)
        {
            return 1;
        }
        
        return 0;
    }
    else if (strcmp("t_int", type) == 0)
    {
        /* run interrupt test */
        if (hdc302x_interrupt_test(addr, temperature_low, temperature_high,
                                   humidity_low,  humidity_high, times) != 0)
        {
            return 1;
        }
        
        return 0;
    }
    else if (strcmp("e_read", type) == 0)
    {
        uint8_t res;
        uint32_t i;
        float temperature;
        float humidity;
        
        /* basic init */
        res = hdc302x_basic_init(addr);
        if (res != 0)
        {
            return 1;
        }
        
        /* loop */
        for (i = 0; i < times; i++)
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
            hdc302x_interface_debug_print("hdc302x: %d/%d.\n", (uint32_t)(i + 1), (uint32_t)times);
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
        }
        
        /* basic deinit */
        (void)hdc302x_basic_deinit();
        
        return 0;
    }
    else if (strcmp("e_shot", type) == 0)
    {
        uint8_t res;
        uint32_t i;
        float temperature;
        float humidity;
        
        /* shot init */
        res = hdc302x_shot_init(addr);
        if (res != 0)
        {
            return 1;
        }
        
        /* read data */
        res = hdc302x_shot_read((float *)&temperature, (float *)&humidity);
        if (res != 0)
        {
            (void)hdc302x_shot_deinit();
            
            return 1;
        }
        
        /* loop */
        for (i = 0; i < times; i++)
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
            hdc302x_interface_debug_print("hdc302x: %d/%d.\n", (uint32_t)(i + 1), (uint32_t)times);
            hdc302x_interface_debug_print("hdc302x: temperature is %0.2fC.\n", temperature);
            hdc302x_interface_debug_print("hdc302x: humidity is %0.2f%%.\n", humidity);
        }
        
        /* shot deinit */
        (void)hdc302x_shot_deinit();
        
        return 0;
    }
    else if (strcmp("e_id", type) == 0)
    {
        uint8_t res;
        uint8_t id[6];
        
        /* basic init */
        res = hdc302x_basic_init(addr);
        if (res != 0)
        {
            return 1;
        }
        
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
        
        /* basic deinit */
        (void)hdc302x_basic_deinit();
        
        return 0;
    }
    else if (strcmp("e_reset", type) == 0)
    {
        uint8_t res;
        
        /* basic init */
        res = hdc302x_basic_init(addr);
        if (res != 0)
        {
            return 1;
        }
        
        /* soft reset */
        res = hdc302x_basic_soft_reset();
        if (res != 0)
        {
            (void)hdc302x_basic_deinit();
            
            return 1;
        }
        
        /* output */
        hdc302x_interface_debug_print("hdc302x: soft reset.\n");
        
        /* basic deinit */
        (void)hdc302x_basic_deinit();
        
        return 0;
    }
    else if (strcmp("e_int", type) == 0)
    {
        uint8_t res;
        uint32_t i;
        float temperature;
        float humidity;
        
        /* interrupt init */
        res = hdc302x_interrupt_init(addr, temperature_low, temperature_high,
                                     humidity_low, humidity_high, a_callback);
        if (res != 0)
        {
            return 1;
        }
        
        /* loop */
        for (i = 0; i < times; i++)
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
            hdc302x_interface_debug_print("hdc302x: %d/%d.\n", (uint32_t)(i + 1), (uint32_t)times);
            hdc302x_interface_debug_print("hdc302x: temperature is %0.2fC.\n", temperature);
            hdc302x_interface_debug_print("hdc302x: humidity is %0.2f%%.\n", humidity);
            
            /* run irq */
            hdc302x_interrupt_irq_handler();
        }
        
        /* interrupt deinit */
        (void)hdc302x_interrupt_deinit();
        
        return 0;
    }
    else if (strcmp("h", type) == 0)
    {
        help:
        hdc302x_interface_debug_print("Usage:\n");
        hdc302x_interface_debug_print("  hdc302x (-i | --information)\n");
        hdc302x_interface_debug_print("  hdc302x (-h | --help)\n");
        hdc302x_interface_debug_print("  hdc302x (-p | --port)\n");
        hdc302x_interface_debug_print("  hdc302x (-t reg | --test=reg) [--addr=<0 | 1 | 2 | 3>]\n");
        hdc302x_interface_debug_print("  hdc302x (-t read | --test=read) [--addr=<0 | 1 | 2 | 3>] [--times=<num>]\n");
        hdc302x_interface_debug_print("  hdc302x (-t int | --test=int) [--addr=<0 | 1 | 2 | 3>] [--temperature-high=<deg>]\n");
        hdc302x_interface_debug_print("          [--temperature-low=<deg>] [--humidity-high=<percent>] [--humidity-low=<percent>] [--times=<num>]\n");
        hdc302x_interface_debug_print("  hdc302x (-e read | --example=read) [--addr=<0 | 1 | 2 | 3>] [--times=<num>]\n");
        hdc302x_interface_debug_print("  hdc302x (-e shot | --example=shot) [--addr=<0 | 1 | 2 | 3>] [--times=<num>]\n");
        hdc302x_interface_debug_print("  hdc302x (-e id | --example=id) [--addr=<0 | 1 | 2 | 3>]\n");
        hdc302x_interface_debug_print("  hdc302x (-e reset | --example=reset) [--addr=<0 | 1 | 2 | 3>]\n");
        hdc302x_interface_debug_print("  hdc302x (-e int | --example=int) [--addr=<0 | 1 | 2 | 3>] [--temperature-high=<deg>]\n");
        hdc302x_interface_debug_print("          [--temperature-low=<deg>] [--humidity-high=<percent>] [--humidity-low=<percent>] [--times=<num>]\n");
        hdc302x_interface_debug_print("\n");
        hdc302x_interface_debug_print("Options:\n");
        hdc302x_interface_debug_print("      --addr=<0 | 1 | 2 | 3>\n");
        hdc302x_interface_debug_print("                        Set the addr.([default: 0])\n");
        hdc302x_interface_debug_print("  -e <read | shot | id | reset | int>, --example=<read | shot | id | reset | int>\n");
        hdc302x_interface_debug_print("                        Run the driver example.\n");
        hdc302x_interface_debug_print("  -h, --help            Show the help.\n");
        hdc302x_interface_debug_print("      --humidity-high=<percent>\n");
        hdc302x_interface_debug_print("                        Set the humidity high threshold.([default: 50.0])\n");
        hdc302x_interface_debug_print("      --humidity-low=<percent>\n");
        hdc302x_interface_debug_print("                        Set the humidity low threshold.([default: 30.0])\n");
        hdc302x_interface_debug_print("  -i, --information     Show the chip information.\n");
        hdc302x_interface_debug_print("  -p, --port            Display the pin connections of the current board.\n");
        hdc302x_interface_debug_print("  -t <reg | read | int>, --test=<reg | read | int>\n");
        hdc302x_interface_debug_print("                        Run the driver test.\n");
        hdc302x_interface_debug_print("      --temperature-high=<deg>\n");
        hdc302x_interface_debug_print("                        Set the temperature high threshold.([default: 30.0])\n");
        hdc302x_interface_debug_print("      --temperature-low=<deg>\n");
        hdc302x_interface_debug_print("                        Set the temperature low threshold.([default: 20.0])\n");
        hdc302x_interface_debug_print("      --times=<num>     Set the running times.([default: 3])\n");
        
        return 0;
    }
    else if (strcmp("i", type) == 0)
    {
        hdc302x_info_t info;
        
        /* print hdc302x info */
        hdc302x_info(&info);
        hdc302x_interface_debug_print("hdc302x: chip is %s.\n", info.chip_name);
        hdc302x_interface_debug_print("hdc302x: manufacturer is %s.\n", info.manufacturer_name);
        hdc302x_interface_debug_print("hdc302x: interface is %s.\n", info.interface);
        hdc302x_interface_debug_print("hdc302x: driver version is %d.%d.\n", info.driver_version / 1000, (info.driver_version % 1000) / 100);
        hdc302x_interface_debug_print("hdc302x: min supply voltage is %0.1fV.\n", info.supply_voltage_min_v);
        hdc302x_interface_debug_print("hdc302x: max supply voltage is %0.1fV.\n", info.supply_voltage_max_v);
        hdc302x_interface_debug_print("hdc302x: max current is %0.2fmA.\n", info.max_current_ma);
        hdc302x_interface_debug_print("hdc302x: max temperature is %0.1fC.\n", info.temperature_max);
        hdc302x_interface_debug_print("hdc302x: min temperature is %0.1fC.\n", info.temperature_min);
        
        return 0;
    }
    else if (strcmp("p", type) == 0)
    {
        /* print pin connection */
        hdc302x_interface_debug_print("hdc302x: SCL connected to GPIOB PIN8.\n");
        hdc302x_interface_debug_print("hdc302x: SDA connected to GPIOB PIN9.\n");
        
        return 0;
    }
    else
    {
        return 5;
    }
}

/**
 * @brief main function
 * @note  none
 */
int main(void)
{
    uint8_t res;
    
    /* stm32f407 clock init and hal init */
    clock_init();
    
    /* delay init */
    delay_init();
    
    /* uart init */
    uart_init(115200);
    
    /* shell init && register hdc302x function */
    shell_init();
    shell_register("hdc302x", hdc302x);
    uart_print("hdc302x: welcome to libdriver hdc302x.\n");
    
    while (1)
    {
        /* read uart */
        g_len = uart_read(g_buf, 256);
        if (g_len != 0)
        {
            /* run shell */
            res = shell_parse((char *)g_buf, g_len);
            if (res == 0)
            {
                /* run success */
            }
            else if (res == 1)
            {
                uart_print("hdc302x: run failed.\n");
            }
            else if (res == 2)
            {
                uart_print("hdc302x: unknown command.\n");
            }
            else if (res == 3)
            {
                uart_print("hdc302x: length is too long.\n");
            }
            else if (res == 4)
            {
                uart_print("hdc302x: pretreat failed.\n");
            }
            else if (res == 5)
            {
                uart_print("hdc302x: param is invalid.\n");
            }
            else
            {
                uart_print("hdc302x: unknown status code.\n");
            }
            uart_flush();
        }
        delay_ms(100);
    }
}
