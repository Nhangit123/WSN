#include "net.h"
uint8_t calculate_check_sum(NetFrame_t frame) {
   uint8_t s = 0;
   s ^= frame.source_id;
   s ^= frame.dest_id;
   s ^= frame.type;
   s ^= frame.temp1;
   s ^= frame.hum1;
   s ^= frame.temp2;
   return s;
}
bool verify_check_sum(NetFrame_t frame) {
   uint8_t expected_checksum = calculate_check_sum(frame);
   return (expected_checksum == frame.end_of_frame);
}
