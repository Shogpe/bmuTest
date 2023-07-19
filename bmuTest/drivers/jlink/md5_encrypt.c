#include "md5_encrypt.h"
#include "md5.h"

bool check_encrypt(const char* buf, int size, const uint8_t* encrypt) {
  if (!encrypt || !buf)
    return false;
  const char salt[16] = "9l?7(|k}]{0UpYh*";
  MD5Context md5;
  md5Init(&md5);
  uint32_t* t = (uint32_t*)encrypt;
  md5Update(&md5, (uint8_t*)t, sizeof(uint32_t));
  md5Update(&md5, (uint8_t*)buf, size);
  md5Update(&md5, (uint8_t*)salt, sizeof(salt));
  md5Update(&md5, (uint8_t*)buf, size);
  md5Finalize(&md5);
  for (int i = sizeof(uint32_t); i < 16; i++) {
    if (md5.digest[i] != encrypt[i])
      return false;  // 02x前需要加上 %
  }
  return true;
}
// in buf and size
// out encryptd
void encrypt(const char* buf, int size, uint8_t* encryptd) {
    if (!encryptd)
        return;
    const char salt[16] = "9l?7(|k}]{0UpYh*";
    MD5Context md5;
    md5Init(&md5);
    uint32_t t = time(NULL);
    md5Update(&md5, (uint8_t*)&t, sizeof(t));
    md5Update(&md5, (uint8_t*)buf, size);
    md5Update(&md5, (uint8_t*)salt, sizeof(salt));
    md5Update(&md5, (uint8_t*)buf, size);
    md5Finalize(&md5);
    memcpy(encryptd, md5.digest, 16);
    memcpy(encryptd, (uint8_t*)&t, sizeof(t));
}
