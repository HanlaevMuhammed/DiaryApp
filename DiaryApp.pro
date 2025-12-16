QT += core widgets

CONFIG += c++17

TARGET = DiaryApp
TEMPLATE = app

isEmpty(PWD): PWD = $$_FILE_PWD_

SOURCES += $$PWD/src/main.cpp
SOURCES += $$PWD/src/models/user.cpp
SOURCES += $$PWD/src/models/entry.cpp
SOURCES += $$PWD/src/models/tag.cpp
SOURCES += $$PWD/src/managers/searchmanager.cpp
SOURCES += $$PWD/src/managers/exportmanager.cpp
SOURCES += $$PWD/src/managers/diarymanager.cpp
SOURCES += $$PWD/src/commands/command.cpp
SOURCES += $$PWD/src/commands/addentrycommand.cpp
SOURCES += $$PWD/src/commands/editentrycommand.cpp
SOURCES += $$PWD/src/commands/deleteentrycommand.cpp
SOURCES += $$PWD/src/ui/mainwindow.cpp
SOURCES += $$PWD/src/ui/entryeditor.cpp
SOURCES += $$PWD/src/ui/calendarvidget.cpp

HEADERS += $$PWD/src/models/user.h
HEADERS += $$PWD/src/models/entry.h
HEADERS += $$PWD/src/models/tag.h
HEADERS += $$PWD/src/managers/searchmanager.h
HEADERS += $$PWD/src/managers/exportmanager.h
HEADERS += $$PWD/src/managers/diarymanager.h
HEADERS += $$PWD/src/commands/command.h
HEADERS += $$PWD/src/commands/addentrycommand.h
HEADERS += $$PWD/src/commands/editentrycommand.h
HEADERS += $$PWD/src/commands/deleteentrycommand.h
HEADERS += $$PWD/src/ui/mainwindow.h
HEADERS += $$PWD/src/ui/entryeditor.h
HEADERS += $$PWD/src/ui/calendarvidget.h

INCLUDEPATH += $$PWD/src

CONFIG += sdk_no_version_check

macx {
    # Qt5 по умолчанию для OpenGL на macOS добавляет AGL.
    # Переопределяем набор библиотек OpenGL, чтобы он не использовал AGL.
    QMAKE_LIBS_OPENGL = -framework OpenGL

    QMAKE_MACOSX_DEPLOYMENT_TARGET = 10.15
}
