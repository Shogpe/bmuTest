#ifndef CONFIG_H
#define CONFIG_H

#include "singleton.h"

class QString;
class QStringList;
class QSettings;
/**
 * 用于读写配置文件:
 * 1. config: 存储配置的信息，例如数据库信息，QSS 文件的路径
 */
class Config {
    SINGLETON(Config)

   public:
    // 数据库信息
    QString getIOType() const;  // IO 类型 BMU3,BMU4
   private:
    QSettings *settings;
};

#endif  // CONFIG_H
