# Personal Diary Application

Система ведения личного дневника с тегами и поиском, реализованная на Qt6.

## Возможности

- ✅ Добавление, редактирование, удаление записей
- ✅ Поиск по тегам, дате, тексту
- ✅ Фильтрация по месяцу, настроению
- ✅ Визуализация активности (календарь записей)
- ✅ Экспорт и импорт дневника (JSON и TXT форматы)
- ✅ Отмена операций (Undo)

## Архитектура

### Сущности

- **User** — автор записей
- **Entry** — запись (текст, дата, теги)
- **Tag** — метка (настроение, тема)

### Менеджеры

- **DiaryManager** — управление записями и тегами, CRUD операции
- **SearchManager** — поиск с использованием паттерна Strategy
- **ExportManager** — импорт/экспорт данных

### Паттерны проектирования

- **Strategy** — разные стратегии поиска (по тегу, по дате, по тексту, по месяцу, по настроению)
- **Command** — отмена операций (AddEntryCommand, EditEntryCommand, DeleteEntryCommand)

### SOLID принципы

- **Single Responsibility** — каждый класс отвечает за одну задачу
- **Open/Closed** — легко добавлять новые стратегии поиска
- **Liskov Substitution** — стратегии поиска взаимозаменяемы
- **Interface Segregation** — четкие интерфейсы для команд и стратегий
- **Dependency Inversion** — зависимости от абстракций (SearchStrategy, Command)

## Требования

- Qt6 (Core, Widgets)
- CMake 3.16+
- C++17 компилятор

## Установка Qt6

### macOS (через Homebrew)

```bash
brew install qt@6
```

### Linux (Ubuntu/Debian)

```bash
sudo apt-get install qt6-base-dev qt6-tools-dev
```

### Windows

Скачайте и установите Qt6 с официального сайта: https://www.qt.io/download

## Сборка (qmake, Qt)

```bash
qmake DiaryApp.pro
make
```

На Windows (MinGW):
```bash
qmake DiaryApp.pro
mingw32-make
```

## Сборка (альтернатива, CMake)

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

**Примечание для macOS:** Если CMake не находит Qt6, убедитесь, что Qt6 установлен через Homebrew. CMakeLists.txt автоматически настроен для поиска Qt6 в стандартных местах Homebrew (`/opt/homebrew/opt/qt`).

## Запуск

```bash
./DiaryApp
```

или

```bash
./build/DiaryApp
```

## Использование

### Добавление записи

1. Нажмите кнопку "Добавить" или выберите Файл → Добавить запись
2. Введите текст записи
3. Выберите дату и время
4. Добавьте тег (Тема)
5. Нажмите OK

### Редактирование записи

1. Выберите запись из списка
2. Нажмите кнопку "Редактировать"
3. Внесите изменения
4. Нажмите OK

### Удаление записи

1. Выберите запись из списка
2. Нажмите кнопку "Удалить"
3. Подтвердите удаление

### Поиск

- Выберите тип поиска (По тексту, По тегу, По дате)
- Введите запрос в поле поиска
- Нажмите "Найти" или Enter

### Фильтрация

- **По месяцу**: выберите месяц из выпадающего списка

### Календарь

- Даты с записями подсвечены синим цветом
- Клик по дате отфильтрует записи по выбранной дате

### Экспорт/Импорт

- **Экспорт**: File → Export... → выберите формат (JSON или TXT)
- **Импорт**: File → Import... → выберите файл для импорта

### Отмена операций

- Нажмите кнопку "Undo" для отмены последней операции

## Структура проекта

```
.
├── CMakeLists.txt
├── README.md
└── src/
    ├── main.cpp
    ├── models/
    │   ├── user.h/cpp
    │   ├── entry.h/cpp
    │   └── tag.h/cpp
    ├── managers/
    │   ├── diarymanager.h/cpp
    │   ├── searchmanager.h/cpp
    │   └── exportmanager.h/cpp
    ├── commands/
    │   ├── command.h/cpp
    │   ├── addentrycommand.h/cpp
    │   ├── editentrycommand.h/cpp
    │   └── deleteentrycommand.h/cpp
    └── ui/
        ├── mainwindow.h/cpp
        ├── entryeditor.h/cpp
        └── calendarvidget.h/cpp
```

## Форматы данных

### JSON формат

```json
[
  {
    "id": 1,
    "text": "Текст записи",
    "date": "2024-01-15T10:30:00",
    "tags": [
      {
        "name": "Happy",
        "type": 0,
        "color": "#0000ff"
      }
    ]
  }
]
```

### TXT формат

```
=== Entry #1 ===
Date: 15.01.2024 10:30
Tags: Happy, Work

Текст записи

---
```

## Лицензия

Учебный проект для курсовой работы.

