/*
 * doamdat.c
 *
 *  Created on: Dec 11, 2025
 *      Author: Nhan
 */
#include"doamdat.h"
float read_doamdat(void)
{
    HAL_ADC_Start(&hadc1);

    if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK)
    {
        uint32_t raw = HAL_ADC_GetValue(&hadc1);          // 0..4095
        HAL_ADC_Stop(&hadc1);

        float percent = (raw * 100.0f) / 4095.0f;        // fix lỗi int-division
        return percent;
    }

    HAL_ADC_Stop(&hadc1);
    return -1.0f; // lỗi đọc
}

