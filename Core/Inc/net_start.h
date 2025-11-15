#include "net.h"
#ifndef NET_START_H
#define NET_START_H
#include <stdint.h>
#include <stdbool.h>
#include "net.h"
void gateway_send_broadcast_to_create_id();
void gateway_send_broadcast_to_take_new_node();
void request_join(uint8_t id_of_new_node);
bool check_join_request(NetFrame_t frame);
void reply_to_join_request(uint8_t new_node_id);
void process_join_accept(Node_t* node, NetFrame_t frame_received);
#endif // NET_START_H
