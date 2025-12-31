/*
 * sht31.h
 *
 *  Created on: Nov 29, 2025
 *      Author: Nhan
 */

#ifndef INC_SHT31_H_
#define INC_SHT31_H_

#define ADDR_OF_SENSOR 0x44 //Pin 2 connect to Vss
#define ADDR_OF_SENSOR_WRITE (ADDR_OF_SENSOR<<1)
#define ADDR_OF_SENSOR_READ ((ADDR_OF_SENSOR << 1) | 1)
#define MEASUREMENT_COMMAND_MSB_MEDIUM_REPEAT 0X2C
#define MEASUREMENT_COMMAND_LSB_MEDIUM_REPEAT 0X0D
#define MEDIUM_REPEAT_TIME 50


#include "stm32f1xx.h"
#include "stdint.h"

void SHT31_Read(float *temperature, float *humidity);
extern I2C_HandleTypeDef hi2c1;
extern uint8_t data[6];


#endif /* INC_SHT31_H_ */
