#ifndef INC_NET_OPERATE_H_
#define INC_NET_OPERATE_H_
#include "net.h"
void gateway_send_broadcast_to_take_data();
void send_data_to_gateway(Node_t* node);
bool check_take_data_request(NetFrame_t* frame);
#endif
