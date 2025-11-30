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
 * @file      driver_hdc302x.c
 * @brief     driver hdc302x source file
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

#include "driver_hdc302x.h"

/**
 * @brief chip information definition
 */
#define CHIP_NAME                 "Texas Instruments HDC302X"        /**< chip name */
#define MANUFACTURER_NAME         "Texas Instruments"                /**< manufacturer name */
#define SUPPLY_VOLTAGE_MIN        1.62f                              /**< chip min supply voltage */
#define SUPPLY_VOLTAGE_MAX        5.5f                               /**< chip max supply voltage */
#define MAX_CURRENT               0.17f                              /**< chip max current */
#define TEMPERATURE_MIN           -40.0f                             /**< chip min operating temperature */
#define TEMPERATURE_MAX           125.0f                             /**< chip max operating temperature */
#define DRIVER_VERSION            1000                               /**< driver version */

/**
 * @brief chip command definition
 */
#define HDC302X_COMMAND_SINGLE_MEASUREMENT_LPM0                 0x2400U       /**< single measurement lpm0 command */
#define HDC302X_COMMAND_SINGLE_MEASUREMENT_LPM1                 0x240BU       /**< single measurement lpm1 command */
#define HDC302X_COMMAND_SINGLE_MEASUREMENT_LPM2                 0x2416U       /**< single measurement lpm2 command */
#define HDC302X_COMMAND_SINGLE_MEASUREMENT_LPM3                 0x24FFU       /**< single measurement lpm3 command */
#define HDC302X_COMMAND_AUTO_MEASUREMENT_0P5_SECOND_LPM0        0x2032U       /**< auto measurement 0.5 second lpm0 command */
#define HDC302X_COMMAND_AUTO_MEASUREMENT_0P5_SECOND_LPM1        0x2024U       /**< auto measurement 0.5 second lpm1 command */
#define HDC302X_COMMAND_AUTO_MEASUREMENT_0P5_SECOND_LPM2        0x202FU       /**< auto measurement 0.5 second lpm2 command */
#define HDC302X_COMMAND_AUTO_MEASUREMENT_0P5_SECOND_LPM3        0x20FFU       /**< auto measurement 0.5 second lpm3 command */
#define HDC302X_COMMAND_AUTO_MEASUREMENT_1_SECOND_LPM0          0x2130U       /**< auto measurement 1 second lpm0 command */
#define HDC302X_COMMAND_AUTO_MEASUREMENT_1_SECOND_LPM1          0x2126U       /**< auto measurement 1 second lpm1 command */
#define HDC302X_COMMAND_AUTO_MEASUREMENT_1_SECOND_LPM2          0x212DU       /**< auto measurement 1 second lpm2 command */
#define HDC302X_COMMAND_AUTO_MEASUREMENT_1_SECOND_LPM3          0x21FFU       /**< auto measurement 1 second lpm3 command */
#define HDC302X_COMMAND_AUTO_MEASUREMENT_2_SECOND_LPM0          0x2236U       /**< auto measurement 2 second lpm0 command */
#define HDC302X_COMMAND_AUTO_MEASUREMENT_2_SECOND_LPM1          0x2220U       /**< auto measurement 2 second lpm1 command */
#define HDC302X_COMMAND_AUTO_MEASUREMENT_2_SECOND_LPM2          0x222BU       /**< auto measurement 2 second lpm2 command */
#define HDC302X_COMMAND_AUTO_MEASUREMENT_2_SECOND_LPM3          0x22FFU       /**< auto measurement 2 second lpm3 command */
#define HDC302X_COMMAND_AUTO_MEASUREMENT_4_SECOND_LPM0          0x2334U       /**< auto measurement 4 second lpm0 command */
#define HDC302X_COMMAND_AUTO_MEASUREMENT_4_SECOND_LPM1          0x2322U       /**< auto measurement 4 second lpm1 command */
#define HDC302X_COMMAND_AUTO_MEASUREMENT_4_SECOND_LPM2          0x2329U       /**< auto measurement 4 second lpm2 command */
#define HDC302X_COMMAND_AUTO_MEASUREMENT_4_SECOND_LPM3          0x23FFU       /**< auto measurement 4 second lpm3 command */
#define HDC302X_COMMAND_AUTO_MEASUREMENT_10_SECOND_LPM0         0x2737U       /**< auto measurement 10 second lpm0 command */
#define HDC302X_COMMAND_AUTO_MEASUREMENT_10_SECOND_LPM1         0x2721U       /**< auto measurement 10 second lpm1 command */
#define HDC302X_COMMAND_AUTO_MEASUREMENT_10_SECOND_LPM2         0x272AU       /**< auto measurement 10 second lpm2 command */
#define HDC302X_COMMAND_AUTO_MEASUREMENT_10_SECOND_LPM3         0x27FFU       /**< auto measurement 10 second lpm3 command */
#define HDC302X_COMMAND_EXIT                                    0x3093U       /**< exit command */
#define HDC302X_COMMAND_AUTO_MEASUREMENT_READ_T_RH              0xE000U       /**< auto measurement read T&&RH command */
#define HDC302X_COMMAND_AUTO_MEASUREMENT_READ_RH                0xE001U       /**< auto measurement read RH command */
#define HDC302X_COMMAND_AUTO_MEASUREMENT_READ_MIN_T             0xE002U       /**< auto measurement read min T command */
#define HDC302X_COMMAND_AUTO_MEASUREMENT_READ_MAX_T             0xE003U       /**< auto measurement read max T command */
#define HDC302X_COMMAND_AUTO_MEASUREMENT_READ_MIN_RH            0xE004U       /**< auto measurement read min RH command */
#define HDC302X_COMMAND_AUTO_MEASUREMENT_READ_MAX_RH            0xE005U       /**< auto measurement read max RH command */
#define HDC302X_COMMAND_WRITE_SET_LOW_ALERT                     0x6100U       /**< write set low alert command */
#define HDC302X_COMMAND_WRITE_SET_HIGH_ALERT                    0x611DU       /**< write set high alert command */
#define HDC302X_COMMAND_WRITE_CLEAR_LOW_ALERT                   0x610BU       /**< write clear low alert command */
#define HDC302X_COMMAND_WRITE_CLEAR_HIGH_ALERT                  0x6116U       /**< write clear high alert command */
#define HDC302X_COMMAND_READ_SET_LOW_ALERT                      0xE102U       /**< read set low alert command */
#define HDC302X_COMMAND_READ_SET_HIGH_ALERT                     0xE11FU       /**< read set high alert command */
#define HDC302X_COMMAND_READ_CLEAR_LOW_ALERT                    0xE109U       /**< read clear low alert command */
#define HDC302X_COMMAND_READ_CLEAR_HIGH_ALERT                   0xE114U       /**< read clear high alert command */
#define HDC302X_COMMAND_HEATER_ENABLE                           0x306DU       /**< heater enable command */
#define HDC302X_COMMAND_HEATER_DISABLE                          0x3066U       /**< heater disable command */
#define HDC302X_COMMAND_HEATER_CONFIG                           0x306EU       /**< heater config command */
#define HDC302X_COMMAND_READ_STATUS                             0xF32DU       /**< read status command */
#define HDC302X_COMMAND_CLEAR_STATUS                            0x3041U       /**< clear status command */
#define HDC302X_COMMAND_SOFT_RESET                              0x30A2U       /**< soft reset command */
#define HDC302X_COMMAND_READ_NIST_ID_BYTE5_BYTE4                0x3683U       /**< read nist id byte5 byte4 command */
#define HDC302X_COMMAND_READ_NIST_ID_BYTE3_BYTE2                0x3684U       /**< read nist id byte3 byte2 command */
#define HDC302X_COMMAND_READ_NIST_ID_BYTE1_BYTE0                0x3685U       /**< read nist id byte1 byte0 command */
#define HDC302X_COMMAND_READ_ID                                 0x3781U       /**< read id command */
#define HDC302X_COMMAND_PROGRAM_ALERT_THRESHOLD                 0x6155U       /**< program alert threshold command */
#define HDC302X_COMMAND_PROGRAM_READ_OFFSET                     0xA004U       /**< program read offset command */
#define HDC302X_COMMAND_PROGRAM_READ_EEPROM_CONFIG              0x61BBU       /**< program read eeprom config command */

/**
 * @brief      read bytes
 * @param[in]  *handle pointer to a hdc302x handle structure
 * @param[in]  command input command
 * @param[out] *buf pointer to a data buffer
 * @param[in]  len data length
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 * @note       none
 */
static uint8_t a_hdc302x_iic_read(hdc302x_handle_t *handle, uint16_t command, uint8_t *buf, uint16_t len)
{
    if (handle->iic_read_address16(handle->iic_addr, command, (uint8_t *)buf, len) != 0)        /* read data */
    {
        return 1;                                                                               /* return error */
    }
    
    return 0;                                                                                   /* success return 0 */
}

/**
 * @brief     write bytes
 * @param[in] *handle pointer to a hdc302x handle structure
 * @param[in] command input command
 * @param[in] *buf pointer to a data buffer
 * @param[in] len data length
 * @return    status code
 *            - 0 success
 *            - 1 write failed
 * @note      none
 */
static uint8_t a_hdc302x_iic_write(hdc302x_handle_t *handle, uint16_t command, uint8_t *buf, uint16_t len)
{
    if (handle->iic_write_address16(handle->iic_addr, command, (uint8_t *)buf, len) != 0)        /* write data */
    {
        return 1;                                                                                /* return error */
    }
    
    return 0;                                                                                    /* success return 0 */
}

/**
 * @brief     calculate the crc
 * @param[in] *data pointer to a data buffer
 * @param[in] len data length
 * @return    crc
 * @note      none
 */
