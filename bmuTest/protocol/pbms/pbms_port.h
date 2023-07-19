/*
 * @Descripttion:
 * @version:
 * @Author: Ganing
 * @Date: 2020-05-28 14:11:19
 * @LastEditors: Ganing
 * @LastEditTime: 2020-06-28 18:23:16
 */
#ifndef __PBMS_PORT_H_
#define __PBMS_PORT_H_
#include <stddef.h>
#include <stdint.h>
#include "pbms_prot.h"
#include <QByteArray>
#ifdef __cplusplus
extern "C" {
#endif

extern int check_packet(prot_config_t* drv, QByteArray data);
#ifdef __cplusplus
}
#endif
#endif  // __PBMS_DATA_H_
