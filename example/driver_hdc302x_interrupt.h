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
 * @file      driver_hdc302x_interrupt.h
 * @brief     driver hdc302x interrupt header file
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

#ifndef DRIVER_HDC302X_INTERRUPT_H
#define DRIVER_HDC302X_INTERRUPT_H

#include "driver_hdc302x_interface.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
 * @addtogroup hdc302x_example_driver
 * @{
 */

/**
 * @brief hdc302x interrupt example default definition
 */
#define HDC302X_INTERRUPT_DEFAULT_LOW_POWER_MODE        HDC302X_LOW_POWER_MODE_0        /**< 12.5 ms */
#define HDC302X_INTERRUPT_DEFAULT_AUTO_MODE             HDC302X_AUTO_MODE_10_HZ         /**< 10hz */
#define HDC302X_INTERRUPT_DEFAULT_HEATER                0                               /**< disable heater */
#define HDC302X_INTERRUPT_DEFAULT_HEATER_POWER          0x03FF                          /**< half power */

/**
 * @brief  interrupt test irq
 * @return status code
 *         - 0 success
 *         - 1 run failed
 * @note   none
 */
uint8_t hdc302x_interrupt_irq_handler(void);

/**
 * @brief     interrupt example init
 * @param[in] addr iic device address
 * @param[in] temperature_low_deg low threshold in degree celsius
 * @param[in] temperature_high_deg high threshold in degree celsius
 * @param[in] humidity_low_percentage low threshold in percentage
 * @param[in] humidity_high_percentage high threshold in percentage
 * @param[in] *callback pointer to a callback function address
 * @return    status code
 *            - 0 success
 *            - 1 init failed
 * @note      none
 */
uint8_t hdc302x_interrupt_init(hdc302x_address_t addr,
                               float temperature_low_deg, float temperature_high_deg,
                               float humidity_low_percentage, float humidity_high_percentage,
                               void (*callback)(uint16_t type));

/**
 * @brief  interrupt example deinit
 * @return status code
 *         - 0 success
 *         - 1 deinit failed
 * @note   none
 */
uint8_t hdc302x_interrupt_deinit(void);

/**
 * @brief      interrupt example read
 * @param[out] *temperature pointer to a converted temperature buffer
 * @param[out] *humidity pointer to a converted humidity buffer
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 * @note       none
 */
uint8_t hdc302x_interrupt_read(float *temperature, float *humidity);

/**
 * @brief      interrupt example read humidity min
 * @param[out] *humidity pointer to a converted humidity buffer
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 * @note       none
 */
uint8_t hdc302x_interrupt_read_humidity_min(float *humidity);

/**
 * @brief      interrupt example read humidity max
 * @param[out] *humidity pointer to a converted humidity buffer
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 * @note       none
 */
uint8_t hdc302x_interrupt_read_humidity_max(float *humidity);

/**
 * @brief      interrupt example read temperature min
 * @param[out] *temperature pointer to a converted temperature buffer
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 * @note       none
 */
uint8_t hdc302x_interrupt_read_temperature_min(float *temperature);

/**
 * @brief      interrupt example read temperature max
 * @param[out] *temperature pointer to a converted temperature buffer
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 * @note       none
 */
uint8_t hdc302x_interrupt_read_temperature_max(float *temperature);

/**
 * @brief  interrupt example soft reset
 * @return status code
 *         - 0 success
 *         - 1 soft reset failed
 * @note   none
 */
uint8_t hdc302x_interrupt_soft_reset(void);

/**
 * @brief      interrupt example get nist id
 * @param[out] *id pointer to an id buffer
 * @return     status code
 *             - 0 success
 *             - 1 get nist id failed
 * @note       none
 */
uint8_t hdc302x_interrupt_get_nist_id(uint8_t id[6]);

/**
 * @brief  interrupt example clear status
 * @return status code
 *         - 0 success
 *         - 1 clear status failed
 * @note   none
 */
uint8_t hdc302x_interrupt_clear_status(void);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif
