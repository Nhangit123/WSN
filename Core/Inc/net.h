/*
 * net.h
 *
 *  Created on: Oct 27, 2025
 *      Author: Nhan
 */

#ifndef INC_NET_H_
#define INC_NET_H_
#include "stdio.h"
#include "stdbool.h"
#include "stm32f1xx.h"
#include "LoRa.h"
#include "stdint.h"
#include "sht31.h"
// Loại gói (đúng 1 byte)
#define JOIN_REQUEST               0x01
#define JOIN_ACCEPT                0x02
#define DATA_MESSAGE               0x03
#define ACK_MESSAGE                0x04
#define BROADCAST_NEW_NET          0x05
#define BROADCAST_TAKE_DATA        0x06
#define BROADCAST_TAKE_NEW_NODE    0x07   // cửa sổ chờ node join

// ID & kích thước khung (1 byte)
#define ALL_NODE_ID                0x08
#define GATEWAY_ID                 0x00
#define NUMBER_OF_RECEIVE_BYTE     7

// Thời gian (nên để 16-bit)


#define MISSED_CYCLES_BEFORE_RECLAIM  3    // lỡ 2 chu kỳ mới thu hồi
#define MAX_NODE_ID 20

extern LoRa myLoRa;

extern TIM_HandleTypeDef htim2;

extern volatile uint8_t new_data_arrived;
extern uint8_t uid;
extern uint8_t end_of_start;
extern uint8_t end_of_recieve_data;
extern uint8_t temp1;
extern uint8_t hum1;    
extern uint8_t temp2;
extern uint8_t lora_send_success;
extern uint8_t number_of_node;
typedef struct  NetConfig
{
    uint8_t net_id;
    uint8_t node_id;
} Node_t;

typedef struct  Frame
{
    uint8_t source_id;
    uint8_t dest_id;
    uint8_t type;
    uint8_t temp1;
    uint8_t hum1;
    uint8_t temp2;
    uint8_t end_of_frame;
} NetFrame_t;
typedef struct  id_list
{
    uint8_t id_reuse[8];
    uint8_t count_number_id_reuse;
    uint8_t count_number_id_not_use;
} ID_List_t;
extern ID_List_t id_list;
extern NetFrame_t frame_received;
extern NetFrame_t frame_send;
extern NetFrame_t frame_broadcast;
extern NetFrame_t frame_accept;
extern NetFrame_t frame_join;
extern uint8_t g_node_count;
extern uint8_t g_sample_period_ms;


Node_t New_node(uint8_t net_id, uint8_t node_id);
NetFrame_t New_frame();
void wait_to_send_to_gateway(uint8_t id);
void wait_to_send_to_gateway_at_start(uint8_t id);
void receive_data_from_gateway(NetFrame_t* frame_receive_from_gateway);
uint8_t give_id_to_new_node();
void reclaim_id(uint8_t id);
void start_data_window_clear_seen(void);
void end_data_window_reclaim_absent(void);
uint32_t get_UID_ID();
uint32_t time_wait_to_reply_gateway();
uint8_t calculate_check_sum(NetFrame_t frame);
void check_if_no_data_receive(uint8_t new_data_arrived);
void node_sleep_until_packet(void);

// GATEWAY
#define JOIN_WINDOW_MS          100000   // 1.5s chờ join lúc khởi động
#define DATA_WINDOW_MS          (g_sample_period_ms*60)   // 2.0s cho phase lấy dữ liệu
#define QUICK_JOIN_WINDOW_MS    5000   // 1.0s mời node mới sau chu kỳ data

#define TIMEOUT_BROADCAST          1000   // ms
#define TIME_WAIT_FOR_NEW_NODE     4000   // ms
// NODE
#define JOIN_ACCEPT_WAIT_MS      2000   // 0.4s chờ JOIN_ACCEPT sau khi gửi JOIN


#define MAX_NODE_ID              100
// ==== Trạng thái gateway ====
typedef enum {
  GW_BOOT_SEND_JOIN_BC = 0,  // phát mời join lúc khởi động
  GW_BOOT_JOIN_WINDOW,       // chờ JOIN_REQUEST trong 1s
  GW_RUN_SEND_TAKE_BC,       // phát yêu cầu gửi data
  GW_RUN_DATA_WINDOW,        // chờ DATA_MESSAGE trong 1s
  GW_RUN_SEND_TAKE_NEW_BC,   // phát mời node mới sau chu kỳ data
  GW_RUN_QUICK_JOIN_WINDOW   // chờ JOIN_REQUEST 1s
} gw_phase_t;

typedef enum {
  N_LISTEN = 0,            // nghe broadcast
  N_WAIT_ACCEPT,           // đã gửi JOIN_REQUEST, chờ JOIN_ACCEPT
  N_ACTIVE                 // đã có ID, chờ TAKE_DATA để gửi dữ liệu
} node_state_t;

extern uint8_t id_available[MAX_NODE_ID + 1];
extern uint8_t id_in_use[MAX_NODE_ID + 1];
extern uint8_t data_seen[MAX_NODE_ID + 1];
extern uint8_t missed_cycles[MAX_NODE_ID + 1];
#endif /* INC_NET_H_ */
