/*
 * read_uid.c
 *
 *  Created on: Nov 9, 2025
 *      Author: Nhan
 */

#include"read_uid.h"

 uint8_t read_uid()
{
    uint32_t uid;
    uid = *(volatile uint32_t*)0x1FFFF7E8;
    
     return (uid >> 24) & 0xFF;

}

