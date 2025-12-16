/****************************************************************************
** Meta object code from reading C++ file 'diarymanager.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.17)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../src/managers/diarymanager.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'diarymanager.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.17. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_DiaryManager_t {
    QByteArrayData data[12];
    char stringdata0[94];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_DiaryManager_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_DiaryManager_t qt_meta_stringdata_DiaryManager = {
    {
QT_MOC_LITERAL(0, 0, 12), // "DiaryManager"
QT_MOC_LITERAL(1, 13, 10), // "entryAdded"
QT_MOC_LITERAL(2, 24, 0), // ""
QT_MOC_LITERAL(3, 25, 5), // "Entry"
QT_MOC_LITERAL(4, 31, 5), // "entry"
QT_MOC_LITERAL(5, 37, 12), // "entryUpdated"
QT_MOC_LITERAL(6, 50, 12), // "entryDeleted"
QT_MOC_LITERAL(7, 63, 2), // "id"
QT_MOC_LITERAL(8, 66, 8), // "tagAdded"
QT_MOC_LITERAL(9, 75, 3), // "Tag"
QT_MOC_LITERAL(10, 79, 3), // "tag"
QT_MOC_LITERAL(11, 83, 10) // "tagRemoved"

    },
    "DiaryManager\0entryAdded\0\0Entry\0entry\0"
    "entryUpdated\0entryDeleted\0id\0tagAdded\0"
    "Tag\0tag\0tagRemoved"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_DiaryManager[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       5,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       5,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    1,   39,    2, 0x06 /* Public */,
       5,    1,   42,    2, 0x06 /* Public */,
       6,    1,   45,    2, 0x06 /* Public */,
       8,    1,   48,    2, 0x06 /* Public */,
      11,    1,   51,    2, 0x06 /* Public */,

 // signals: parameters
    QMetaType::Void, 0x80000000 | 3,    4,
    QMetaType::Void, 0x80000000 | 3,    4,
    QMetaType::Void, QMetaType::Int,    7,
    QMetaType::Void, 0x80000000 | 9,   10,
    QMetaType::Void, 0x80000000 | 9,   10,

       0        // eod
};

void DiaryManager::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<DiaryManager *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->entryAdded((*reinterpret_cast< const Entry(*)>(_a[1]))); break;
        case 1: _t->entryUpdated((*reinterpret_cast< const Entry(*)>(_a[1]))); break;
        case 2: _t->entryDeleted((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 3: _t->tagAdded((*reinterpret_cast< const Tag(*)>(_a[1]))); break;
        case 4: _t->tagRemoved((*reinterpret_cast< const Tag(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (DiaryManager::*)(const Entry & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DiaryManager::entryAdded)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (DiaryManager::*)(const Entry & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DiaryManager::entryUpdated)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (DiaryManager::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DiaryManager::entryDeleted)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (DiaryManager::*)(const Tag & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DiaryManager::tagAdded)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (DiaryManager::*)(const Tag & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DiaryManager::tagRemoved)) {
                *result = 4;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject DiaryManager::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_DiaryManager.data,
    qt_meta_data_DiaryManager,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *DiaryManager::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *DiaryManager::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_DiaryManager.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int DiaryManager::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 5)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 5;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 5)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 5;
    }
    return _id;
}

// SIGNAL 0
void DiaryManager::entryAdded(const Entry & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void DiaryManager::entryUpdated(const Entry & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void DiaryManager::entryDeleted(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void DiaryManager::tagAdded(const Tag & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void DiaryManager::tagRemoved(const Tag & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
