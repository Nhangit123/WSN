/*
 * read_uid.h
 *
 *  Created on: Nov 9, 2025
 *      Author: Nhan
 */

#ifndef INC_READ_UID_H_
#define INC_READ_UID_H_
#define UID_BASE 0x1FFFF7E8UL  // STM32F1 UID base (3 words: +0, +4, +8)
#include "stdint.h"
uint8_t read_uid();

#endif /* INC_READ_UID_H_ */
