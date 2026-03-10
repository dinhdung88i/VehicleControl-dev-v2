#include "iBus.h"

// Transiever Variables
int8_t iBus_FSM_Parse(IBus_FSM_t *ibus, uint8_t byte) {
    switch (ibus->state) {
        case STATE_WAIT_HEADER_1:
            if (byte == 0x20) {
				ibus->byte_idx = 0;
				ibus->check_sum = 0xFFFF;
				ibus->buffer[ibus->byte_idx++] = byte;
				ibus->check_sum -= byte;
				ibus->state = STATE_WAIT_HEADER_2;
            }
            break;

        case STATE_WAIT_HEADER_2:
            if (byte == 0x40) {
                ibus->buffer[ibus->byte_idx++] = byte;
				ibus->check_sum -= byte;
				ibus->state = STATE_RECEIVING;
            } else {
                ibus->state = STATE_WAIT_HEADER_1; // Sai header, quay lại từ đầu
            }
            break;

        case STATE_RECEIVING:
            ibus->buffer[ibus->byte_idx++] = byte;
            ibus->check_sum -= byte;
            if (ibus->byte_idx >= 30) { // Đã nhận xong 28 byte dữ liệu kênh
                ibus->state = STATE_CHECKSUM_1;
            }
            break;

        case STATE_CHECKSUM_1:
		    ibus->buffer[ibus->byte_idx++] = byte;
		    if(byte == (ibus->check_sum & 0xff)) ibus->state = STATE_CHECKSUM_2;
			else ibus->state = STATE_WAIT_HEADER_1 ;
            break;

        case STATE_CHECKSUM_2:
            ibus->buffer[ibus->byte_idx++] = byte;
			if(byte == (ibus->check_sum >> 8))
			{
				memcpy(&ibus->data,ibus->buffer,32);
			}
            // Reset về trạng thái chờ gói tin tiếp theo
            ibus->state = STATE_WAIT_HEADER_1;
            return 1; // Gói tin hợp lệ đã được xử lý
            break;
        default:
            ibus->state = STATE_WAIT_HEADER_1;
            break;
    }
    return 0; // Gói tin chưa hoàn chỉnh hoặc không hợp lệ
}


