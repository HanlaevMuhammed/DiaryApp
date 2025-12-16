cmake_minimum_required(VERSION 3.16)
project(DiaryApp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Автоматический поиск Qt6 в стандартных местах (Homebrew на macOS)
if(APPLE)
    set(CMAKE_PREFIX_PATH "${CMAKE_PREFIX_PATH};/opt/homebrew/opt/qt;/opt/homebrew")
endif()

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

set(SOURCES
    src/main.cpp
    src/models/user.cpp
    src/models/entry.cpp
    src/models/tag.cpp
    src/managers/searchmanager.cpp
    src/managers/exportmanager.cpp
    src/managers/diarymanager.cpp
    src/commands/command.cpp
    src/commands/addentrycommand.cpp
    src/commands/editentrycommand.cpp
    src/commands/deleteentrycommand.cpp
    src/ui/mainwindow.cpp
    src/ui/entryeditor.cpp
    src/ui/calendarvidget.cpp
)

set(HEADERS
    src/models/user.h
    src/models/entry.h
    src/models/tag.h
    src/managers/searchmanager.h
    src/managers/exportmanager.h
    src/managers/diarymanager.h
    src/commands/command.h
    src/commands/addentrycommand.h
    src/commands/editentrycommand.h
    src/commands/deleteentrycommand.h
    src/ui/mainwindow.h
    src/ui/entryeditor.h
    src/ui/calendarvidget.h
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Добавляем директорию src в include пути
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/src)

target_link_libraries(${PROJECT_NAME} 
    Qt6::Core 
    Qt6::Widgets
)

