#ifndef NODE_CONF_H
#define NODE_CONF_H
#include "mb_tcp.h"
#define ARRAY_SIZE(array) (sizeof(array) / sizeof(array[0]))
#ifdef  __cplusplus
extern "C" {
#endif

extern MB_NODE cmu_config[];
extern const int cmu_config_len;
extern MB_NODE bms_config[];
extern const int bms_config_len;

#ifdef  __cplusplus
}
#endif
#endif // NODE_CONF_H
