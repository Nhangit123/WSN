#include "net_variable.h"
void return_id_to_reuse_list(uint8_t id)
{
    id_list.id_reuse[id_list.count_number_id_reuse] = id;
    id_list.count_number_id_reuse++;
}
void remove_node(uint8_t id)
{
    return_id_to_reuse_list(id);
}
void add_new_node_to_network(uint8_t new_node_id)
{
    uint8_t new_id = give_id_to_new_node();        // cấp ID 1..MAX
    if (new_id == 0) return;                       // hết ID

    // đánh dấu dùng ID này
    id_in_use[new_id] = 1;
    id_available[new_id] = 0;
    number_of_node++;

    // Gửi JOIN_ACCEPT đích danh tới UID của node
    frame_accept.source_id = GATEWAY_ID;
    frame_accept.dest_id   = new_node_id;                  // <<< RẤT QUAN TRỌNG
    frame_accept.type      = JOIN_ACCEPT;

    // Payload: gói ID được cấp cho node
    frame_accept.temp1 = new_id;

    frame_accept.end_of_frame = calculate_check_sum(frame_accept);
    LoRa_transmit(&myLoRa, (uint8_t*)&frame_accept, NUMBER_OF_RECEIVE_BYTE, TIMEOUT_BROADCAST);
}
