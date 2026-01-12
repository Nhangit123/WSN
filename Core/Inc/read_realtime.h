/*
 * read_realtime.h
 *
 *  Created on: Jan 10, 2026
 *      Author: Nhan
 */

#ifndef INC_READ_REALTIME_H_
#define INC_READ_REALTIME_H_

#include "main.h"
#include "net.h"
extern RTC_HandleTypeDef hrtc;
void RTC_SetTimeDate_Once(void);
#endif /* INC_READ_REALTIME_H_ */
