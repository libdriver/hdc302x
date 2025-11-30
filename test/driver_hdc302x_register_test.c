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
 * @file      driver_hdc302x_register_test.c
 * @brief     driver hdc302x register test source file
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
#include <stdlib.h>

static hdc302x_handle_t gs_handle;        /**< hdc302x handle */

/**
 * @brief     register test
 * @param[in] addr_pin iic device address
 * @return    status code
 *            - 0 success
 *            - 1 test failed
 * @note      none
 */
uint8_t hdc302x_register_test(hdc302x_address_t addr_pin)
{
    uint8_t res;
    uint8_t id[6];
    uint8_t temperature_symbol;
    uint8_t humidity_symbol;
    uint8_t temperature_symbol_check;
    uint8_t humidity_symbol_check;
    uint16_t threshold;
    uint16_t threshold_check;
    uint16_t power;
    uint16_t power_check;
    uint16_t status;
    uint16_t reg;
    uint16_t offset;
    uint16_t config;
    float temperature_deg;
    float humidity_percentage;
    float temperature_deg_check;
    float humidity_percentage_check;
    hdc302x_address_t addr;
    hdc302x_info_t info;
    hdc302x_low_power_mode_t low_power_mode;
    hdc302x_auto_mode_t auto_mode;
    
    /* link interface function */
    DRIVER_HDC302X_LINK_INIT(&gs_handle, hdc302x_handle_t);
    DRIVER_HDC302X_LINK_IIC_INIT(&gs_handle, hdc302x_interface_iic_init);
    DRIVER_HDC302X_LINK_IIC_DEINIT(&gs_handle, hdc302x_interface_iic_deinit);
    DRIVER_HDC302X_LINK_IIC_READ_ADDRESS16(&gs_handle, hdc302x_interface_iic_read_address16);
    DRIVER_HDC302X_LINK_IIC_WRITE_ADDRESS16(&gs_handle, hdc302x_interface_iic_write_address16);
    DRIVER_HDC302X_LINK_DELAY_MS(&gs_handle, hdc302x_interface_delay_ms);
    DRIVER_HDC302X_LINK_DEBUG_PRINT(&gs_handle, hdc302x_interface_debug_print);
    DRIVER_HDC302X_LINK_RECEIVE_CALLBACK(&gs_handle, hdc302x_interface_receive_callback);
    
    /* get information */
    res = hdc302x_info(&info);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: get info failed.\n");
       
        return 1;
    }
    else
    {
        /* print chip info */
        hdc302x_interface_debug_print("hdc302x: chip is %s.\n", info.chip_name);
        hdc302x_interface_debug_print("hdc302x: manufacturer is %s.\n", info.manufacturer_name);
        hdc302x_interface_debug_print("hdc302x: interface is %s.\n", info.interface);
        hdc302x_interface_debug_print("hdc302x: driver version is %d.%d.\n", info.driver_version / 1000, (info.driver_version % 1000) / 100);
        hdc302x_interface_debug_print("hdc302x: min supply voltage is %0.1fV.\n", info.supply_voltage_min_v);
        hdc302x_interface_debug_print("hdc302x: max supply voltage is %0.1fV.\n", info.supply_voltage_max_v);
        hdc302x_interface_debug_print("hdc302x: max current is %0.2fmA.\n", info.max_current_ma);
        hdc302x_interface_debug_print("hdc302x: max temperature is %0.1fC.\n", info.temperature_max);
        hdc302x_interface_debug_print("hdc302x: min temperature is %0.1fC.\n", info.temperature_min);
    }
    
    /* start register test */
    hdc302x_interface_debug_print("hdc302x: start register test.\n");

    /* hdc302x_set_addr/hdc302x_get_addr test */
    hdc302x_interface_debug_print("hdc302x: hdc302x_set_addr/hdc302x_get_addr test.\n");
    
    /* set addr 00 */
    res = hdc302x_set_addr(&gs_handle, HDC302X_ADDRESS_00);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: set addr failed.\n");
       
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: set addr 00.\n");
    res = hdc302x_get_addr(&gs_handle, &addr);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: get addr failed.\n");
       
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: check addr %s.\n", (addr == HDC302X_ADDRESS_00) ? "ok" : "error");
    
    /* set addr 01 */
    res = hdc302x_set_addr(&gs_handle, HDC302X_ADDRESS_01);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: set addr failed.\n");
       
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: set addr 01.\n");
    res = hdc302x_get_addr(&gs_handle, &addr);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: get addr failed.\n");
       
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: check addr %s.\n", (addr == HDC302X_ADDRESS_01) ? "ok" : "error");
    
    /* set addr 10 */
    res = hdc302x_set_addr(&gs_handle, HDC302X_ADDRESS_10);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: set addr failed.\n");
       
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: set addr 10.\n");
    res = hdc302x_get_addr(&gs_handle, &addr);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: get addr failed.\n");
       
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: check addr %s.\n", (addr == HDC302X_ADDRESS_10) ? "ok" : "error");
    
    /* set addr 11 */
    res = hdc302x_set_addr(&gs_handle, HDC302X_ADDRESS_11);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: set addr failed.\n");
       
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: set addr 11.\n");
    res = hdc302x_get_addr(&gs_handle, &addr);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: get addr failed.\n");
       
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: check addr %s.\n", (addr == HDC302X_ADDRESS_11) ? "ok" : "error");
    
    /* set the address */
    res = hdc302x_set_addr(&gs_handle, addr_pin);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: set addr failed.\n");
       
        return 1;
    }
    
    /* init the hdc302x */
    res = hdc302x_init(&gs_handle);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: init failed.\n");
       
        return 1;
    }
    
    /* hdc302x_set_low_power_mode/hdc302x_get_low_power_mode test */
    hdc302x_interface_debug_print("hdc302x: hdc302x_set_low_power_mode/hdc302x_get_low_power_mode test.\n");
    
    /* set low power mode0 */
    res = hdc302x_set_low_power_mode(&gs_handle, HDC302X_LOW_POWER_MODE_0);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: set low power mode failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: set low power mode0.\n");
    res = hdc302x_get_low_power_mode(&gs_handle, &low_power_mode);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: get low power mode failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: check low power mode %s.\n", (low_power_mode == HDC302X_LOW_POWER_MODE_0) ? "ok" : "error");
    
    /* set low power mode1 */
    res = hdc302x_set_low_power_mode(&gs_handle, HDC302X_LOW_POWER_MODE_1);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: set low power mode failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: set low power mode1.\n");
    res = hdc302x_get_low_power_mode(&gs_handle, &low_power_mode);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: get low power mode failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: check low power mode %s.\n", (low_power_mode == HDC302X_LOW_POWER_MODE_1) ? "ok" : "error");
    
    /* set low power mode2 */
    res = hdc302x_set_low_power_mode(&gs_handle, HDC302X_LOW_POWER_MODE_2);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: set low power mode failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: set low power mode2.\n");
    res = hdc302x_get_low_power_mode(&gs_handle, &low_power_mode);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: get low power mode failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: check low power mode %s.\n", (low_power_mode == HDC302X_LOW_POWER_MODE_2) ? "ok" : "error");
    
    /* set low power mode3 */
    res = hdc302x_set_low_power_mode(&gs_handle, HDC302X_LOW_POWER_MODE_3);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: set low power mode failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: set low power mode3.\n");
    res = hdc302x_get_low_power_mode(&gs_handle, &low_power_mode);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: get low power mode failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: check low power mode %s.\n", (low_power_mode == HDC302X_LOW_POWER_MODE_3) ? "ok" : "error");
    
    /* hdc302x_set_auto_mode/hdc302x_get_auto_mode test */
    hdc302x_interface_debug_print("hdc302x: hdc302x_set_auto_mode/hdc302x_get_auto_mode test.\n");
    
    /* set auto mode 0.5hz */
    res = hdc302x_set_auto_mode(&gs_handle, HDC302X_AUTO_MODE_0P5_HZ);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: set auto mode failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: set auto mode 0.5hz.\n");
    res = hdc302x_get_auto_mode(&gs_handle, &auto_mode);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: get auto mode failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: check auto mode %s.\n", (auto_mode == HDC302X_AUTO_MODE_0P5_HZ) ? "ok" : "error");
    
    /* set auto mode 1hz */
    res = hdc302x_set_auto_mode(&gs_handle, HDC302X_AUTO_MODE_1_HZ);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: set auto mode failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: set auto mode 1hz.\n");
    res = hdc302x_get_auto_mode(&gs_handle, &auto_mode);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: get auto mode failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: check auto mode %s.\n", (auto_mode == HDC302X_AUTO_MODE_1_HZ) ? "ok" : "error");
    
    /* set auto mode 2hz */
    res = hdc302x_set_auto_mode(&gs_handle, HDC302X_AUTO_MODE_2_HZ);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: set auto mode failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: set auto mode 2hz.\n");
    res = hdc302x_get_auto_mode(&gs_handle, &auto_mode);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: get auto mode failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: check auto mode %s.\n", (auto_mode == HDC302X_AUTO_MODE_2_HZ) ? "ok" : "error");
    
    /* set auto mode 4hz */
    res = hdc302x_set_auto_mode(&gs_handle, HDC302X_AUTO_MODE_4_HZ);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: set auto mode failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: set auto mode 4hz.\n");
    res = hdc302x_get_auto_mode(&gs_handle, &auto_mode);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: get auto mode failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: check auto mode %s.\n", (auto_mode == HDC302X_AUTO_MODE_4_HZ) ? "ok" : "error");
    
    /* set auto mode 10hz */
    res = hdc302x_set_auto_mode(&gs_handle, HDC302X_AUTO_MODE_10_HZ);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: set auto mode failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: set auto mode 10hz.\n");
    res = hdc302x_get_auto_mode(&gs_handle, &auto_mode);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: get auto mode failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: check auto mode %s.\n", (auto_mode == HDC302X_AUTO_MODE_10_HZ) ? "ok" : "error");
    
    /* hdc302x_write_set_low_alert/hdc302x_read_set_low_alert test */
    hdc302x_interface_debug_print("hdc302x: hdc302x_write_set_low_alert/hdc302x_read_set_low_alert test.\n");
    
    threshold = rand() % 0xFFFFU;
    res = hdc302x_write_set_low_alert(&gs_handle, threshold);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: write set low alert failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: write threshold 0x%04X.\n", threshold);
    res = hdc302x_read_set_low_alert(&gs_handle, &threshold_check);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: read set low alert failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: check threshold %s.\n", (threshold == threshold_check) ? "ok" : "error");
    
    /* hdc302x_write_clear_low_alert/hdc302x_read_clear_low_alert test */
    hdc302x_interface_debug_print("hdc302x: hdc302x_write_clear_low_alert/hdc302x_read_clear_low_alert test.\n");
    
    threshold = rand() % 0xFFFFU;
    res = hdc302x_write_clear_low_alert(&gs_handle, threshold);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: write clear low alert failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: write threshold 0x%04X.\n", threshold);
    res = hdc302x_read_clear_low_alert(&gs_handle, &threshold_check);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: read clear low alert failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: check threshold %s.\n", (threshold == threshold_check) ? "ok" : "error");
    
    /* hdc302x_write_set_high_alert/hdc302x_read_set_high_alert test */
    hdc302x_interface_debug_print("hdc302x: hdc302x_write_set_high_alert/hdc302x_read_set_high_alert test.\n");
    
    threshold = rand() % 0xFFFFU;
    res = hdc302x_write_set_high_alert(&gs_handle, threshold);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: write set high alert failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: write threshold 0x%04X.\n", threshold);
    res = hdc302x_read_set_high_alert(&gs_handle, &threshold_check);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: read set high alert failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: check threshold %s.\n", (threshold == threshold_check) ? "ok" : "error");
    
    /* hdc302x_write_clear_high_alert/hdc302x_read_clear_high_alert test */
    hdc302x_interface_debug_print("hdc302x: hdc302x_write_clear_high_alert/hdc302x_read_clear_high_alert test.\n");
    
    threshold = rand() % 0xFFFFU;
    res = hdc302x_write_clear_high_alert(&gs_handle, threshold);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: write clear high alert failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: write threshold 0x%04X.\n", threshold);
    res = hdc302x_read_clear_high_alert(&gs_handle, &threshold_check);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: read clear high alert failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: check threshold %s.\n", (threshold == threshold_check) ? "ok" : "error");
    
    /* hdc302x_set_heater_power/hdc302x_get_heater_power test */
    hdc302x_interface_debug_print("hdc302x: hdc302x_set_heater_power/hdc302x_get_heater_power test.\n");
    
    power = rand() % 0x3FFFU;
    res = hdc302x_set_heater_power(&gs_handle, power);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: set heater power failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: set heater power 0x%04X.\n", power);
    res = hdc302x_get_heater_power(&gs_handle, &power_check);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: get heater power failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: check heater power %s.\n", (power == power_check) ? "ok" : "error");
    
    /* hdc302x_enable_heater test */
    hdc302x_interface_debug_print("hdc302x: hdc302x_enable_heater test.\n");
    
    /* enable heater */
    res = hdc302x_enable_heater(&gs_handle);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: enable heater failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: check enable heater %s.\n", (res == 0) ? "ok" : "error");
    
    /* hdc302x_disable_heater test */
    hdc302x_interface_debug_print("hdc302x: hdc302x_disable_heater test.\n");
    
    /* disable heater */
    res = hdc302x_disable_heater(&gs_handle);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: disable heater failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: check disable heater %s.\n", (res == 0) ? "ok" : "error");
    
    /* hdc302x_get_nist_id test */
    hdc302x_interface_debug_print("hdc302x: hdc302x_get_nist_id test.\n");
    
    /* get nist id */
    res = hdc302x_get_nist_id(&gs_handle, id);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: get nist id failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: nist id is 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X.\n",
                                  id[0], id[1], id[2], id[3], id[4], id[5]);
    
    /* hdc302x_get_status test */
    hdc302x_interface_debug_print("hdc302x: hdc302x_get_status test.\n");
    
    /* get status */
    res = hdc302x_get_status(&gs_handle, &status);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: get status failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: status is 0x%04X.\n", status);
    
    /* hdc302x_clear_status test */
    hdc302x_interface_debug_print("hdc302x: hdc302x_clear_status test.\n");
    
    /* clear status */
    res = hdc302x_clear_status(&gs_handle);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: clear status failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: check clear status %s.\n", (res == 0) ? "ok" : "error");
    
    /* hdc302x_alert_threshold_convert_to_register/hdc302x_alert_threshold_convert_to_data test */
    hdc302x_interface_debug_print("hdc302x: hdc302x_alert_threshold_convert_to_register/hdc302x_alert_threshold_convert_to_data test.\n");
    
    temperature_deg = (float)(rand() % 10000) / 100.0f;
    humidity_percentage = (float)(rand() % 10000) / 100.0f;
    res = hdc302x_alert_threshold_convert_to_register(&gs_handle, temperature_deg, humidity_percentage, &reg);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: alert threshold convert to register failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: set temperature %0.2fC.\n", temperature_deg);
    hdc302x_interface_debug_print("hdc302x: set humidity %0.2f%%.\n", humidity_percentage);
    res = hdc302x_alert_threshold_convert_to_data(&gs_handle, reg, &temperature_deg_check, &humidity_percentage_check);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: alert threshold convert to data failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: check temperature %0.2fC.\n", temperature_deg_check);
    hdc302x_interface_debug_print("hdc302x: check humidity %0.2f%%.\n", humidity_percentage_check);
    
    /* hdc302x_offset_convert_to_register/hdc302x_offset_convert_to_data test */
    hdc302x_interface_debug_print("hdc302x: hdc302x_offset_convert_to_register/hdc302x_offset_convert_to_data test.\n");
    
    temperature_symbol = ((rand() % 2) != 0) ? 1 : 0;
    humidity_symbol = ((rand() % 2) != 0) ? 1 : 0;
    temperature_deg = (float)(rand() % 2000) / 100.0f;
    humidity_percentage = (float)(rand() % 2000) / 100.0f;
    res = hdc302x_offset_convert_to_register(&gs_handle, temperature_symbol, temperature_deg,
                                             humidity_symbol, humidity_percentage, &reg);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: offset convert to register failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: set temperature symbol %d.\n", temperature_symbol);
    hdc302x_interface_debug_print("hdc302x: set temperature %0.2fC.\n", temperature_deg);
    hdc302x_interface_debug_print("hdc302x: set humidity symbol %d.\n", humidity_symbol);
    hdc302x_interface_debug_print("hdc302x: set humidity %0.2f%%.\n", humidity_percentage);
    res = hdc302x_offset_convert_to_data(&gs_handle, reg,
                                         &temperature_symbol_check, &temperature_deg_check,
                                         &humidity_symbol_check, &humidity_percentage_check);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: offset convert to data failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: check temperature symbol %d.\n", temperature_symbol_check);
    hdc302x_interface_debug_print("hdc302x: check temperature %0.2fC.\n", temperature_deg_check);
    hdc302x_interface_debug_print("hdc302x: check humidity symbol %d.\n", humidity_symbol_check);
    hdc302x_interface_debug_print("hdc302x: check humidity %0.2f%%.\n", humidity_percentage_check);
    
    /* hdc302x_nvm_read_temperature_humidity_offset test */
    hdc302x_interface_debug_print("hdc302x: hdc302x_nvm_read_temperature_humidity_offset test.\n");
    
    /* nvm read temperature humidity offset */
    res = hdc302x_nvm_read_temperature_humidity_offset(&gs_handle, &offset);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: nvm read temperature humidity offset failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: nvm read temperature humidity offset is 0x%04X.\n", offset);
    
    /* hdc302x_nvm_program_temperature_humidity_offset test */
    hdc302x_interface_debug_print("hdc302x: hdc302x_nvm_program_temperature_humidity_offset test.\n");
    
    /* program temperature humidity offset */
    res = hdc302x_nvm_program_temperature_humidity_offset(&gs_handle, offset);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: nvm program temperature humidity offset failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: check nvm program temperature humidity offset %s.\n", (res == 0) ? "ok" : "error");
    
    /* hdc302x_nvm_read_config test */
    hdc302x_interface_debug_print("hdc302x: hdc302x_nvm_read_config test.\n");
    
    /* nvm read config */
    res = hdc302x_nvm_read_config(&gs_handle, &config);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: nvm read config failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: nvm read config is 0x%04X.\n", config);
    
    /* hdc302x_nvm_program_config test */
    hdc302x_interface_debug_print("hdc302x: hdc302x_nvm_program_config test.\n");
    
    /* nvm program config */
    res = hdc302x_nvm_program_config(&gs_handle, config);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: nvm program config failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: check nvm program config %s.\n", (res == 0) ? "ok" : "error");
    
    /* hdc302x_soft_reset test */
    hdc302x_interface_debug_print("hdc302x: hdc302x_soft_reset test.\n");
    
    /* soft reset */
    res = hdc302x_soft_reset(&gs_handle);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: soft reset failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: check soft reset %s.\n", (res == 0) ? "ok" : "error");
    
    /* hdc302x_nvm_program_alert_threshold test */
    hdc302x_interface_debug_print("hdc302x: hdc302x_nvm_program_alert_threshold test.\n");
    
    /* nvm program alert threshold */
    res = hdc302x_nvm_program_alert_threshold(&gs_handle);
    if (res != 0)
    {
        hdc302x_interface_debug_print("hdc302x: nvm program alert threshold failed.\n");
        (void)hdc302x_deinit(&gs_handle);
        
        return 1;
    }
    hdc302x_interface_debug_print("hdc302x: check nvm program alert threshold %s.\n", (res == 0) ? "ok" : "error");
    
    /* finish register test */
    hdc302x_interface_debug_print("hdc302x: finish register test.\n");
    (void)hdc302x_deinit(&gs_handle);
    
    return 0;
}
