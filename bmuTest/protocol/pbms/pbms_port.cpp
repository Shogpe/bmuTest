#include "pbms_port.h"
#define WAIT_EOI 1  //等待停止位
#define WAIT_SOI 0  //等待起始位

int check_packet(prot_config_t* drv, QByteArray data) {
    static int frame_state = WAIT_SOI;

    for (int i = 0; i < data.length(); i++) {
        switch (frame_state) {
        case WAIT_EOI:  //等待停止位
            if (data.at(i) == PBMS_COM_FRAME_EOI) {
                frame_state                  = WAIT_SOI;
                drv->rx_buf_[drv->rx_len_++] = data.at(i);
                //获取到完整帧，处理一下
                return 1;
            } else {
                drv->rx_buf_[drv->rx_len_++] = data.at(i);
            }
            //长度过长则舍弃
            if (drv->rx_len_ > PBMS_COM_MAX_LEN) {
                frame_state = WAIT_SOI;
            }
            break;

        default:  //等待起始位
            if (data.at(i) == PBMS_COM_FRAME_SOI) {
                frame_state                  = WAIT_EOI;
                drv->rx_len_                 = 0;
                drv->rx_buf_[drv->rx_len_++] = data.at(i);
            }
            break;
        }
    }
    return 0;
}