static uint8_t a_hdc302x_crc(uint8_t *data, uint16_t len)
{
    const uint8_t POLYNOMIAL = 0x31;
    uint8_t crc = 0xFF;
    uint16_t i;
    uint16_t j;
  
    for (j = len; j != 0; --j)                                              /* length-- */
    {
        crc ^= *data++;                                                     /* xor */
        for (i = 8; i != 0; --i)                                            /* 8 times */
        {
            crc = (crc & 0x80) ? (crc << 1) ^ POLYNOMIAL : (crc<<1);        /* calculate crc */
        }
    }
  
    return crc;                                                             /* return crc */
}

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
uint8_t hdc302x_set_low_power_mode(hdc302x_handle_t *handle, hdc302x_low_power_mode_t mode)
{
    if (handle == NULL)                            /* check handle */
    {
        return 2;                                  /* return error */
    }
    if (handle->inited != 1)                       /* check handle initialization */
    {
        return 3;                                  /* return error */
    }
    
    handle->low_power_mode = (uint8_t)mode;        /* set low power mode */
    
    return 0;                                      /* success return 0 */
}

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
uint8_t hdc302x_get_low_power_mode(hdc302x_handle_t *handle, hdc302x_low_power_mode_t *mode)
{
    if (handle == NULL)                                                /* check handle */
    {
        return 2;                                                      /* return error */
    }
    if (handle->inited != 1)                                           /* check handle initialization */
    {
        return 3;                                                      /* return error */
    }
    
    *mode = (hdc302x_low_power_mode_t)(handle->low_power_mode);        /* set low power mode */
    
    return 0;                                                          /* success return 0 */
}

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
uint8_t hdc302x_set_auto_mode(hdc302x_handle_t *handle, hdc302x_auto_mode_t mode)
{
    if (handle == NULL)                       /* check handle */
    {
        return 2;                             /* return error */
    }
    if (handle->inited != 1)                  /* check handle initialization */
    {
        return 3;                             /* return error */
    }
    
    handle->auto_mode = (uint8_t)mode;        /* set auto mode */
    
    return 0;                                 /* success return 0 */
}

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
uint8_t hdc302x_get_auto_mode(hdc302x_handle_t *handle, hdc302x_auto_mode_t *mode)
{
    if (handle == NULL)                                      /* check handle */
    {
        return 2;                                            /* return error */
    }
    if (handle->inited != 1)                                 /* check handle initialization */
    {
        return 3;                                            /* return error */
    }
    
    *mode = (hdc302x_auto_mode_t)(handle->auto_mode);        /* set auto mode */
    
    return 0;                                                /* success return 0 */
}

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
uint8_t hdc302x_soft_reset(hdc302x_handle_t *handle)
{
    uint8_t res;
    
    if (handle == NULL)                                                            /* check handle */
    {
        return 2;                                                                  /* return error */
    }
    if (handle->inited != 1)                                                       /* check handle initialization */
    {
        return 3;                                                                  /* return error */
    }
    
    res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_SOFT_RESET, NULL, 0);        /* soft reset */
    if (res != 0)                                                                  /* check result */
    {
        handle->debug_print("hdc302x: soft reset failed.\n");                      /* soft reset failed */
        
        return 1;                                                                  /* return error */
    }
    handle->delay_ms(5);                                                           /* delay 5ms */
    
    return 0;                                                                      /* success return 0 */
}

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
uint8_t hdc302x_start_continuous_read(hdc302x_handle_t *handle)
{
    uint8_t res;
    
    if (handle == NULL)                                                                                          /* check handle */
    {
        return 2;                                                                                                /* return error */
    }
    if (handle->inited != 1)                                                                                     /* check handle initialization */
    {
        return 3;                                                                                                /* return error */
    }
    
    if (handle->auto_mode == (uint8_t)HDC302X_AUTO_MODE_0P5_HZ)                                                  /* 0.5 hz */
    {
        if (handle->low_power_mode == (uint8_t)HDC302X_LOW_POWER_MODE_0)                                         /* 12.5 ms */
        {
            res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_AUTO_MEASUREMENT_0P5_SECOND_LPM0, NULL, 0);        /* write command */
            if (res != 0)                                                                                        /* check result */
            {
                handle->debug_print("hdc302x: start continuous read failed.\n");                                 /* start continuous read failed */
                
                return 1;                                                                                        /* return error */
            }
        }
        else if (handle->low_power_mode == (uint8_t)HDC302X_LOW_POWER_MODE_1)                                    /* 7.5 ms */
        {
            res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_AUTO_MEASUREMENT_0P5_SECOND_LPM1, NULL, 0);        /* write command */
            if (res != 0)                                                                                        /* check result */
            {
                handle->debug_print("hdc302x: start continuous read failed.\n");                                 /* start continuous read failed */
                
                return 1;                                                                                        /* return error */
            }
        }
        else if (handle->low_power_mode == (uint8_t)HDC302X_LOW_POWER_MODE_2)                                    /* 5.0 ms */
        {
            res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_AUTO_MEASUREMENT_0P5_SECOND_LPM2, NULL, 0);        /* write command */
            if (res != 0)                                                                                        /* check result */
            {
                handle->debug_print("hdc302x: start continuous read failed.\n");                                 /* start continuous read failed */
                
                return 1;                                                                                        /* return error */
            }
        }
        else if (handle->low_power_mode == (uint8_t)HDC302X_LOW_POWER_MODE_3)                                    /* 3.7 ms */
        {
            res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_AUTO_MEASUREMENT_0P5_SECOND_LPM3, NULL, 0);        /* write command */
            if (res != 0)                                                                                        /* check result */
            {
                handle->debug_print("hdc302x: start continuous read failed.\n");                                 /* start continuous read failed */
                
                return 1;                                                                                        /* return error */
            }
        }
        else                                                                                                     /* invalid mode */
        {
            handle->debug_print("hdc302x: low power mode is invalid.\n");                                        /* low power mode is invalid */
            
            return 4;                                                                                            /* return error */
        }
        handle->mode = 1;                                                                                        /* set continuous mode */
        
        return 0;                                                                                                /* success return 0 */
    }
    else if (handle->auto_mode == (uint8_t)HDC302X_AUTO_MODE_1_HZ)                                               /* 1 hz */
    {
        if (handle->low_power_mode == (uint8_t)HDC302X_LOW_POWER_MODE_0)                                         /* 12.5 ms */
        {
            res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_AUTO_MEASUREMENT_1_SECOND_LPM0, NULL, 0);          /* write command */
            if (res != 0)                                                                                        /* check result */
            {
                handle->debug_print("hdc302x: start continuous read failed.\n");                                 /* start continuous read failed */
                
                return 1;                                                                                        /* return error */
            }
        }
        else if (handle->low_power_mode == (uint8_t)HDC302X_LOW_POWER_MODE_1)                                    /* 7.5 ms */
        {
            res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_AUTO_MEASUREMENT_1_SECOND_LPM1, NULL, 0);          /* write command */
            if (res != 0)                                                                                        /* check result */
            {
                handle->debug_print("hdc302x: start continuous read failed.\n");                                 /* start continuous read failed */
                
                return 1;                                                                                        /* return error */
            }
        }
        else if (handle->low_power_mode == (uint8_t)HDC302X_LOW_POWER_MODE_2)                                    /* 5.0 ms */
        {
            res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_AUTO_MEASUREMENT_1_SECOND_LPM2, NULL, 0);          /* write command */
            if (res != 0)                                                                                        /* check result */
            {
                handle->debug_print("hdc302x: start continuous read failed.\n");                                 /* start continuous read failed */
                
                return 1;                                                                                        /* return error */
            }
        }
        else if (handle->low_power_mode == (uint8_t)HDC302X_LOW_POWER_MODE_3)                                    /* 3.7 ms */
        {
            res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_AUTO_MEASUREMENT_1_SECOND_LPM3, NULL, 0);          /* write command */
            if (res != 0)                                                                                        /* check result */
            {
                handle->debug_print("hdc302x: start continuous read failed.\n");                                 /* start continuous read failed */
                
                return 1;                                                                                        /* return error */
            }
        }
        else                                                                                                     /* invalid mode */
        {
            handle->debug_print("hdc302x: low power mode is invalid.\n");                                        /* low power mode is invalid */
            
            return 4;                                                                                            /* return error */
        }
        handle->mode = 1;                                                                                        /* set continuous mode */
        
        return 0;                                                                                                /* success return 0 */
    }
    else if (handle->auto_mode == (uint8_t)HDC302X_AUTO_MODE_2_HZ)                                               /* 2 hz */
    {
        if (handle->low_power_mode == (uint8_t)HDC302X_LOW_POWER_MODE_0)                                         /* 12.5 ms */
        {
            res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_AUTO_MEASUREMENT_2_SECOND_LPM0, NULL, 0);          /* write command */
            if (res != 0)                                                                                        /* check result */
            {
                handle->debug_print("hdc302x: start continuous read failed.\n");                                 /* start continuous read failed */
                
                return 1;                                                                                        /* return error */
            }
        }
        else if (handle->low_power_mode == (uint8_t)HDC302X_LOW_POWER_MODE_1)                                    /* 7.5 ms */
        {
            res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_AUTO_MEASUREMENT_2_SECOND_LPM1, NULL, 0);          /* write command */
            if (res != 0)                                                                                        /* check result */
            {
                handle->debug_print("hdc302x: start continuous read failed.\n");                                 /* start continuous read failed */
                
                return 1;                                                                                        /* return error */
            }
        }
        else if (handle->low_power_mode == (uint8_t)HDC302X_LOW_POWER_MODE_2)                                    /* 5.0 ms */
        {
            res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_AUTO_MEASUREMENT_2_SECOND_LPM2, NULL, 0);          /* write command */
            if (res != 0)                                                                                        /* check result */
            {
                handle->debug_print("hdc302x: start continuous read failed.\n");                                 /* start continuous read failed */
                
                return 1;                                                                                        /* return error */
            }
        }
        else if (handle->low_power_mode == (uint8_t)HDC302X_LOW_POWER_MODE_3)                                    /* 3.7 ms */
        {
            res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_AUTO_MEASUREMENT_2_SECOND_LPM3, NULL, 0);          /* write command */
            if (res != 0)                                                                                        /* check result */
            {
                handle->debug_print("hdc302x: start continuous read failed.\n");                                 /* start continuous read failed */
                
                return 1;                                                                                        /* return error */
            }
        }
        else                                                                                                     /* invalid mode */
        {
            handle->debug_print("hdc302x: low power mode is invalid.\n");                                        /* low power mode is invalid */
            
            return 4;                                                                                            /* return error */
        }
        handle->mode = 1;                                                                                        /* set continuous mode */
        
        return 0;                                                                                                /* success return 0 */
    }
    else if (handle->auto_mode == (uint8_t)HDC302X_AUTO_MODE_4_HZ)                                               /* 4 hz */
    {
        if (handle->low_power_mode == (uint8_t)HDC302X_LOW_POWER_MODE_0)                                         /* 12.5 ms */
        {
            res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_AUTO_MEASUREMENT_4_SECOND_LPM0, NULL, 0);          /* write command */
            if (res != 0)                                                                                        /* check result */
            {
                handle->debug_print("hdc302x: start continuous read failed.\n");                                 /* start continuous read failed */
                
                return 1;                                                                                        /* return error */
            }
        }
        else if (handle->low_power_mode == (uint8_t)HDC302X_LOW_POWER_MODE_1)                                    /* 7.5 ms */
        {
            res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_AUTO_MEASUREMENT_4_SECOND_LPM1, NULL, 0);          /* write command */
            if (res != 0)                                                                                        /* check result */
            {
                handle->debug_print("hdc302x: start continuous read failed.\n");                                 /* start continuous read failed */
                
                return 1;                                                                                        /* return error */
            }
        }
        else if (handle->low_power_mode == (uint8_t)HDC302X_LOW_POWER_MODE_2)                                    /* 5.0 ms */
        {
            res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_AUTO_MEASUREMENT_4_SECOND_LPM2, NULL, 0);          /* write command */
            if (res != 0)                                                                                        /* check result */
            {
                handle->debug_print("hdc302x: start continuous read failed.\n");                                 /* start continuous read failed */
                
                return 1;                                                                                        /* return error */
            }
        }
        else if (handle->low_power_mode == (uint8_t)HDC302X_LOW_POWER_MODE_3)                                    /* 3.7 ms */
        {
            res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_AUTO_MEASUREMENT_4_SECOND_LPM3, NULL, 0);          /* write command */
            if (res != 0)                                                                                        /* check result */
            {
                handle->debug_print("hdc302x: start continuous read failed.\n");                                 /* start continuous read failed */
                
                return 1;                                                                                        /* return error */
            }
        }
        else                                                                                                     /* invalid mode */
        {
            handle->debug_print("hdc302x: low power mode is invalid.\n");                                        /* low power mode is invalid */
            
            return 4;                                                                                            /* return error */
        }
        handle->mode = 1;                                                                                        /* set continuous mode */
        
        return 0;                                                                                                /* success return 0 */
    }
    else if (handle->auto_mode == (uint8_t)HDC302X_AUTO_MODE_10_HZ)                                              /* 10 hz */
    {
        if (handle->low_power_mode == (uint8_t)HDC302X_LOW_POWER_MODE_0)                                         /* 12.5 ms */
        {
            res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_AUTO_MEASUREMENT_10_SECOND_LPM0, NULL, 0);         /* write command */
            if (res != 0)                                                                                        /* check result */
            {
                handle->debug_print("hdc302x: start continuous read failed.\n");                                 /* start continuous read failed */
                
                return 1;                                                                                        /* return error */
            }
        }
        else if (handle->low_power_mode == (uint8_t)HDC302X_LOW_POWER_MODE_1)                                    /* 7.5 ms */
        {
            res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_AUTO_MEASUREMENT_10_SECOND_LPM1, NULL, 0);         /* write command */
            if (res != 0)                                                                                        /* check result */
            {
                handle->debug_print("hdc302x: start continuous read failed.\n");                                 /* start continuous read failed */
                
                return 1;                                                                                        /* return error */
            }
        }
        else if (handle->low_power_mode == (uint8_t)HDC302X_LOW_POWER_MODE_2)                                    /* 5.0 ms */
        {
            res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_AUTO_MEASUREMENT_10_SECOND_LPM2, NULL, 0);         /* write command */
            if (res != 0)                                                                                        /* check result */
            {
                handle->debug_print("hdc302x: start continuous read failed.\n");                                 /* start continuous read failed */
                
                return 1;                                                                                        /* return error */
            }
        }
        else if (handle->low_power_mode == (uint8_t)HDC302X_LOW_POWER_MODE_3)                                    /* 3.7 ms */
        {
            res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_AUTO_MEASUREMENT_10_SECOND_LPM3, NULL, 0);         /* write command */
            if (res != 0)                                                                                        /* check result */
            {
                handle->debug_print("hdc302x: start continuous read failed.\n");                                 /* start continuous read failed */
                
                return 1;                                                                                        /* return error */
            }
        }
        else                                                                                                     /* invalid mode */
        {
            handle->debug_print("hdc302x: low power mode is invalid.\n");                                        /* low power mode is invalid */
            
            return 4;                                                                                            /* return error */
        }
        handle->mode = 1;                                                                                        /* set continuous mode */
        
        return 0;                                                                                                /* success return 0 */
    }
    else                                                                                                         /* invalid mode */
    {
        handle->debug_print("hdc302x: auto mode is invalid.\n");                                                 /* auto mode is invalid */
        
        return 5;                                                                                                /* return error */
    }
}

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
uint8_t hdc302x_stop_continuous_read(hdc302x_handle_t *handle)
{
    uint8_t res;
    
    if (handle == NULL)                                                      /* check handle */
    {
        return 2;                                                            /* return error */
    }
    if (handle->inited != 1)                                                 /* check handle initialization */
    {
        return 3;                                                            /* return error */
    }
    
    res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_EXIT, NULL, 0);        /* exit */
    if (res != 0)                                                            /* check result */
    {
        handle->debug_print("hdc302x: exit failed.\n");                      /* exit failed */
        
        return 1;                                                            /* return error */
    }
    handle->mode = 0;                                                        /* set single mode */
    
    return 0;                                                                /* success return 0 */
}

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
                                uint16_t *humidity_raw, float *humidity_s)
{
    uint8_t res;
    uint8_t buf[6];
    
    if (handle == NULL)                                                                          /* check handle */
    {
        return 2;                                                                                /* return error */
    }
    if (handle->inited != 1)                                                                     /* check handle initialization */
    {
        return 3;                                                                                /* return error */
    }
    if (handle->mode == 0)                                                                       /* check mode */
    {
        handle->debug_print("hdc302x: current is not continuous mode.\n");                       /* current is not continuous mode */
        
        return 4;                                                                                /* return error */
    }
    
    res = a_hdc302x_iic_read(handle, HDC302X_COMMAND_AUTO_MEASUREMENT_READ_T_RH, buf, 6);        /* read data */
    if (res != 0)                                                                                /* check result */
    {
        handle->debug_print("hdc302x: read failed.\n");                                          /* read failed */
        
        return 1;                                                                                /* return error */
    }
    if (a_hdc302x_crc(buf + 0, 2) != buf[2])                                                     /* check crc */
    {
        handle->debug_print("hdc302x: crc check error.\n");                                      /* crc check error */
        
        return 5;                                                                                /* return error */
    }
    if (a_hdc302x_crc(buf + 3, 2) != buf[5])                                                     /* check crc */
    {
        handle->debug_print("hdc302x: crc check error.\n");                                      /* crc check error */
        
        return 5;                                                                                /* return error */
    }
    *temperature_raw = (uint16_t)(((uint16_t)buf[0]) << 8) | buf[1];                             /* set temperature raw */
    *humidity_raw = (uint16_t)(((uint16_t)buf[3]) << 8) | buf[4];                                /* set humidity raw */
    *temperature_s = (float)(*temperature_raw) / 65535.0f * 175.0f - 45.0f;                      /* convert temperature */
    *humidity_s = (float)(*humidity_raw) / 65535.0f * 100.0f;                                    /* convert humidity */
    
    return 0;                                                                                    /* success return 0 */
}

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
                            uint16_t *humidity_raw, float *humidity_s)
{
    uint8_t res;
    uint8_t buf[6];
    uint16_t command;
    
    if (handle == NULL)                                                                    /* check handle */
    {
        return 2;                                                                          /* return error */
    }
    if (handle->inited != 1)                                                               /* check handle initialization */
    {
        return 3;                                                                          /* return error */
    }
    if (handle->mode != 0)                                                                 /* check mode */
    {
        handle->debug_print("hdc302x: continuous mode can't use this function.\n");        /* continuous mode can't use this function */
        
        return 4;                                                                          /* return error */
    }
    
    if (handle->low_power_mode == (uint8_t)HDC302X_LOW_POWER_MODE_0)                       /* low power mode 0 */
    {
        command = HDC302X_COMMAND_SINGLE_MEASUREMENT_LPM0;                                 /* set command */
    }
    else if (handle->low_power_mode == (uint8_t)HDC302X_LOW_POWER_MODE_1)                  /* low power mode 1 */
    {
        command = HDC302X_COMMAND_SINGLE_MEASUREMENT_LPM1;                                 /* set command */
    }
    else if (handle->low_power_mode == (uint8_t)HDC302X_LOW_POWER_MODE_2)                  /* low power mode 2 */
    {
        command = HDC302X_COMMAND_SINGLE_MEASUREMENT_LPM2;                                 /* set command */
    }
    else if (handle->low_power_mode == (uint8_t)HDC302X_LOW_POWER_MODE_3)                  /* low power mode 3 */
    {
        command = HDC302X_COMMAND_SINGLE_MEASUREMENT_LPM3;                                 /* set command */
    }
    else
    {
        handle->debug_print("hdc302x: low power mode is invalid.\n");                      /* low power mode is invalid */
        
        return 5;                                                                          /* return error */
    }
    res = a_hdc302x_iic_read(handle, command, buf, 6);                                     /* single read */
    if (res != 0)                                                                          /* check result */
    {
        handle->debug_print("hdc302x: single read failed.\n");                             /* single read failed */
        
        return 1;                                                                          /* return error */
    }
    if (a_hdc302x_crc(buf + 0, 2) != buf[2])                                               /* check crc */
    {
        handle->debug_print("hdc302x: crc check error.\n");                                /* crc check error */
        
        return 6;                                                                          /* return error */
    }
    if (a_hdc302x_crc(buf + 3, 2) != buf[5])                                               /* check crc */
    {
        handle->debug_print("hdc302x: crc check error.\n");                                /* crc check error */
        
        return 6;                                                                          /* return error */
    }
    *temperature_raw = (uint16_t)(((uint16_t)buf[0]) << 8) | buf[1];                       /* set temperature raw */
    *humidity_raw = (uint16_t)(((uint16_t)buf[3]) << 8) | buf[4];                          /* set humidity raw */
    *temperature_s = (float)(*temperature_raw) / 65535.0f * 175.0f - 45.0f;                /* convert temperature */
    *humidity_s = (float)(*humidity_raw) / 65535.0f * 100.0f;                              /* convert humidity */
    
    return 0;                                                                              /* success return 0 */
}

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
uint8_t hdc302x_continuous_read_humidity(hdc302x_handle_t *handle, uint16_t *humidity_raw, float *humidity_s)
{
    uint8_t res;
    uint8_t buf[3];
    
    if (handle == NULL)                                                                        /* check handle */
    {
        return 2;                                                                              /* return error */
    }
    if (handle->inited != 1)                                                                   /* check handle initialization */
    {
        return 3;                                                                              /* return error */
    }
    if (handle->mode == 0)                                                                     /* check mode */
    {
        handle->debug_print("hdc302x: current is not continuous mode.\n");                     /* current is not continuous mode */
        
        return 4;                                                                              /* return error */
    }
    
    res = a_hdc302x_iic_read(handle, HDC302X_COMMAND_AUTO_MEASUREMENT_READ_RH, buf, 3);        /* read data */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("hdc302x: read failed.\n");                                        /* read failed */
        
        return 1;                                                                              /* return error */
    }
    if (a_hdc302x_crc(buf + 0, 2) != buf[2])                                                   /* check crc */
    {
        handle->debug_print("hdc302x: crc check error.\n");                                    /* crc check error */
        
        return 5;                                                                              /* return error */
    }
    *humidity_raw = (uint16_t)(((uint16_t)buf[0]) << 8) | buf[1];                              /* set humidity raw */
    *humidity_s = (float)(*humidity_raw) / 65535.0f * 100.0f;                                  /* convert humidity */
    
    return 0;                                                                                  /* success return 0 */
}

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
uint8_t hdc302x_read_temperature_min(hdc302x_handle_t *handle, uint16_t *temperature_raw, float *temperature_s)
{
    uint8_t res;
    uint8_t buf[3];
    
    if (handle == NULL)                                                                          /* check handle */
    {
        return 2;                                                                                /* return error */
    }
    if (handle->inited != 1)                                                                     /* check handle initialization */
    {
        return 3;                                                                                /* return error */
    }
    if (handle->mode == 0)                                                                       /* check mode */
    {
        handle->debug_print("hdc302x: current is not continuous mode.\n");                       /* current is not continuous mode */
        
        return 4;                                                                                /* return error */
    }
    
    res = a_hdc302x_iic_read(handle, HDC302X_COMMAND_AUTO_MEASUREMENT_READ_MIN_T, buf, 3);       /* read data */
    if (res != 0)                                                                                /* check result */
    {
        handle->debug_print("hdc302x: read failed.\n");                                          /* read failed */
        
        return 1;                                                                                /* return error */
    }
    if (a_hdc302x_crc(buf + 0, 2) != buf[2])                                                     /* check crc */
    {
        handle->debug_print("hdc302x: crc check error.\n");                                      /* crc check error */
        
        return 5;                                                                                /* return error */
    }
    *temperature_raw = (uint16_t)(((uint16_t)buf[0]) << 8) | buf[1];                             /* set temperature raw */
    *temperature_s = (float)(*temperature_raw) / 65535.0f * 175.0f - 45.0f;                      /* convert temperature */
    
    return 0;                                                                                    /* success return 0 */
}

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
uint8_t hdc302x_read_temperature_max(hdc302x_handle_t *handle, uint16_t *temperature_raw, float *temperature_s)
{
    uint8_t res;
    uint8_t buf[3];
    
    if (handle == NULL)                                                                          /* check handle */
    {
        return 2;                                                                                /* return error */
    }
    if (handle->inited != 1)                                                                     /* check handle initialization */
    {
        return 3;                                                                                /* return error */
    }
    if (handle->mode == 0)                                                                       /* check mode */
    {
        handle->debug_print("hdc302x: current is not continuous mode.\n");                       /* current is not continuous mode */
        
        return 4;                                                                                /* return error */
    }
    
    res = a_hdc302x_iic_read(handle, HDC302X_COMMAND_AUTO_MEASUREMENT_READ_MAX_T, buf, 3);       /* read data */
    if (res != 0)                                                                                /* check result */
    {
        handle->debug_print("hdc302x: read failed.\n");                                          /* read failed */
        
        return 1;                                                                                /* return error */
    }
    if (a_hdc302x_crc(buf + 0, 2) != buf[2])                                                     /* check crc */
    {
        handle->debug_print("hdc302x: crc check error.\n");                                      /* crc check error */
        
        return 5;                                                                                /* return error */
    }
    *temperature_raw = (uint16_t)(((uint16_t)buf[0]) << 8) | buf[1];                             /* set temperature raw */
    *temperature_s = (float)(*temperature_raw) / 65535.0f * 175.0f - 45.0f;                      /* convert temperature */
    
    return 0;                                                                                    /* success return 0 */
}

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
uint8_t hdc302x_read_humidity_min(hdc302x_handle_t *handle, uint16_t *humidity_raw, float *humidity_s)
{
    uint8_t res;
    uint8_t buf[3];
    
    if (handle == NULL)                                                                          /* check handle */
    {
        return 2;                                                                                /* return error */
    }
    if (handle->inited != 1)                                                                     /* check handle initialization */
    {
        return 3;                                                                                /* return error */
    }
    if (handle->mode == 0)                                                                       /* check mode */
    {
        handle->debug_print("hdc302x: current is not continuous mode.\n");                       /* current is not continuous mode */
        
        return 4;                                                                                /* return error */
    }
    
    res = a_hdc302x_iic_read(handle, HDC302X_COMMAND_AUTO_MEASUREMENT_READ_MIN_RH, buf, 3);      /* read data */
    if (res != 0)                                                                                /* check result */
    {
        handle->debug_print("hdc302x: read failed.\n");                                          /* read failed */
        
        return 1;                                                                                /* return error */
    }
    if (a_hdc302x_crc(buf + 0, 2) != buf[2])                                                     /* check crc */
    {
        handle->debug_print("hdc302x: crc check error.\n");                                      /* crc check error */
        
        return 5;                                                                                /* return error */
    }
    *humidity_raw = (uint16_t)(((uint16_t)buf[0]) << 8) | buf[1];                                /* set humidity raw */
    *humidity_s = (float)(*humidity_raw) / 65535.0f * 100.0f;                                    /* convert humidity */
    
    return 0;                                                                                    /* success return 0 */
}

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
uint8_t hdc302x_read_humidity_max(hdc302x_handle_t *handle, uint16_t *humidity_raw, float *humidity_s)
{
    uint8_t res;
    uint8_t buf[3];
    
    if (handle == NULL)                                                                          /* check handle */
    {
        return 2;                                                                                /* return error */
    }
    if (handle->inited != 1)                                                                     /* check handle initialization */
    {
        return 3;                                                                                /* return error */
    }
    if (handle->mode == 0)                                                                       /* check mode */
    {
        handle->debug_print("hdc302x: current is not continuous mode.\n");                       /* current is not continuous mode */
        
        return 4;                                                                                /* return error */
    }
    
    res = a_hdc302x_iic_read(handle, HDC302X_COMMAND_AUTO_MEASUREMENT_READ_MAX_RH, buf, 3);      /* read data */
    if (res != 0)                                                                                /* check result */
    {
        handle->debug_print("hdc302x: read failed.\n");                                          /* read failed */
        
        return 1;                                                                                /* return error */
    }
    if (a_hdc302x_crc(buf + 0, 2) != buf[2])                                                     /* check crc */
    {
        handle->debug_print("hdc302x: crc check error.\n");                                      /* crc check error */
        
        return 5;                                                                                /* return error */
    }
    *humidity_raw = (uint16_t)(((uint16_t)buf[0]) << 8) | buf[1];                                /* set humidity raw */
    *humidity_s = (float)(*humidity_raw) / 65535.0f * 100.0f;                                    /* convert humidity */
    
    return 0;                                                                                    /* success return 0 */
}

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
uint8_t hdc302x_write_set_low_alert(hdc302x_handle_t *handle, uint16_t threshold)
{
    uint8_t res;
    uint8_t buf[3];
    
    if (handle == NULL)                                                                    /* check handle */
    {
        return 2;                                                                          /* return error */
    }
    if (handle->inited != 1)                                                               /* check handle initialization */
    {
        return 3;                                                                          /* return error */
    }
    
    buf[0] = (threshold >> 8) & 0xFF;                                                      /* set msb */
    buf[1] = (threshold >> 0) & 0xFF;                                                      /* set lsb */
    buf[2] = a_hdc302x_crc(buf, 2);                                                        /* set crc */
    res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_WRITE_SET_LOW_ALERT, buf, 3);        /* write set low alert */
    if (res != 0)                                                                          /* check result */
    {
        handle->debug_print("hdc302x: write set low alert failed.\n");                     /* write set low alert failed */
        
        return 1;                                                                          /* return error */
    }
    
    return 0;                                                                              /* success return 0 */
}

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
uint8_t hdc302x_write_clear_low_alert(hdc302x_handle_t *handle, uint16_t threshold)
{
    uint8_t res;
    uint8_t buf[3];
    
    if (handle == NULL)                                                                      /* check handle */
    {
        return 2;                                                                            /* return error */
    }
    if (handle->inited != 1)                                                                 /* check handle initialization */
    {
        return 3;                                                                            /* return error */
    }
    
    buf[0] = (threshold >> 8) & 0xFF;                                                        /* set msb */
    buf[1] = (threshold >> 0) & 0xFF;                                                        /* set lsb */
    buf[2] = a_hdc302x_crc(buf, 2);                                                          /* set crc */
    res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_WRITE_CLEAR_LOW_ALERT, buf, 3);        /* write clear low alert */
    if (res != 0)                                                                            /* check result */
    {
        handle->debug_print("hdc302x: write clear low alert failed.\n");                     /* write clear low alert failed */
        
        return 1;                                                                            /* return error */
    }
    
    return 0;                                                                                /* success return 0 */
}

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
uint8_t hdc302x_write_set_high_alert(hdc302x_handle_t *handle, uint16_t threshold)
{
    uint8_t res;
    uint8_t buf[3];
    
    if (handle == NULL)                                                                    /* check handle */
    {
        return 2;                                                                          /* return error */
    }
    if (handle->inited != 1)                                                               /* check handle initialization */
    {
        return 3;                                                                          /* return error */
    }
    
    buf[0] = (threshold >> 8) & 0xFF;                                                      /* set msb */
    buf[1] = (threshold >> 0) & 0xFF;                                                      /* set lsb */
    buf[2] = a_hdc302x_crc(buf, 2);                                                        /* set crc */
    res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_WRITE_SET_HIGH_ALERT, buf, 3);       /* write set high alert */
    if (res != 0)                                                                          /* check result */
    {
        handle->debug_print("hdc302x: write set high alert failed.\n");                    /* write set high alert failed */
        
        return 1;                                                                          /* return error */
    }
    
    return 0;                                                                              /* success return 0 */
}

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
uint8_t hdc302x_write_clear_high_alert(hdc302x_handle_t *handle, uint16_t threshold)
{
    uint8_t res;
    uint8_t buf[3];
    
    if (handle == NULL)                                                                      /* check handle */
    {
        return 2;                                                                            /* return error */
    }
    if (handle->inited != 1)                                                                 /* check handle initialization */
    {
        return 3;                                                                            /* return error */
    }
    
    buf[0] = (threshold >> 8) & 0xFF;                                                        /* set msb */
    buf[1] = (threshold >> 0) & 0xFF;                                                        /* set lsb */
    buf[2] = a_hdc302x_crc(buf, 2);                                                          /* set crc */
    res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_WRITE_CLEAR_HIGH_ALERT, buf, 3);       /* write clear high alert */
    if (res != 0)                                                                            /* check result */
    {
        handle->debug_print("hdc302x: write clear high alert failed.\n");                    /* write clear high alert failed */
        
        return 1;                                                                            /* return error */
    }
    
    return 0;                                                                                /* success return 0 */
}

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
uint8_t hdc302x_read_set_low_alert(hdc302x_handle_t *handle, uint16_t *threshold)
{
    uint8_t res;
    uint8_t buf[3];
    
    if (handle == NULL)                                                                  /* check handle */
    {
        return 2;                                                                        /* return error */
    }
    if (handle->inited != 1)                                                             /* check handle initialization */
    {
        return 3;                                                                        /* return error */
    }
    
    res = a_hdc302x_iic_read(handle, HDC302X_COMMAND_READ_SET_LOW_ALERT, buf, 3);        /* read set low alert */
    if (res != 0)                                                                        /* check result */
    {
        handle->debug_print("hdc302x: read set low alert failed.\n");                    /* read set low alert failed */
        
        return 1;                                                                        /* return error */
    }
    if (a_hdc302x_crc(buf, 2) != buf[2])                                                 /* check crc */
    {
        handle->debug_print("hdc302x: crc check error.\n");                              /* crc check error */
        
        return 4;                                                                        /* return error */
    }
    *threshold = (uint16_t)(((uint16_t)buf[0]) << 8) | buf[1];                           /* set threshold */
    
    return 0;                                                                            /* success return 0 */
}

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
uint8_t hdc302x_read_set_high_alert(hdc302x_handle_t *handle, uint16_t *threshold)
{
    uint8_t res;
    uint8_t buf[3];
    
    if (handle == NULL)                                                                   /* check handle */
    {
        return 2;                                                                         /* return error */
    }
    if (handle->inited != 1)                                                              /* check handle initialization */
    {
        return 3;                                                                         /* return error */
    }
    
    res = a_hdc302x_iic_read(handle, HDC302X_COMMAND_READ_SET_HIGH_ALERT, buf, 3);        /* read set high alert */
    if (res != 0)                                                                         /* check result */
    {
        handle->debug_print("hdc302x: read set high alert failed.\n");                    /* read set high alert failed */
        
        return 1;                                                                         /* return error */
    }
    if (a_hdc302x_crc(buf, 2) != buf[2])                                                  /* check crc */
    {
        handle->debug_print("hdc302x: crc check error.\n");                               /* crc check error */
        
        return 4;                                                                         /* return error */
    }
    *threshold = (uint16_t)(((uint16_t)buf[0]) << 8) | buf[1];                            /* set threshold */
    
    return 0;                                                                             /* success return 0 */
}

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
uint8_t hdc302x_read_clear_low_alert(hdc302x_handle_t *handle, uint16_t *threshold)
{
    uint8_t res;
    uint8_t buf[3];
    
    if (handle == NULL)                                                                    /* check handle */
    {
        return 2;                                                                          /* return error */
    }
    if (handle->inited != 1)                                                               /* check handle initialization */
    {
        return 3;                                                                          /* return error */
    }
    
    res = a_hdc302x_iic_read(handle, HDC302X_COMMAND_READ_CLEAR_LOW_ALERT, buf, 3);        /* read clear low alert */
    if (res != 0)                                                                          /* check result */
    {
        handle->debug_print("hdc302x: read clear low alert failed.\n");                    /* read clear low alert failed */
        
        return 1;                                                                          /* return error */
    }
    if (a_hdc302x_crc(buf, 2) != buf[2])                                                   /* check crc */
    {
        handle->debug_print("hdc302x: crc check error.\n");                                /* crc check error */
        
        return 4;                                                                          /* return error */
    }
    *threshold = (uint16_t)(((uint16_t)buf[0]) << 8) | buf[1];                             /* set threshold */
    
    return 0;                                                                              /* success return 0 */
}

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
uint8_t hdc302x_read_clear_high_alert(hdc302x_handle_t *handle, uint16_t *threshold)
{
    uint8_t res;
    uint8_t buf[3];
    
    if (handle == NULL)                                                                     /* check handle */
    {
        return 2;                                                                           /* return error */
    }
    if (handle->inited != 1)                                                                /* check handle initialization */
    {
        return 3;                                                                           /* return error */
    }
    
    res = a_hdc302x_iic_read(handle, HDC302X_COMMAND_READ_CLEAR_HIGH_ALERT, buf, 3);        /* read clear high alert */
    if (res != 0)                                                                           /* check result */
    {
        handle->debug_print("hdc302x: read clear high alert failed.\n");                    /* read clear high alert failed */
        
        return 1;                                                                           /* return error */
    }
    if (a_hdc302x_crc(buf, 2) != buf[2])                                                    /* check crc */
    {
        handle->debug_print("hdc302x: crc check error.\n");                                 /* crc check error */
        
        return 4;                                                                           /* return error */
    }
    *threshold = (uint16_t)(((uint16_t)buf[0]) << 8) | buf[1];                              /* set threshold */
    
    return 0;                                                                               /* success return 0 */
}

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
uint8_t hdc302x_nvm_program_alert_threshold(hdc302x_handle_t *handle)
{
    uint8_t res;
    
    if (handle == NULL)                                                                         /* check handle */
    {
        return 2;                                                                               /* return error */
    }
    if (handle->inited != 1)                                                                    /* check handle initialization */
    {
        return 3;                                                                               /* return error */
    }
    
    res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_PROGRAM_ALERT_THRESHOLD, NULL, 0);        /* nvm program */
    if (res != 0)                                                                               /* check result */
    {
        handle->debug_print("hdc302x: nvm program alert threshold failed.\n");                  /* nvm program alert threshold failed */
        
        return 1;                                                                               /* return error */
    }
    handle->delay_ms(80);                                                                       /* delay 80 ms */
    
    return 0;                                                                                   /* success return 0 */
}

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
uint8_t hdc302x_nvm_program_temperature_humidity_offset(hdc302x_handle_t *handle, uint16_t offset)
{
    uint8_t res;
    uint8_t buf[3];
    
    if (handle == NULL)                                                                    /* check handle */
    {
        return 2;                                                                          /* return error */
    }
    if (handle->inited != 1)                                                               /* check handle initialization */
    {
        return 3;                                                                          /* return error */
    }
    
    buf[0] = (offset >> 8) & 0xFF;                                                         /* set msb */
    buf[1] = (offset >> 0) & 0xFF;                                                         /* set lsb */
    buf[2] = a_hdc302x_crc(buf, 2);                                                        /* set crc */
    res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_PROGRAM_READ_OFFSET, buf, 3);        /* nvm program */
    if (res != 0)                                                                          /* check result */
    {
        handle->debug_print("hdc302x: nvm program offset failed.\n");                      /* nvm program offset failed */
        
        return 1;                                                                          /* return error */
    }
    handle->delay_ms(80);                                                                  /* delay 80 ms */
    
    return 0;                                                                              /* success return 0 */
}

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
uint8_t hdc302x_nvm_read_temperature_humidity_offset(hdc302x_handle_t *handle, uint16_t *offset)
{
    uint8_t res;
    uint8_t buf[3];
    
    if (handle == NULL)                                                                   /* check handle */
    {
        return 2;                                                                         /* return error */
    }
    if (handle->inited != 1)                                                              /* check handle initialization */
    {
        return 3;                                                                         /* return error */
    }
    
    res = a_hdc302x_iic_read(handle, HDC302X_COMMAND_PROGRAM_READ_OFFSET, buf, 3);        /* nvm read */
    if (res != 0)                                                                         /* check result */
    {
        handle->debug_print("hdc302x: nvm read offset failed.\n");                        /* nvm read offset failed */
        
        return 1;                                                                         /* return error */
    }
    if (a_hdc302x_crc(buf, 2) != buf[2])                                                  /* check crc */
    {
        handle->debug_print("hdc302x: crc check error.\n");                               /* crc check error */
        
        return 4;                                                                         /* return error */
    }
    *offset = (uint16_t)(((uint16_t)buf[0]) << 8) | buf[1];                               /* set offset */
    
    return 0;                                                                             /* success return 0 */
}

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
uint8_t hdc302x_nvm_program_config(hdc302x_handle_t *handle, uint16_t config)
{
    uint8_t res;
    uint8_t buf[3];
    
    if (handle == NULL)                                                                           /* check handle */
    {
        return 2;                                                                                 /* return error */
    }
    if (handle->inited != 1)                                                                      /* check handle initialization */
    {
        return 3;                                                                                 /* return error */
    }
    
    buf[0] = (config >> 8) & 0xFF;                                                                /* set msb */
    buf[1] = (config >> 0) & 0xFF;                                                                /* set lsb */
    buf[2] = a_hdc302x_crc(buf, 2);                                                               /* set crc */
    res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_PROGRAM_READ_EEPROM_CONFIG, buf, 3);        /* nvm program */
    if (res != 0)                                                                                 /* check result */
    {
        handle->debug_print("hdc302x: nvm program config failed.\n");                             /* nvm program config failed */
        
        return 1;                                                                                 /* return error */
    }
    handle->delay_ms(80);                                                                         /* delay 80 ms */
    
    return 0;                                                                                     /* success return 0 */
}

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
uint8_t hdc302x_nvm_read_config(hdc302x_handle_t *handle, uint16_t *config)
{
    uint8_t res;
    uint8_t buf[3];
    
    if (handle == NULL)                                                                          /* check handle */
    {
        return 2;                                                                                /* return error */
    }
    if (handle->inited != 1)                                                                     /* check handle initialization */
    {
        return 3;                                                                                /* return error */
    }
    
    res = a_hdc302x_iic_read(handle, HDC302X_COMMAND_PROGRAM_READ_EEPROM_CONFIG, buf, 3);        /* nvm read */
    if (res != 0)                                                                                /* check result */
    {
        handle->debug_print("hdc302x: nvm read config failed.\n");                               /* nvm read config failed */
        
        return 1;                                                                                /* return error */
    }
    if (a_hdc302x_crc(buf, 2) != buf[2])                                                         /* check crc */
    {
        handle->debug_print("hdc302x: crc check error.\n");                                      /* crc check error */
        
        return 4;                                                                                /* return error */
    }
    *config = (uint16_t)(((uint16_t)buf[0]) << 8) | buf[1];                                      /* set offset */
    
    return 0;                                                                                    /* success return 0 */
}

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
uint8_t hdc302x_enable_heater(hdc302x_handle_t *handle)
{
    uint8_t res;
    
    if (handle == NULL)                                                               /* check handle */
    {
        return 2;                                                                     /* return error */
    }
    if (handle->inited != 1)                                                          /* check handle initialization */
    {
        return 3;                                                                     /* return error */
    }
    
    res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_HEATER_ENABLE, NULL, 0);        /* enable heater */
    if (res != 0)                                                                     /* check result */
    {
        handle->debug_print("hdc302x: enable heater failed.\n");                      /* enable heater failed */
        
        return 1;                                                                     /* return error */
    }
    
    return 0;                                                                         /* success return 0 */
}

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
uint8_t hdc302x_disable_heater(hdc302x_handle_t *handle)
{
    uint8_t res;
    
    if (handle == NULL)                                                                /* check handle */
    {
        return 2;                                                                      /* return error */
    }
    if (handle->inited != 1)                                                           /* check handle initialization */
    {
        return 3;                                                                      /* return error */
    }
    
    res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_HEATER_DISABLE, NULL, 0);        /* disable heater */
    if (res != 0)                                                                      /* check result */
    {
        handle->debug_print("hdc302x: disable heater failed.\n");                      /* disable heater failed */
        
        return 1;                                                                      /* return error */
    }
    
    return 0;                                                                          /* success return 0 */
}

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
uint8_t hdc302x_set_heater_power(hdc302x_handle_t *handle, uint16_t power)
{
    uint8_t res;
    uint8_t buf[3];
    
    if (handle == NULL)                                                              /* check handle */
    {
        return 2;                                                                    /* return error */
    }
    if (handle->inited != 1)                                                         /* check handle initialization */
    {
        return 3;                                                                    /* return error */
    }
    if (power > 0x3FFF)                                                              /* check power */
    {
        handle->debug_print("hdc302x: power > 0x3FFF.\n");                           /* power > 0x3FFF */
        
        return 4;                                                                    /* return error */
    }
    
    buf[0] = (power >> 8) & 0xFF;                                                    /* set msb */
    buf[1] = (power >> 0) & 0xFF;                                                    /* set lsb */
    buf[2] = a_hdc302x_crc(buf, 2);                                                  /* set crc */
    res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_HEATER_CONFIG, buf, 3);        /* heater config */
    if (res != 0)                                                                    /* check result */
    {
        handle->debug_print("hdc302x: set heater power failed.\n");                  /* set heater power failed */
        
        return 1;                                                                    /* return error */
    }
    
    return 0;                                                                        /* success return 0 */
}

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
uint8_t hdc302x_get_heater_power(hdc302x_handle_t *handle, uint16_t *power)
{
    uint8_t res;
    uint8_t buf[3];
    
    if (handle == NULL)                                                             /* check handle */
    {
        return 2;                                                                   /* return error */
    }
    if (handle->inited != 1)                                                        /* check handle initialization */
    {
        return 3;                                                                   /* return error */
    }
    
    res = a_hdc302x_iic_read(handle, HDC302X_COMMAND_HEATER_CONFIG, buf, 3);        /* heater config */
    if (res != 0)                                                                   /* check result */
    {
        handle->debug_print("hdc302x: get heater power failed.\n");                 /* get heater power failed */
        
        return 1;                                                                   /* return error */
    }
    if (a_hdc302x_crc(buf, 2) != buf[2])                                            /* check crc */
    {
        handle->debug_print("hdc302x: crc check error.\n");                         /* crc check error */
        
        return 4;                                                                   /* return error */
    }
    *power = (uint16_t)(((uint16_t)buf[0]) << 8) | buf[1];                          /* set power */
    
    return 0;                                                                       /* success return 0 */
}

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
uint8_t hdc302x_get_nist_id(hdc302x_handle_t *handle, uint8_t id[6])
{
    uint8_t res;
    uint8_t buf[3];
    
    if (handle == NULL)                                                                        /* check handle */
    {
        return 2;                                                                              /* return error */
    }
    if (handle->inited != 1)                                                                   /* check handle initialization */
    {
        return 3;                                                                              /* return error */
    }
    
    res = a_hdc302x_iic_read(handle, HDC302X_COMMAND_READ_NIST_ID_BYTE5_BYTE4, buf, 3);        /* read nist id */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("hdc302x: read nist id failed.\n");                                /* read nist id failed */
        
        return 1;                                                                              /* return error */
    }
    if (a_hdc302x_crc(buf, 2) != buf[2])                                                       /* check crc */
    {
        handle->debug_print("hdc302x: crc check error.\n");                                    /* crc check error */
        
        return 4;                                                                              /* return error */
    }
    id[5] = buf[0];                                                                            /* set id */
    id[4] = buf[1];                                                                            /* set id */
    res = a_hdc302x_iic_read(handle, HDC302X_COMMAND_READ_NIST_ID_BYTE3_BYTE2, buf, 3);        /* read nist id */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("hdc302x: read nist id failed.\n");                                /* read nist id failed */
        
        return 1;                                                                              /* return error */
    }
    if (a_hdc302x_crc(buf, 2) != buf[2])                                                       /* check crc */
    {
        handle->debug_print("hdc302x: crc check error.\n");                                    /* crc check error */
        
        return 4;                                                                              /* return error */
    }
    id[3] = buf[0];                                                                            /* set id */
    id[2] = buf[1];                                                                            /* set id */
    res = a_hdc302x_iic_read(handle, HDC302X_COMMAND_READ_NIST_ID_BYTE1_BYTE0, buf, 3);        /* read nist id */
    if (res != 0)                                                                              /* check result */
    {
        handle->debug_print("hdc302x: read nist id failed.\n");                                /* read nist id failed */
        
        return 1;                                                                              /* return error */
    }
    if (a_hdc302x_crc(buf, 2) != buf[2])                                                       /* check crc */
    {
        handle->debug_print("hdc302x: crc check error.\n");                                    /* crc check error */
        
        return 4;                                                                              /* return error */
    }
    id[1] = buf[0];                                                                            /* set id */
    id[0] = buf[1];                                                                            /* set id */
    
    return 0;                                                                                  /* success return 0 */
}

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
uint8_t hdc302x_get_status(hdc302x_handle_t *handle, uint16_t *status)
{
    uint8_t res;
    uint8_t buf[3];
    
    if (handle == NULL)                                                           /* check handle */
    {
        return 2;                                                                 /* return error */
    }
    if (handle->inited != 1)                                                      /* check handle initialization */
    {
        return 3;                                                                 /* return error */
    }
    
    res = a_hdc302x_iic_read(handle, HDC302X_COMMAND_READ_STATUS, buf, 3);        /* get status */
    if (res != 0)                                                                 /* check result */
    {
        handle->debug_print("hdc302x: get status failed.\n");                     /* get status failed */
        
        return 1;                                                                 /* return error */
    }
    if (a_hdc302x_crc(buf, 2) != buf[2])                                          /* check crc */
    {
        handle->debug_print("hdc302x: crc check error.\n");                       /* crc check error */
        
        return 4;                                                                 /* return error */
    }
    *status = (uint16_t)(((uint16_t)buf[0]) << 8) | buf[1];                       /* set status */
    
    return 0;                                                                     /* success return 0 */
}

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
uint8_t hdc302x_clear_status(hdc302x_handle_t *handle)
{
    uint8_t res;
    
    if (handle == NULL)                                                              /* check handle */
    {
        return 2;                                                                    /* return error */
    }
    if (handle->inited != 1)                                                         /* check handle initialization */
    {
        return 3;                                                                    /* return error */
    }
    
    res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_CLEAR_STATUS, NULL, 0);        /* clear status */
    if (res != 0)                                                                    /* check result */
    {
        handle->debug_print("hdc302x: clear status failed.\n");                      /* clear status failed */
        
        return 1;                                                                    /* return error */
    }
    
    return 0;                                                                        /* success return 0 */
}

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
uint8_t hdc302x_init(hdc302x_handle_t *handle)
{
    uint8_t res;
    uint8_t buf[3];
    uint16_t id;
    
    if (handle == NULL)                                                             /* check handle */
    {
        return 2;                                                                   /* return error */
    }
    if (handle->debug_print == NULL)                                                /* check debug_print */
    {
        return 3;                                                                   /* return error */
    }
    if (handle->iic_init == NULL)                                                   /* check iic_init */
    {
        handle->debug_print("hdc302x: iic_init is null.\n");                        /* iic_init is null */
       
        return 3;                                                                   /* return error */
    }
    if (handle->iic_deinit == NULL)                                                 /* check iic_deinit */
    {
        handle->debug_print("hdc302x: iic_deinit is null.\n");                      /* iic_deinit is null */
       
        return 3;                                                                   /* return error */
    }
    if (handle->iic_read_address16 == NULL)                                         /* check iic_read_address16 */
    {
        handle->debug_print("hdc302x: iic_read_address16 is null.\n");              /* iic_read_address16 is null */
       
        return 3;                                                                   /* return error */
    }
    if (handle->iic_write_address16 == NULL)                                        /* check iic_write_address16 */
    {
        handle->debug_print("hdc302x: iic_write_address16 is null.\n");             /* iic_write_address16 is null */
       
        return 3;                                                                   /* return error */
    }
    if (handle->delay_ms == NULL)                                                   /* check delay_ms */
    {
        handle->debug_print("hdc302x: delay_ms is null.\n");                        /* delay_ms is null */
       
        return 3;                                                                   /* return error */
    }
    
    if (handle->iic_init() != 0)                                                    /* iic init */
    {
        handle->debug_print("hdc302x: iic init failed.\n");                         /* iic init failed */
       
        return 1;                                                                   /* return error */
    }
    res = a_hdc302x_iic_read(handle, HDC302X_COMMAND_READ_ID, buf, 3);              /* get id */
    if (res != 0)                                                                   /* check result */
    {
        handle->debug_print("hdc302x: get id failed.\n");                           /* get id failed */
        
        return 1;                                                                   /* return error */
    }
    if (a_hdc302x_crc(buf, 2) != buf[2])                                            /* check crc */
    {
        handle->debug_print("hdc302x: crc check error.\n");                         /* crc check error */
        
        return 4;                                                                   /* return error */
    }
    id = (uint16_t)(((uint16_t)buf[0]) << 8) | buf[1];                              /* set id */
    if (id != 0x3000)                                                               /* check id */
    {
        handle->debug_print("hdc302x: id is invalid.\n");                           /* id is invalid */
        
        return 4;                                                                   /* return error */
    }
    res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_SOFT_RESET, NULL, 0);         /* soft reset */
    if (res != 0)                                                                   /* check result */
    {
        handle->debug_print("hdc302x: soft reset failed.\n");                       /* soft reset failed */
        
        return 5;                                                                   /* return error */
    }
    handle->delay_ms(5);                                                            /* delay 5 ms */
    handle->auto_mode = 0;                                                          /* init 0 */
    handle->low_power_mode = 0;                                                     /* init 0 */
    handle->mode = 0;                                                               /* init 0 */
    handle->inited = 1;                                                             /* flag finish initialization */
    
    return 0;                                                                       /* success return 0 */
}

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
uint8_t hdc302x_deinit(hdc302x_handle_t *handle)
{
    uint8_t res;
    
    if (handle == NULL)                                                            /* check handle */
    {
        return 2;                                                                  /* return error */
    }
    if (handle->inited != 1)                                                       /* check handle initialization */
    {
        return 3;                                                                  /* return error */
    }
    
    res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_SOFT_RESET, NULL, 0);        /* soft reset */
    if (res != 0)                                                                  /* check result */
    {
        handle->debug_print("hdc302x: soft reset failed.\n");                      /* soft reset failed */
        
        return 4;                                                                  /* return error */
    }
    if (handle->iic_deinit() != 0)                                                 /* iic deinit */
    {
        handle->debug_print("hdc302x: iic deinit failed.\n");                      /* iic deinit failed */
       
        return 1;                                                                  /* return error */
    }
    handle->inited = 0;                                                            /* flag close */
    
    return 0;                                                                      /* success return 0 */
}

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
uint8_t hdc302x_set_addr(hdc302x_handle_t *handle, hdc302x_address_t addr)
{
    if (handle == NULL)                      /* check handle */
    {
        return 2;                            /* return error */
    }
    
    handle->iic_addr = (uint8_t)addr;        /* set address */
    
    return 0;                                /* success return 0 */
}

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
uint8_t hdc302x_get_addr(hdc302x_handle_t *handle, hdc302x_address_t *addr)
{
    if (handle == NULL)                                   /* check handle */
    {
        return 2;                                         /* return error */
    }
    
    *addr = (hdc302x_address_t)(handle->iic_addr);        /* get address */
    
    return 0;                                             /* success return 0 */
}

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
uint8_t hdc302x_irq_handler(hdc302x_handle_t *handle)
{
    uint8_t res;
    uint8_t buf[3];
    uint16_t prev;
    
    if (handle == NULL)                                                              /* check handle */
    {
        return 2;                                                                    /* return error */
    }
    if (handle->inited != 1)                                                         /* check handle initialization */
    {
        return 3;                                                                    /* return error */
    }
    
    res = a_hdc302x_iic_read(handle, HDC302X_COMMAND_READ_STATUS, buf, 3);           /* get status */
    if (res != 0)                                                                    /* check result */
    {
        handle->debug_print("hdc302x: get status failed.\n");                        /* get status failed */
        
        return 1;                                                                    /* return error */
    }
    if (a_hdc302x_crc(buf, 2) != buf[2])                                             /* check crc */
    {
        handle->debug_print("hdc302x: crc check error.\n");                          /* crc check error */
        
        return 4;                                                                    /* return error */
    }
    prev = (uint16_t)(((uint16_t)buf[0]) << 8) | buf[1];                             /* set status */
    res = a_hdc302x_iic_write(handle, HDC302X_COMMAND_CLEAR_STATUS, NULL, 0);        /* clear status */
    if (res != 0)                                                                    /* check result */
    {
        handle->debug_print("hdc302x: clear status failed.\n");                      /* clear status failed */
        
        return 1;                                                                    /* return error */
    }
    
    if (prev != 0)                                                                   /* check status */
    {
        if ((prev & HDC302X_STATUS_OVERALL_ALERT) != 0)                              /* check overall alert */
        {
            if (handle->receive_callback != NULL)                                    /* not null */
            {
                handle->receive_callback(HDC302X_STATUS_OVERALL_ALERT);              /* run the callback */
            }
        }
        if ((prev & HDC302X_STATUS_HEATER) != 0)                                     /* check heater */
        {
            if (handle->receive_callback != NULL)                                    /* not null */
            {
                handle->receive_callback(HDC302X_STATUS_HEATER);                     /* run the callback */
            }
        }
        if ((prev & HDC302X_STATUS_RH_TRACKING_ALERT) != 0)                          /* check rh tracking alert */
        {
            if (handle->receive_callback != NULL)                                    /* not null */
            {
                handle->receive_callback(HDC302X_STATUS_RH_TRACKING_ALERT);          /* run the callback */
            }
        }
        if ((prev & HDC302X_STATUS_T_TRACKING_ALERT) != 0)                           /* check t tracking alert */
        {
            if (handle->receive_callback != NULL)                                    /* not null */
            {
                handle->receive_callback(HDC302X_STATUS_T_TRACKING_ALERT);           /* run the callback */
            }
        }
        if ((prev & HDC302X_STATUS_RH_HIGH_TRACKING_ALERT) != 0)                     /* check rh high tracking alert */
        {
            if (handle->receive_callback != NULL)                                    /* not null */
            {
                handle->receive_callback(HDC302X_STATUS_RH_HIGH_TRACKING_ALERT);     /* run the callback */
            }
        }
        if ((prev & HDC302X_STATUS_RH_LOW_TRACKING_ALERT) != 0)                      /* check rh low tracking alert */
        {
            if (handle->receive_callback != NULL)                                    /* not null */
            {
                handle->receive_callback(HDC302X_STATUS_RH_LOW_TRACKING_ALERT);      /* run the callback */
            }
        }
        if ((prev & HDC302X_STATUS_T_HIGH_TRACKING_ALERT) != 0)                      /* check t high tracking alert */
        {
            if (handle->receive_callback != NULL)                                    /* not null */
            {
                handle->receive_callback(HDC302X_STATUS_T_HIGH_TRACKING_ALERT);      /* run the callback */
            }
        }
        if ((prev & HDC302X_STATUS_T_LOW_TRACKING_ALERT) != 0)                       /* check t low tracking alert */
        {
            if (handle->receive_callback != NULL)                                    /* not null */
            {
                handle->receive_callback(HDC302X_STATUS_T_LOW_TRACKING_ALERT);       /* run the callback */
            }
        }
        if ((prev & HDC302X_STATUS_DEVICE_RESET_DETECTED) != 0)                      /* check device reset detected */
        {
            if (handle->receive_callback != NULL)                                    /* not null */
            {
                handle->receive_callback(HDC302X_STATUS_DEVICE_RESET_DETECTED);      /* run the callback */
            }
        }
        if ((prev & HDC302X_STATUS_CHECKSUM_VERY) != 0)                              /* check checksum very */
        {
            if (handle->receive_callback != NULL)                                    /* not null */
            {
                handle->receive_callback(HDC302X_STATUS_CHECKSUM_VERY);              /* run the callback */
            }
        }
    }
    
    return 0;                                                                        /* success return 0 */
}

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
                                                    float humidity_percentage, uint16_t *reg)
{
    uint16_t temperature;
    uint16_t humidity;
    
    if (handle == NULL)                                                             /* check handle */
    {
        return 2;                                                                   /* return error */
    }
    if (handle->inited != 1)                                                        /* check handle initialization */
    {
        return 3;                                                                   /* return error */
    }
    
    humidity = (uint16_t)(humidity_percentage / 100.0f * 65535.0f);                 /* convert humidity */
    temperature = (uint16_t)((temperature_deg + 45.0f) / 175.0f * 65535.0f);        /* convert temperature */
    *reg = (humidity >> 9) << 9 | (temperature >> 7);                               /* convert real data to register data */
    
    return 0;                                                                       /* success return 0 */
}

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
                                                float *temperature_deg, float *humidity_percentage)
{
    uint16_t temperature;
    uint16_t humidity;
    
    if (handle == NULL)                                                         /* check handle */
    {
        return 2;                                                               /* return error */
    }
    if (handle->inited != 1)                                                    /* check handle initialization */
    {
        return 3;                                                               /* return error */
    }
    
    humidity = reg >> 9;                                                        /* convert humidity */
    humidity = humidity << 9;                                                   /* convert humidity */
    temperature = reg << 7;                                                     /* convert temperature */
    *temperature_deg = (float)(temperature) / 65535.0f * 175.0f - 45.0f;        /* convert temperature */
    *humidity_percentage = (float)(humidity) / 65535.0f * 100.0f;               /* convert humidity */
    
    return 0;                                                                   /* success return 0 */
}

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
                                           uint8_t humidity_symbol, float humidity_percentage, uint16_t *reg)
{
    uint16_t temperature;
    uint16_t humidity;
    uint8_t temperature_reg8;
    uint8_t humidity_reg8;
    
    if (handle == NULL)                                                             /* check handle */
    {
        return 2;                                                                   /* return error */
    }
    if (handle->inited != 1)                                                        /* check handle initialization */
    {
        return 3;                                                                   /* return error */
    }
    
    humidity = (uint16_t)(humidity_percentage / 100.0f * 65535.0f);                 /* convert humidity */
    temperature = (uint16_t)((temperature_deg + 45.0f) / 175.0f * 65535.0f);        /* convert temperature */
    temperature_reg8 = (temperature >> 6) & 0x7F;                                   /* convert temperature */
    if (temperature_symbol != 0)                                                    /* positive */
    {
        temperature_reg8 |= 1 << 7;                                                 /* set sign */
    }
    humidity_reg8 = (humidity >> 7) & 0x7F;                                         /* convert humidity */
    if (humidity_symbol != 0)                                                       /* positive */
    {
        humidity_reg8 |= 1 << 7;                                                    /* set sign */
    }
    *reg = ((uint16_t)humidity_reg8) << 8 | temperature_reg8;                       /* set reg */
    
    return 0;                                                                       /* success return 0 */
}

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
                                       uint8_t *humidity_symbol, float *humidity_percentage)
{
    uint8_t temperature_reg8;
    uint8_t humidity_reg8;
    uint16_t temperature;
    uint16_t humidity;
    
    if (handle == NULL)                                                         /* check handle */
    {
        return 2;                                                               /* return error */
    }
    if (handle->inited != 1)                                                    /* check handle initialization */
    {
        return 3;                                                               /* return error */
    }
    
    temperature_reg8 = reg & 0xFF;                                              /* set temperature */
    if ((temperature_reg8 >> 7) != 0)                                           /* check sign */
    {
        *temperature_symbol = 1;                                                /* set 1 */
    }
    else
    {
        *temperature_symbol = 0;                                                /* set 0 */
    }
    temperature_reg8 &= ~(1 << 7);                                              /* clear symbol */
    humidity_reg8 = (reg >> 8) & 0xFF;                                          /* set humidity */
    if ((humidity_reg8 >> 7) != 0)                                              /* check sign */
    {
        *humidity_symbol = 1;                                                   /* set 1 */
    }
    else
    {
        *humidity_symbol = 0;                                                   /* set 0 */
    }
    humidity_reg8 &= ~(1 << 7);                                                 /* clear symbol */
    temperature = temperature_reg8 << 6;                                        /* convert temperature */
    temperature |= 1 << 14;                                                     /* set temperature */
    humidity = humidity_reg8 << 7;                                              /* convert humidity */
    *temperature_deg = (float)(temperature) / 65535.0f * 175.0f - 45.0f;        /* convert temperature */
    *humidity_percentage = (float)(humidity) / 65535.0f * 100.0f;               /* convert humidity */
    
    return 0;                                                                   /* success return 0 */
}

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
uint8_t hdc302x_set_reg(hdc302x_handle_t *handle, uint16_t command, uint8_t *buf, uint16_t len)
{
    if (handle == NULL)                                             /* check handle */
    {
        return 2;                                                   /* return error */
    }
    if (handle->inited != 1)                                        /* check handle initialization */
    {
        return 3;                                                   /* return error */
    }
    
    if (a_hdc302x_iic_write(handle, command, buf, len) != 0)        /* write data */
    {
        return 1;                                                   /* return error */
    }
    
    return 0;                                                       /* success return 0 */
}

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
uint8_t hdc302x_get_reg(hdc302x_handle_t *handle, uint16_t command, uint8_t *buf, uint16_t len)
{
    if (handle == NULL)                                            /* check handle */
    {
        return 2;                                                  /* return error */
    }
    if (handle->inited != 1)                                       /* check handle initialization */
    {
        return 3;                                                  /* return error */
    }

    if (a_hdc302x_iic_read(handle, command, buf, len) != 0)        /* read data */
    {
        return 1;                                                  /* return error */
    }
    
    return 0;                                                      /* success return 0 */
}

