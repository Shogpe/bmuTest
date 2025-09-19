/****************************************************************************
** Meta object code from reading C++ file 'ctrlpowersource.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.10)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../bmuTest/views/ctrlpowersource.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'ctrlpowersource.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.10. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_CtrlPowerSource_t {
    QByteArrayData data[12];
    char stringdata0[100];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_CtrlPowerSource_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_CtrlPowerSource_t qt_meta_stringdata_CtrlPowerSource = {
    {
QT_MOC_LITERAL(0, 0, 15), // "CtrlPowerSource"
QT_MOC_LITERAL(1, 16, 6), // "LogMsg"
QT_MOC_LITERAL(2, 23, 0), // ""
QT_MOC_LITERAL(3, 24, 3), // "msg"
QT_MOC_LITERAL(4, 28, 5), // "error"
QT_MOC_LITERAL(5, 34, 8), // "LogClear"
QT_MOC_LITERAL(6, 43, 15), // "commStatChanged"
QT_MOC_LITERAL(7, 59, 4), // "stat"
QT_MOC_LITERAL(8, 64, 5), // "setId"
QT_MOC_LITERAL(9, 70, 1), // "i"
QT_MOC_LITERAL(10, 72, 13), // "setVoltConfig"
QT_MOC_LITERAL(11, 86, 13) // "setCurrConfig"

    },
    "CtrlPowerSource\0LogMsg\0\0msg\0error\0"
    "LogClear\0commStatChanged\0stat\0setId\0"
    "i\0setVoltConfig\0setCurrConfig"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_CtrlPowerSource[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       6,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       3,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    2,   44,    2, 0x06 /* Public */,
       5,    0,   49,    2, 0x06 /* Public */,
       6,    1,   50,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       8,    1,   53,    2, 0x0a /* Public */,
      10,    1,   56,    2, 0x0a /* Public */,
      11,    1,   59,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::QString, QMetaType::Int,    3,    4,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Bool,    7,

 // slots: parameters
    QMetaType::Void, QMetaType::Int,    9,
    QMetaType::Void, QMetaType::Double,    9,
    QMetaType::Void, QMetaType::Double,    9,

       0        // eod
};

void CtrlPowerSource::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<CtrlPowerSource *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->LogMsg((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2]))); break;
        case 1: _t->LogClear(); break;
        case 2: _t->commStatChanged((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 3: _t->setId((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 4: _t->setVoltConfig((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 5: _t->setCurrConfig((*reinterpret_cast< double(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (CtrlPowerSource::*)(QString , int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CtrlPowerSource::LogMsg)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (CtrlPowerSource::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CtrlPowerSource::LogClear)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (CtrlPowerSource::*)(bool );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CtrlPowerSource::commStatChanged)) {
                *result = 2;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject CtrlPowerSource::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_CtrlPowerSource.data,
    qt_meta_data_CtrlPowerSource,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *CtrlPowerSource::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CtrlPowerSource::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CtrlPowerSource.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int CtrlPowerSource::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 6)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 6;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 6)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 6;
    }
    return _id;
}

// SIGNAL 0
void CtrlPowerSource::LogMsg(QString _t1, int _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void CtrlPowerSource::LogClear()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void CtrlPowerSource::commStatChanged(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
