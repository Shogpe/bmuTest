#include "config.h"

#include <QSettings>
#include <QString>
#include <QStringList>
Config::Config() {
    settings = new QSettings("config.ini", QSettings::IniFormat);  // 配置文件路径
}

Config::~Config() { delete settings; }

QString Config::getIOType() const { return settings->value("test/io_type", "BMU3").toString(); }