/**
 * @brief      get chip's information
 * @param[out] *info pointer to a hdc302x info structure
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL
 * @note       none
 */
uint8_t hdc302x_info(hdc302x_info_t *info)
{
    if (info == NULL)                                               /* check handle */
    {
        return 2;                                                   /* return error */
    }
    
    memset(info, 0, sizeof(hdc302x_info_t));                        /* initialize hdc302x info structure */
    strncpy(info->chip_name, CHIP_NAME, 32);                        /* copy chip name */
    strncpy(info->manufacturer_name, MANUFACTURER_NAME, 32);        /* copy manufacturer name */
    strncpy(info->interface, "IIC", 8);                             /* copy interface name */
    info->supply_voltage_min_v = SUPPLY_VOLTAGE_MIN;                /* set minimal supply voltage */
    info->supply_voltage_max_v = SUPPLY_VOLTAGE_MAX;                /* set maximum supply voltage */
    info->max_current_ma = MAX_CURRENT;                             /* set maximum current */
    info->temperature_max = TEMPERATURE_MAX;                        /* set minimal temperature */
    info->temperature_min = TEMPERATURE_MIN;                        /* set maximum temperature */
    info->driver_version = DRIVER_VERSION;                          /* set driver version */
    
    return 0;                                                       /* success return 0 */
}
