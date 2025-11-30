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
 * @file      driver_hdc302x_basic.c
 * @brief     driver hdc302x basic source file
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

#include "driver_hdc302x_basic.h"

static hdc302x_handle_t gs_handle;        /**< hdc302x handle */

/**
 * @brief     basic example init
 * @param[in] addr iic device address
 * @return    status code
 *            - 0 success
 *            - 1 init failed
 * @note      none
 */
uint8_t hdc302x_basic_init(hdc302x_address_t addr)
{
    uint8_t res;
    
    /* link interface function */
    DRIVER_HDC302X_LINK_INIT(&gs_handle, hdc302x_handle_t);
    DRIVER_HDC302X_LINK_IIC_INIT(&gs_handle, hdc302x_interface_iic_init);
    DRIVER_HDC302X_LINK_IIC_DEINIT(&gs_handle, hdc302x_interface_iic_deinit);
    DRIVER_HDC302X_LINK_IIC_READ_ADDRESS16(&gs_handle, hdc302x_interface_iic_read_address16);
    DRIVER_HDC302X_LINK_IIC_WRITE_ADDRESS16(&gs_handle, hdc302x_interface_iic_write_address16);
    DRIVER_HDC302X_LINK_DELAY_MS(&gs_handle, hdc302x_interface_delay_ms);
    DRIVER_HDC302X_LINK_DEBUG_PRINT(&gs_handle, hdc302x_interface_debug_print);
    DRIVER_HDC302X_LINK_RECEIVE_CALLBACK(&gs_handle, hdc302x_interface_receive_callback);

    /* set addr */
    res = hdc302x_set_addr(&gs_handle, addr);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: set addr pin failed.\n");
        
        return 1;
    }
    
    /* hdc302x init */
    res = hdc302x_init(&gs_handle);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: init failed.\n");
        
        return 1;
    }
    
    /* set default low power mode */
    res = hdc302x_set_low_power_mode(&gs_handle, HDC302X_BASIC_DEFAULT_LOW_POWER_MODE);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: set low power mode failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    
    /* set default auto mode */
    res = hdc302x_set_auto_mode(&gs_handle, HDC302X_BASIC_DEFAULT_AUTO_MODE);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: set auto mode failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    
#if (HDC302X_BASIC_DEFAULT_HEATER != 0)
    /* enable heater */
    res = hdc302x_enable_heater(&gs_handle);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: enable heater failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
#else
    /* disable heater */
    res = hdc302x_disable_heater(&gs_handle);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: disable heater failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
#endif
    
    /* set default heater power */
    res = hdc302x_set_heater_power(&gs_handle, HDC302X_BASIC_DEFAULT_HEATER_POWER);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: set heater power failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    
    /* start continuous read */
    res = hdc302x_start_continuous_read(&gs_handle);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: start continuous read failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    
    return 0;
}

/**
 * @brief      basic example read
 * @param[out] *temperature pointer to a converted temperature buffer
 * @param[out] *humidity pointer to a converted humidity buffer
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 * @note       none
 */
uint8_t hdc302x_basic_read(float *temperature, float *humidity)
{
    uint16_t temperature_raw;
    uint16_t humidity_raw;
   
    /* read data */
    if (hdc302x_continuous_read(&gs_handle, (uint16_t *)&temperature_raw, temperature,
                               (uint16_t *)&humidity_raw, humidity) != 0)
    {
        return 1;
    }
    
    return 0;
}

/**
 * @brief      basic example read humidity min
 * @param[out] *humidity pointer to a converted humidity buffer
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 * @note       none
 */
uint8_t hdc302x_basic_read_humidity_min(float *humidity)
{
    uint16_t humidity_raw;
   
    /* read data */
    if (hdc302x_read_humidity_min(&gs_handle, (uint16_t *)&humidity_raw, humidity) != 0)
    {
        return 1;
    }
    
    return 0;
}

/**
 * @brief      basic example read humidity max
 * @param[out] *humidity pointer to a converted humidity buffer
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 * @note       none
 */
uint8_t hdc302x_basic_read_humidity_max(float *humidity)
{
    uint16_t humidity_raw;
   
    /* read data */
    if (hdc302x_read_humidity_max(&gs_handle, (uint16_t *)&humidity_raw, humidity) != 0)
    {
        return 1;
    }
    
    return 0;
}

/**
 * @brief      basic example read temperature min
 * @param[out] *temperature pointer to a converted temperature buffer
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 * @note       none
 */
uint8_t hdc302x_basic_read_temperature_min(float *temperature)
{
    uint16_t temperature_raw;
   
    /* read data */
    if (hdc302x_read_temperature_min(&gs_handle, &temperature_raw, temperature) != 0)
    {
        return 1;
    }
    
    return 0;
}

/**
 * @brief      basic example read temperature max
 * @param[out] *temperature pointer to a converted temperature buffer
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 * @note       none
 */
uint8_t hdc302x_basic_read_temperature_max(float *temperature)
{
    uint16_t temperature_raw;
   
    /* read data */
    if (hdc302x_read_temperature_max(&gs_handle, &temperature_raw, temperature) != 0)
    {
        return 1;
    }
    
    return 0;
}

/**
 * @brief  basic example deinit
 * @return status code
 *         - 0 success
 *         - 1 deinit failed
 * @note   none
 */
uint8_t hdc302x_basic_deinit(void)
{
    /* stop continuous read */
    if (hdc302x_stop_continuous_read(&gs_handle) != 0)
    {
        return 1;
    }
    
    /* close hdc302x */
    if (hdc302x_deinit(&gs_handle) != 0)
    {
        return 1;
    }
    
    return 0;
}

/**
 * @brief  basic example soft reset
 * @return status code
 *         - 0 success
 *         - 1 soft reset failed
 * @note   none
 */
uint8_t hdc302x_basic_soft_reset(void)
{
    /* soft reset */
    if (hdc302x_soft_reset(&gs_handle) != 0)
    {
        return 1;
    }
    
    return 0;
}

/**
 * @brief      basic example get nist id
 * @param[out] *id pointer to an id buffer
 * @return     status code
 *             - 0 success
 *             - 1 get nist id failed
 * @note       none
 */
uint8_t hdc302x_basic_get_nist_id(uint8_t id[6])
{
    /* get nist id */
    if (hdc302x_get_nist_id(&gs_handle, id) != 0)
    {
        return 1;
    }
    
    return 0;
}
