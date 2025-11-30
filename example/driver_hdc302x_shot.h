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
 * @file      driver_hdc302x_shot.h
 * @brief     driver hdc302x shot header file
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

#ifndef DRIVER_HDC302X_SHOT_H
#define DRIVER_HDC302X_SHOT_H

#include "driver_hdc302x_interface.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
 * @addtogroup hdc302x_example_driver
 * @{
 */

/**
 * @brief hdc302x shot example default definition
 */
#define HDC302X_SHOT_DEFAULT_LOW_POWER_MODE        HDC302X_LOW_POWER_MODE_0        /**< 12.5 ms */
#define HDC302X_SHOT_DEFAULT_HEATER                0                               /**< disable heater */
#define HDC302X_SHOT_DEFAULT_HEATER_POWER          0x03FF                          /**< half power */

/**
 * @brief     shot example init
 * @param[in] addr iic device address
 * @return    status code
 *            - 0 success
 *            - 1 init failed
 * @note      none
 */
uint8_t hdc302x_shot_init(hdc302x_address_t addr);

/**
 * @brief  shot example deinit
 * @return status code
 *         - 0 success
 *         - 1 deinit failed
 * @note   none
 */
uint8_t hdc302x_shot_deinit(void);

/**
 * @brief      shot example read
 * @param[out] *temperature pointer to a converted temperature buffer
 * @param[out] *humidity pointer to a converted humidity buffer
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 * @note       none
 */
uint8_t hdc302x_shot_read(float *temperature, float *humidity);

/**
 * @brief  shot example soft reset
 * @return status code
 *         - 0 success
 *         - 1 soft reset failed
 * @note   none
 */
uint8_t hdc302x_shot_soft_reset(void);

/**
 * @brief      shot example get nist id
 * @param[out] *id pointer to an id buffer
 * @return     status code
 *             - 0 success
 *             - 1 get nist id failed
 * @note       none
 */
uint8_t hdc302x_shot_get_nist_id(uint8_t id[6]);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif
