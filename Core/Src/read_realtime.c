/*
 * read_realtime.c
 *
 *  Created on: Jan 10, 2026
 *      Author: Nhan
 */
#include "read_realtime.h"

void RTC_SetTimeDate_Once(void)
{
        RTC_TimeTypeDef sTime = {0};
        RTC_DateTypeDef sDate = {0};

        // Set giờ: 12:00:00
        sTime.Hours = 12;
        sTime.Minutes = 0;
        sTime.Seconds = 0;
        HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BIN);

        // Set ngày: 10/01/2026 (Thứ 7 = Saturday)
        sDate.WeekDay = RTC_WEEKDAY_SATURDAY;
        sDate.Month   = RTC_MONTH_JANUARY;
        sDate.Date    = 10;
        sDate.Year    = 26; // chỉ lưu 2 số cuối
        HAL_RTC_SetDate(&hrtc, &sDate, RTC_FORMAT_BIN);
}


