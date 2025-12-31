/*
 * sht31.c
 *
 *  Created on: Nov 29, 2025
 *      Author: Nhan
 */
#include "sht31.h"


void SHT31_Read(float *temperature, float *humidity)
{
	uint8_t reset_cmd[2] = {0x30, 0xA2};
	HAL_I2C_Master_Transmit(&hi2c1, ADDR_OF_SENSOR_WRITE, reset_cmd, 2, 50);
	HAL_Delay(10);

    uint8_t cmd_measure[2] = {MEASUREMENT_COMMAND_MSB_MEDIUM_REPEAT, MEASUREMENT_COMMAND_LSB_MEDIUM_REPEAT};


    HAL_I2C_Master_Transmit(&hi2c1, ADDR_OF_SENSOR_WRITE, cmd_measure, 2, 100);

    HAL_Delay(MEDIUM_REPEAT_TIME);




    HAL_I2C_Master_Receive(&hi2c1, ADDR_OF_SENSOR_READ, data, 6, 100);



    uint16_t ST  = ((uint16_t)data[0] << 8) | data[1];
    uint16_t SRH = ((uint16_t)data[3] << 8) | data[4];


    *temperature = -45 + 175 * ((float)ST / 65535.0f);
    *humidity    = 100 * ((float)SRH / 65535.0f);

}


