/*
 * monitor.c
 *
 *  Created on: Jan 10, 2026
 *      Author: Nhan
 */

#include "monitor.h"
void uart_print_frame(NetFrame_t *f, bool valid)
{
    char buf[128];

    int len = snprintf(buf, sizeof(buf),
        "Frame %s: SrcID=%u, DestID=%u, Type=%u, Temp1=%u, Hum1=%u, Hum2=%u\r\n",
        valid ? "VALID" : "INVALID",
        f->source_id, f->dest_id, f->type, f->temp1, f->hum1, f->temp2);

    if (len > 0) {
        if (len > (int)sizeof(buf)) len = sizeof(buf);
        HAL_UART_Transmit(&UART_FOR_MONITOR, (uint8_t*)buf, (uint16_t)len, 100);
    }
}
