#include "net_start.h"
extern ID_List_t id_list;
void gateway_send_broadcast_to_create_id()
{
   frame_broadcast.source_id = GATEWAY_ID; // Gateway ID
   frame_broadcast.dest_id = ALL_NODE_ID; // Broadcast ID
   frame_broadcast.type = BROADCAST_NEW_NET;
   frame_broadcast.end_of_frame = calculate_check_sum(frame_broadcast);
   LoRa_transmit(&myLoRa, (uint8_t*)&frame_broadcast, NUMBER_OF_RECEIVE_BYTE, TIMEOUT_BROADCAST);
}
void gateway_send_broadcast_to_take_new_node()
{
   frame_broadcast.source_id = GATEWAY_ID; // Gateway ID
   frame_broadcast.dest_id = ALL_NODE_ID; // Broadcast ID
   frame_broadcast.type = BROADCAST_TAKE_NEW_NODE;
   frame_broadcast.end_of_frame = calculate_check_sum(frame_broadcast);
   LoRa_transmit(&myLoRa, (uint8_t*)&frame_broadcast, NUMBER_OF_RECEIVE_BYTE, TIMEOUT_BROADCAST);
}
void request_join(uint8_t id_of_new_node)
{
   frame_join.source_id = id_of_new_node; // Use node's ID as source ID
   frame_join.dest_id = GATEWAY_ID; // Gateway ID
   frame_join.type = JOIN_REQUEST;
   wait_to_send_to_gateway_at_start(id_of_new_node);
   LoRa_transmit(&myLoRa, (uint8_t*)&frame_join, NUMBER_OF_RECEIVE_BYTE, TIMEOUT_BROADCAST);
   lora_send_success = 1;
}
bool check_join_request(NetFrame_t frame)
{
   if (frame.type == JOIN_REQUEST)
   {
       return true;
   }
   else
   {
       return false;
   }
}
void reply_to_join_request(uint8_t new_node_id)
{
   uint8_t new_id = give_id_to_new_node();
   frame_accept.source_id = GATEWAY_ID; // Gateway ID
   frame_accept.dest_id = new_node_id;   // Destination ID (New Node)
   frame_accept.type = JOIN_ACCEPT;
   frame_accept.temp1 = new_id; // Send assigned ID in payload
   frame_accept.end_of_frame = calculate_check_sum(frame_accept);
   LoRa_transmit(&myLoRa, (uint8_t*)&frame_accept, NUMBER_OF_RECEIVE_BYTE, TIMEOUT_BROADCAST);
   lora_send_success = 1;
}
void process_join_accept(Node_t* node, NetFrame_t frame_received)
{
   node->node_id = frame_received.temp1;
}

