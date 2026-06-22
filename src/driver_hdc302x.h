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
 * @file      driver_hdc302x.h
 * @brief     driver hdc302x header file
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

#ifndef DRIVER_HDC302X_H
#define DRIVER_HDC302X_H

#include <stdio.h>
#include <stdint.h>
#include <string.h>

#ifdef __cplusplus
extern "C"{
#endif

/**
 * @defgroup hdc302x_driver hdc302x driver function
 * @brief    hdc302x driver modules
 * @{
 */

/**
 * @addtogroup hdc302x_base_driver
 * @{
 */

/**
 * @brief hdc302x address enumeration definition
 */
typedef enum
{
    HDC302X_ADDRESS_00 = (0x44 << 1),        /**< addr - addr1  gnd - gnd */
    HDC302X_ADDRESS_01 = (0x46 << 1),        /**< addr - addr1  gnd - vdd */
    HDC302X_ADDRESS_10 = (0x45 << 1),        /**< addr - addr1  vdd - gnd */
    HDC302X_ADDRESS_11 = (0x47 << 1),        /**< addr - addr1  vdd - vdd */
} hdc302x_address_t;

/**
 * @brief hdc302x low power mode enumeration definition
 */
typedef enum
{
    HDC302X_LOW_POWER_MODE_0 = 0,        /**< 12.5 ms */
    HDC302X_LOW_POWER_MODE_1 = 1,        /**< 7.5 ms */
    HDC302X_LOW_POWER_MODE_2 = 2,        /**< 5.0 ms */
    HDC302X_LOW_POWER_MODE_3 = 3,        /**< 3.7 ms */
} hdc302x_low_power_mode_t;

/**
 * @brief hdc302x auto mode enumeration definition
 */
typedef enum
{
    HDC302X_AUTO_MODE_0P5_HZ = 0,        /**< 0.5hz */
    HDC302X_AUTO_MODE_1_HZ   = 1,        /**< 1hz */
    HDC302X_AUTO_MODE_2_HZ   = 2,        /**< 2hz */
    HDC302X_AUTO_MODE_4_HZ   = 3,        /**< 4hz */
    HDC302X_AUTO_MODE_10_HZ  = 4,        /**< 10hz */
} hdc302x_auto_mode_t;

/**
 * @brief hdc302x status enumeration definition
 */
typedef enum
{
    HDC302X_STATUS_OVERALL_ALERT          = (1 << 15),        /**< 0 = no active alerts, 1 = at least one */
    HDC302X_STATUS_HEATER                 = (1 << 13),        /**< 0 = heater disabled, 1 = heater enabled */
    HDC302X_STATUS_RH_TRACKING_ALERT      = (1 << 11),        /**< 0 = no rh alert, 1 = rh alert */
    HDC302X_STATUS_T_TRACKING_ALERT       = (1 << 10),        /**< 0 = no t alert, 1 = t alert */
    HDC302X_STATUS_RH_HIGH_TRACKING_ALERT = (1 << 9),         /**< 0 = no rh high alert, 1 = rh high alert */
    HDC302X_STATUS_RH_LOW_TRACKING_ALERT  = (1 << 8),         /**< 0 = no rh low alert, 1 = rh low alert */
    HDC302X_STATUS_T_HIGH_TRACKING_ALERT  = (1 << 7),         /**< 0 = no t high alert, 1 = t high alert */
    HDC302X_STATUS_T_LOW_TRACKING_ALERT   = (1 << 6),         /**< 0 = no t low alert, 1 = t low alert */
    HDC302X_STATUS_DEVICE_RESET_DETECTED  = (1 << 4),         /**< 0 = no reset detected since last clearing of status register 
                                                                   1 = device reset detected */
    HDC302X_STATUS_CHECKSUM_VERIFY        = (1 << 0),         /**< 0 = pass 1 = fail */
} hdc302x_status_t;

/**
 * @brief hdc302x handle structure definition
 */
typedef struct hdc302x_handle_s
{
    uint8_t (*iic_init)(void);                                                                     /**< point to an iic_init function address */
    uint8_t (*iic_deinit)(void);                                                                   /**< point to an iic_deinit function address */
    uint8_t (*iic_read_address16)(uint8_t addr, uint16_t reg, uint8_t *buf, uint16_t len);         /**< point to an iic_read_address16 function address */
    uint8_t (*iic_write_address16)(uint8_t addr, uint16_t reg, uint8_t *buf, uint16_t len);        /**< point to an iic_write_address16 function address */
    void (*receive_callback)(uint16_t type);                                                       /**< point to a receive_callback function address */
    void (*delay_ms)(uint32_t ms);                                                                 /**< point to a delay_ms function address */
    void (*debug_print)(const char *const fmt, ...);                                               /**< point to a debug_print function address */
    uint8_t iic_addr;                                                                              /**< iic device address */
    uint8_t inited;                                                                                /**< inited flag */
    uint8_t low_power_mode;                                                                        /**< low power mode */
    uint8_t auto_mode;                                                                             /**< auto mode */
    uint8_t mode;                                                                                  /**< mode */
} hdc302x_handle_t;

/**
 * @brief hdc302x information structure definition
 */
typedef struct hdc302x_info_s
{
    char chip_name[32];                /**< chip name */
    char manufacturer_name[32];        /**< manufacturer name */
    char interface[8];                 /**< chip interface name */
    float supply_voltage_min_v;        /**< chip min supply voltage */
    float supply_voltage_max_v;        /**< chip max supply voltage */
    float max_current_ma;              /**< chip max current */
    float temperature_min;             /**< chip min operating temperature */
    float temperature_max;             /**< chip max operating temperature */
    uint32_t driver_version;           /**< driver version */
} hdc302x_info_t;

/**
 * @}
 */

/**
 * @defgroup hdc302x_link_driver hdc302x link driver function
 * @brief    hdc302x link driver modules
 * @ingroup  hdc302x_driver
 * @{
 */

/**
 * @brief     initialize hdc302x_handle_t structure
 * @param[in] HANDLE pointer to a hdc302x handle structure
 * @param[in] STRUCTURE hdc302x_handle_t
 * @note      none
 */
#define DRIVER_HDC302X_LINK_INIT(HANDLE, STRUCTURE)                  memset(HANDLE, 0, sizeof(STRUCTURE))

/**
 * @brief     link iic_init function
 * @param[in] HANDLE pointer to a hdc302x handle structure
 * @param[in] FUC pointer to an iic_init function address
 * @note      none
 */
#define DRIVER_HDC302X_LINK_IIC_INIT(HANDLE, FUC)                   (HANDLE)->iic_init = FUC

/**
 * @brief     link iic_deinit function
 * @param[in] HANDLE pointer to a hdc302x handle structure
 * @param[in] FUC pointer to an iic_deinit function address
 * @note      none
 */
#define DRIVER_HDC302X_LINK_IIC_DEINIT(HANDLE, FUC)                 (HANDLE)->iic_deinit = FUC

/**
 * @brief     link iic_read_address16 function
 * @param[in] HANDLE pointer to a hdc302x handle structure
 * @param[in] FUC pointer to an iic_read_address16 function address
 * @note      none
 */
#define DRIVER_HDC302X_LINK_IIC_READ_ADDRESS16(HANDLE, FUC)         (HANDLE)->iic_read_address16 = FUC

/**
 * @brief     link iic_write_address16 function
 * @param[in] HANDLE pointer to a hdc302x handle structure
 * @param[in] FUC pointer to an iic_write_address16 function address
 * @note      none
 */
#define DRIVER_HDC302X_LINK_IIC_WRITE_ADDRESS16(HANDLE, FUC)        (HANDLE)->iic_write_address16 = FUC

/**
 * @brief     link delay_ms function
 * @param[in] HANDLE pointer to a hdc302x handle structure
 * @param[in] FUC pointer to a delay_ms function address
 * @note      none
 */
#define DRIVER_HDC302X_LINK_DELAY_MS(HANDLE, FUC)                   (HANDLE)->delay_ms = FUC

/**
 * @brief     link debug_print function
 * @param[in] HANDLE pointer to a hdc302x handle structure
 * @param[in] FUC pointer to a debug_print function address
 * @note      none
 */
#define DRIVER_HDC302X_LINK_DEBUG_PRINT(HANDLE, FUC)                (HANDLE)->debug_print = FUC

/**
 * @brief     link receive_callback function
 * @param[in] HANDLE pointer to a hdc302x handle structure
 * @param[in] FUC pointer to a receive_callback function address
 * @note      none
 */
#define DRIVER_HDC302X_LINK_RECEIVE_CALLBACK(HANDLE, FUC)           (HANDLE)->receive_callback = FUC

/**
 * @}
 */

/**
 * @defgroup hdc302x_base_driver hdc302x base driver function
 * @brief    hdc302x base driver modules
 * @ingroup  hdc302x_driver
 * @{
 */

/**
 * @brief      get chip's information
 * @param[out] *info pointer to a hdc302x info structure
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL
 * @note       none
 */
uint8_t hdc302x_info(hdc302x_info_t *info);

/**
 * @brief     set the iic address
 * @param[in] *handle pointer to a hdc302x handle structure
 * @param[in] addr chip iic address
 * @return    status code
 *            - 0 success
 *            - 1 set addr failed
 *            - 2 handle is NULL
 * @note      none
 */
uint8_t hdc302x_set_addr(hdc302x_handle_t *handle, hdc302x_address_t addr);

/**
 * @brief      get the iic address
 * @param[in]  *handle pointer to a hdc302x handle structure
 * @param[out] *addr pointer to a chip iic address buffer
 * @return      status code
 *              - 0 success
 *              - 1 get addr failed
 *              - 2 handle is NULL
 * @note        none
 */
uint8_t hdc302x_get_addr(hdc302x_handle_t *handle, hdc302x_address_t *addr);

/**
 * @brief     irq handler
 * @param[in] *handle pointer to a hdc302x handle structure
 * @return    status code
 *            - 0 success
 *            - 1 run failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 crc check error
 * @note      none
 */
uint8_t hdc302x_irq_handler(hdc302x_handle_t *handle);

/**
 * @brief     initialize the chip
 * @param[in] *handle pointer to a hdc302x handle structure
 * @return    status code
 *            - 0 success
 *            - 1 iic initialization failed
 *            - 2 handle is NULL
 *            - 3 linked functions is NULL
 *            - 4 id is invalid
 *            - 5 soft reset failed
 * @note      none
 */
uint8_t hdc302x_init(hdc302x_handle_t *handle);

/**
 * @brief     close the chip
 * @param[in] *handle pointer to a hdc302x handle structure
 * @return    status code
 *            - 0 success
 *            - 1 iic deinit failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 soft reset failed
 * @note      none
 */
uint8_t hdc302x_deinit(hdc302x_handle_t *handle);

/**
 * @brief     set low power mode
 * @param[in] *handle pointer to a hdc302x handle structure
 * @param[in] mode low power mode
 * @return    status code
 *            - 0 success
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t hdc302x_set_low_power_mode(hdc302x_handle_t *handle, hdc302x_low_power_mode_t mode);

/**
 * @brief      get low power mode
 * @param[in]  *handle pointer to a hdc302x handle structure
 * @param[out] *mode pointer to a low power mode buffer
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t hdc302x_get_low_power_mode(hdc302x_handle_t *handle, hdc302x_low_power_mode_t *mode);

/**
 * @brief     set auto mode
 * @param[in] *handle pointer to a hdc302x handle structure
 * @param[in] mode auto mode
 * @return    status code
 *            - 0 success
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t hdc302x_set_auto_mode(hdc302x_handle_t *handle, hdc302x_auto_mode_t mode);

/**
 * @brief      get auto mode
 * @param[in]  *handle pointer to a hdc302x handle structure
 * @param[out] *mode pointer to an auto mode buffer
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t hdc302x_get_auto_mode(hdc302x_handle_t *handle, hdc302x_auto_mode_t *mode);

/**
 * @brief     soft reset
 * @param[in] *handle pointer to a hdc302x handle structure
 * @return    status code
 *            - 0 success
 *            - 1 soft reset failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t hdc302x_soft_reset(hdc302x_handle_t *handle);

/**
 * @brief      single read
 * @param[in]  *handle pointer to a hdc302x handle structure
 * @param[out] *temperature_raw pointer to a raw temperature buffer
 * @param[out] *temperature_s pointer to a converted temperature buffer
 * @param[out] *humidity_raw pointer to a raw humidity buffer
 * @param[out] *humidity_s pointer to a converted humidity buffer
 * @return     status code
 *             - 0 success
 *             - 1 single read failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 continuous mode can't use this function
 *             - 5 low power mode is invalid
 *             - 6 crc check error
 * @note      none
 */
uint8_t hdc302x_single_read(hdc302x_handle_t *handle, uint16_t *temperature_raw, float *temperature_s,
                            uint16_t *humidity_raw, float *humidity_s);

/**
 * @brief     start continuous read
 * @param[in] *handle pointer to a hdc302x handle structure
 * @return    status code
 *            - 0 success
 *            - 1 start continuous read failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 low power mode is invalid
 *            - 5 auto mode is invalid
 * @note      none
 */
uint8_t hdc302x_start_continuous_read(hdc302x_handle_t *handle);

/**
 * @brief     stop continuous read
 * @param[in] *handle pointer to a hdc302x handle structure
 * @return    status code
 *            - 0 success
 *            - 1 stop continuous read failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t hdc302x_stop_continuous_read(hdc302x_handle_t *handle);

/**
 * @brief      continuous read
 * @param[in]  *handle pointer to a hdc302x handle structure
 * @param[out] *temperature_raw pointer to a raw temperature buffer
 * @param[out] *temperature_s pointer to a converted temperature buffer
 * @param[out] *humidity_raw pointer to a raw humidity buffer
 * @param[out] *humidity_s pointer to a converted humidity buffer
 * @return     status code
 *             - 0 success
 *             - 1 continuous read failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 current is not continuous mod
 *             - 5 crc check error
 * @note      none
 */
uint8_t hdc302x_continuous_read(hdc302x_handle_t *handle, uint16_t *temperature_raw, float *temperature_s,
                                uint16_t *humidity_raw, float *humidity_s);

/**
 * @brief      continuous read humidity
 * @param[in]  *handle pointer to a hdc302x handle structure
 * @param[out] *humidity_raw pointer to a raw humidity buffer
 * @param[out] *humidity_s pointer to a converted humidity buffer
 * @return     status code
 *             - 0 success
 *             - 1 continuous read humidity failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 current is not continuous mod
 *             - 5 crc check error
 * @note      none
 */
uint8_t hdc302x_continuous_read_humidity(hdc302x_handle_t *handle, uint16_t *humidity_raw, float *humidity_s);

/**
 * @brief      read temperature min
 * @param[in]  *handle pointer to a hdc302x handle structure
 * @param[out] *temperature_raw pointer to a raw temperature buffer
 * @param[out] *temperature_s pointer to a converted temperature buffer
 * @return     status code
 *             - 0 success
 *             - 1 read temperature min failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 current is not continuous mod
 *             - 5 crc check error
 * @note      none
 */
uint8_t hdc302x_read_temperature_min(hdc302x_handle_t *handle, uint16_t *temperature_raw, float *temperature_s);

/**
 * @brief      read temperature max
 * @param[in]  *handle pointer to a hdc302x handle structure
 * @param[out] *temperature_raw pointer to a raw temperature buffer
 * @param[out] *temperature_s pointer to a converted temperature buffer
 * @return     status code
 *             - 0 success
 *             - 1 read temperature max failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 current is not continuous mod
 *             - 5 crc check error
 * @note      none
 */
uint8_t hdc302x_read_temperature_max(hdc302x_handle_t *handle, uint16_t *temperature_raw, float *temperature_s);

/**
 * @brief      read humidity min
 * @param[in]  *handle pointer to a hdc302x handle structure
 * @param[out] *humidity_raw pointer to a raw humidity buffer
 * @param[out] *humidity_s pointer to a converted humidity buffer
 * @return     status code
 *             - 0 success
 *             - 1 read humidity min failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 current is not continuous mod
 *             - 5 crc check error
 * @note      none
 */
uint8_t hdc302x_read_humidity_min(hdc302x_handle_t *handle, uint16_t *humidity_raw, float *humidity_s);

/**
 * @brief      read humidity max
 * @param[in]  *handle pointer to a hdc302x handle structure
 * @param[out] *humidity_raw pointer to a raw humidity buffer
 * @param[out] *humidity_s pointer to a converted humidity buffer
 * @return     status code
 *             - 0 success
 *             - 1 read humidity max failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 current is not continuous mod
 *             - 5 crc check error
 * @note      none
 */
uint8_t hdc302x_read_humidity_max(hdc302x_handle_t *handle, uint16_t *humidity_raw, float *humidity_s);

/**
 * @brief     write set low alert
 * @param[in] *handle pointer to a hdc302x handle structure
 * @param[in] threshold alert threshold
 * @return    status code
 *            - 0 success
 *            - 1 write set low alert failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t hdc302x_write_set_low_alert(hdc302x_handle_t *handle, uint16_t threshold);

/**
 * @brief     write clear low alert
 * @param[in] *handle pointer to a hdc302x handle structure
 * @param[in] threshold alert threshold
 * @return    status code
 *            - 0 success
 *            - 1 write clear low alert failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t hdc302x_write_clear_low_alert(hdc302x_handle_t *handle, uint16_t threshold);

/**
 * @brief     write set high alert
 * @param[in] *handle pointer to a hdc302x handle structure
 * @param[in] threshold alert threshold
 * @return    status code
 *            - 0 success
 *            - 1 write set high alert failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t hdc302x_write_set_high_alert(hdc302x_handle_t *handle, uint16_t threshold);

/**
 * @brief     write clear high alert
 * @param[in] *handle pointer to a hdc302x handle structure
 * @param[in] threshold alert threshold
 * @return    status code
 *            - 0 success
 *            - 1 write clear high alert failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t hdc302x_write_clear_high_alert(hdc302x_handle_t *handle, uint16_t threshold);

/**
 * @brief      read set low alert
 * @param[in]  *handle pointer to a hdc302x handle structure
 * @param[out] *threshold pointer to an alert threshold buffer
 * @return     status code
 *             - 0 success
 *             - 1 read set low alert failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 crc check error
 * @note       none
 */
uint8_t hdc302x_read_set_low_alert(hdc302x_handle_t *handle, uint16_t *threshold);

/**
 * @brief      read set high alert
 * @param[in]  *handle pointer to a hdc302x handle structure
 * @param[out] *threshold pointer to an alert threshold buffer
 * @return     status code
 *             - 0 success
 *             - 1 read set high alert failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 crc check error
 * @note       none
 */
uint8_t hdc302x_read_set_high_alert(hdc302x_handle_t *handle, uint16_t *threshold);

/**
 * @brief      read clear low alert
 * @param[in]  *handle pointer to a hdc302x handle structure
 * @param[out] *threshold pointer to an alert threshold buffer
 * @return     status code
 *             - 0 success
 *             - 1 read clear low alert failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 crc check error
 * @note       none
 */
uint8_t hdc302x_read_clear_low_alert(hdc302x_handle_t *handle, uint16_t *threshold);

/**
 * @brief      read clear high alert
 * @param[in]  *handle pointer to a hdc302x handle structure
 * @param[out] *threshold pointer to an alert threshold buffer
 * @return     status code
 *             - 0 success
 *             - 1 read clear high alert failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 crc check error
 * @note       none
 */
uint8_t hdc302x_read_clear_high_alert(hdc302x_handle_t *handle, uint16_t *threshold);

/**
 * @brief     enable heater
 * @param[in] *handle pointer to a hdc302x handle structure
 * @return    status code
 *            - 0 success
 *            - 1 enable heater failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t hdc302x_enable_heater(hdc302x_handle_t *handle);

/**
 * @brief     disable heater
 * @param[in] *handle pointer to a hdc302x handle structure
 * @return    status code
 *            - 0 success
 *            - 1 disable heater failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t hdc302x_disable_heater(hdc302x_handle_t *handle);

/**
 * @brief     set heater power
 * @param[in] *handle pointer to a hdc302x handle structure
 * @param[in] power heater power
 * @return    status code
 *            - 0 success
 *            - 1 set heater power failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 power > 0x3FFF
 * @note      power(hex)    resistor(ohms)
 *                1             1875.7
 *                2             1379.3
 *                4             1361.7
 *                8             674.5
 *                F             292.4
 *               10             692.0
 *               20             692.0
 *               40             472.8
 *               80             475.3
 *               F0             145.2
 *               100            478.0
 *               200            477.6
 *               400            281.6
 *               800            281.6
 *               F00            93.2
 *               1000           283.7
 *               3000           284.6
 *               3FFF           40.3
 */
uint8_t hdc302x_set_heater_power(hdc302x_handle_t *handle, uint16_t power);

/**
 * @brief      get heater power
 * @param[in]  *handle pointer to a hdc302x handle structure
 * @param[out] *power pointer to a power buffer
 * @return     status code
 *             - 0 success
 *             - 1 get heater power failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 crc check error
 * @note       none
 */
uint8_t hdc302x_get_heater_power(hdc302x_handle_t *handle, uint16_t *power);

/**
 * @brief      get nist id
 * @param[in]  *handle pointer to a hdc302x handle structure
 * @param[out] *id pointer to an id buffer
 * @return     status code
 *             - 0 success
 *             - 1 get nist id failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 crc check error
 * @note       none
 */
uint8_t hdc302x_get_nist_id(hdc302x_handle_t *handle, uint8_t id[6]);

/**
 * @brief      get status
 * @param[in]  *handle pointer to a hdc302x handle structure
 * @param[out] *status pointer to a status buffer
 * @return     status code
 *             - 0 success
 *             - 1 get status failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 crc check error
 * @note       none
 */
uint8_t hdc302x_get_status(hdc302x_handle_t *handle, uint16_t *status);

/**
 * @brief     clear status
 * @param[in] *handle pointer to a hdc302x handle structure
 * @return    status code
 *            - 0 success
 *            - 1 clear status failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t hdc302x_clear_status(hdc302x_handle_t *handle);

/**
 * @brief     nvm program alert threshold
 * @param[in] *handle pointer to a hdc302x handle structure
 * @return    status code
 *            - 0 success
 *            - 1 nvm program alert threshold failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t hdc302x_nvm_program_alert_threshold(hdc302x_handle_t *handle);

/**
 * @brief     nvm program temperature humidity offset
 * @param[in] *handle pointer to a hdc302x handle structure
 * @param[in] offset set offset
 * @return    status code
 *            - 0 success
 *            - 1 nvm program temperature humidity offset failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t hdc302x_nvm_program_temperature_humidity_offset(hdc302x_handle_t *handle, uint16_t offset);

/**
 * @brief      nvm read temperature humidity offset
 * @param[in]  *handle pointer to a hdc302x handle structure
 * @param[out] *offset pointer to an offset buffer
 * @return     status code
 *             - 0 success
 *             - 1 nvm read temperature humidity offset failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 crc check error
 * @note       none
 */
uint8_t hdc302x_nvm_read_temperature_humidity_offset(hdc302x_handle_t *handle, uint16_t *offset);

/**
 * @brief     nvm program config
 * @param[in] *handle pointer to a hdc302x handle structure
 * @param[in] config nvm config
 * @return    status code
 *            - 0 success
 *            - 1 nvm program config failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t hdc302x_nvm_program_config(hdc302x_handle_t *handle, uint16_t config);

/**
 * @brief      nvm read config
 * @param[in]  *handle pointer to a hdc302x handle structure
 * @param[out] *config pointer to a config buffer
 * @return     status code
 *             - 0 success
 *             - 1 nvm read config failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 crc check error
 * @note       none
 */
uint8_t hdc302x_nvm_read_config(hdc302x_handle_t *handle, uint16_t *config);

/**
 * @brief      convert the alert threshold to the register raw data
 * @param[in]  *handle pointer to a hdc302x handle structure
 * @param[in]  temperature_deg temperature degree celsius
 * @param[in]  humidity_percentage humidity percentage
 * @param[out] *reg pointer to a register raw buffer
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t hdc302x_alert_threshold_convert_to_register(hdc302x_handle_t *handle, float temperature_deg, 
                                                    float humidity_percentage, uint16_t *reg);

/**
 * @brief      convert the alert threshold to the real data
 * @param[in]  *handle pointer to a hdc302x handle structure
 * @param[in]  reg register raw data
 * @param[out] *temperature_deg pointer to a temperature degree celsius buffer
 * @param[out] *humidity_percentage pointer to a humidity percentage buffer
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t hdc302x_alert_threshold_convert_to_data(hdc302x_handle_t *handle, uint16_t reg,
                                                float *temperature_deg, float *humidity_percentage);

/**
 * @brief      convert the offset to the register raw data
 * @param[in]  *handle pointer to a hdc302x handle structure
 * @param[in]  temperature_symbol temperature symbol, 1 is positive, 0 is negative
 * @param[in]  temperature_deg temperature degree celsius
 * @param[in]  humidity_symbol humidity symbol, 1 is positive, 0 is negative
 * @param[in]  humidity_percentage humidity percentage
 * @param[out] *reg pointer to a register raw buffer
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t hdc302x_offset_convert_to_register(hdc302x_handle_t *handle, uint8_t temperature_symbol, float temperature_deg,
                                           uint8_t humidity_symbol, float humidity_percentage, uint16_t *reg);

/**
 * @brief      convert the offset to the real data
 * @param[in]  *handle pointer to a hdc302x handle structure
 * @param[in]  reg register raw data
 * @param[out] *temperature_symbol pointer to a temperature symbol buffer
 * @param[out] *temperature_deg pointer to a temperature degree celsius buffer
 * @param[out] *humidity_symbol pointer to a humidity symbol buffer
 * @param[out] *humidity_percentage pointer to a humidity percentage buffer
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t hdc302x_offset_convert_to_data(hdc302x_handle_t *handle, uint16_t reg,
                                       uint8_t *temperature_symbol, float *temperature_deg,
                                       uint8_t *humidity_symbol, float *humidity_percentage);

/**
 * @}
 */

/**
 * @defgroup hdc302x_extend_driver hdc302x extend driver function
 * @brief    hdc302x extend driver modules
 * @ingroup  hdc302x_driver
 * @{
 */

/**
 * @brief     set the chip register
 * @param[in] *handle pointer to a hdc302x handle structure
 * @param[in] command input command
 * @param[in] *buf pointer to a data buffer
 * @param[in] len data buffer length
 * @return    status code
 *            - 0 success
 *            - 1 write failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t hdc302x_set_reg(hdc302x_handle_t *handle, uint16_t command, uint8_t *buf, uint16_t len);

/**
 * @brief      get the chip register
 * @param[in]  *handle pointer to a hdc302x handle structure
 * @param[in]  command input command
 * @param[out] *buf pointer to a data buffer
 * @param[in]  len data buffer length
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t hdc302x_get_reg(hdc302x_handle_t *handle, uint16_t command, uint8_t *buf, uint16_t len);

/**
 * @}
 */

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif
