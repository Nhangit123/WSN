/*
 * monitor.h
 *
 *  Created on: Jan 10, 2026
 *      Author: Nhan
 */

#ifndef INC_MONITOR_H_
#define INC_MONITOR_H_

#include "main.h"
#include "net.h"
extern UART_HandleTypeDef huart1;
#define UART_FOR_MONITOR huart1
void uart_print_frame( NetFrame_t *f, bool valid );
#endif /* INC_MONITOR_H_ */
