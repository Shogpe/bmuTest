#pragma once
#include "md5.h"
#include "stdbool.h"
#ifdef __cplusplus
extern "C" {
#endif

bool check_encrypt(const char* buf, int size, const uint8_t* encrypt);

void encrypt(const char* buf, int size, uint8_t* encryptd);

#ifdef __cplusplus
}
#endif
