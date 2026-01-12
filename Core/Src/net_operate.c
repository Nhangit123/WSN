#include "net_operate.h"
#include "doamdat.h"
void gateway_send_broadcast_to_take_data()
{
    frame_broadcast.source_id = GATEWAY_ID; // Gateway ID
    frame_broadcast.dest_id = ALL_NODE_ID;  // Broadcast ID
    frame_broadcast.type = BROADCAST_TAKE_DATA;
    frame_broadcast.end_of_frame = calculate_check_sum(frame_broadcast);
    LoRa_transmit(&myLoRa, (uint8_t *)&frame_broadcast, NUMBER_OF_RECEIVE_BYTE, TIMEOUT_BROADCAST);
    // lora_send_success = 1;
}
void send_data_to_gateway(Node_t *node)
{
    float temp1, hum1, hum2;
    SHT31_Read(&temp1, &hum1);
    hum2 = read_doamdat();
    frame_send.source_id = node->node_id; // Use node's ID as source ID
    frame_send.dest_id = GATEWAY_ID;      // Gateway ID
    frame_send.type = DATA_MESSAGE;
    // Fill payload with actual data
    frame_send.temp1 = (uint8_t)temp1; // Example temperature
    frame_send.hum1 = (uint8_t)hum1;  // Example humidity
    frame_send.temp2 = (uint8_t)hum2; // Example temperature
    frame_send.end_of_frame = calculate_check_sum(frame_send);
    lora_send_success = LoRa_transmit(&myLoRa, (uint8_t *)&frame_send, NUMBER_OF_RECEIVE_BYTE, TIMEOUT_BROADCAST);
}
bool check_take_data_request(NetFrame_t *frame)
{
    receive_data_from_gateway(frame);
    if (frame->type == BROADCAST_TAKE_DATA)
    {
        return true;
    }
    else
    {
        return false;
    }
}
void take_data_from_node(NetFrame_t *frame_receive_from_node)
{
    if (frame_receive_from_node->type == DATA_MESSAGE)
    {
        // ... phần bạn đang đọc payload
        temp1 = frame_receive_from_node->temp1;
        hum1 = frame_receive_from_node->hum1;
        temp2 = frame_receive_from_node->temp2;

        // >>> Thêm: đánh dấu đã thấy data cho ID này
        uint8_t sid = frame_receive_from_node->source_id;
        if (sid >= 1 && sid <= MAX_NODE_ID)
        {
            data_seen[sid] = 1;
        }
    }
    else if (frame_receive_from_node->type == JOIN_REQUEST)
    {
        // add_new_node_to_network(frame_receive_from_node->source_id);
    }
}
