# BigInt: сборка и Google Test через CMake

В проекте уже есть 34 теста в `tests/BigIntTests.cpp`. CMake собирает их
в отдельную программу `BigIntTests`, а CTest позволяет запускать все проверки
или выбирать их по названию. Демонстрационный `main.cpp` собирается отдельно
в программу `BigIntDemo`.

## Запуск через интерфейс Visual Studio 2026

1. Выбери **Файл -> Открыть -> Папка** и открой папку `task 1`, в которой
   находится корневой `CMakeLists.txt`.
2. Дождись завершения настройки CMake и выбери конфигурацию **x64-Debug**.
3. Для первого запуска выбери **Тест -> Запустить CTests для BigIntProject**.
   В проверенной конфигурации Visual Studio эта команда собирает CMake-проект,
   запускает 34 проверки и обновляет обнаружение тестовой программы.
   Результат виден в окне **Вывод**, канал **CMake**.
4. Открой **Тест -> Обозреватель тестов**. В нём должна появиться группа
   **BigIntTests (34)**. Раскрой её, чтобы увидеть отдельные проверки.
5. Нажми **Выполнить все тесты в представлении** на панели обозревателя.
   Проверенный результат: **34 пройдено, 0 не пройдено**.

После изменения кода используй **Сборка -> Собрать всё**, затем кнопку запуска
в обозревателе тестов. Пункт **Запустить CTests для BigIntProject** также можно
использовать для повторной сборки и запуска всех проверок.

Если обозреватель пуст и журнал упоминает только старый `BigIntDemo.exe`,
повтори шаг 3 и дождись завершения обнаружения. Нужная тестовая программа
для этой конфигурации находится в `out/build/x64-Debug/tests/BigIntTests.exe`.
Меню **Запустить Build Insights** предназначено для анализа производительности
сборки; для обычного запуска тестов выбирай команды из меню **Тест**.

## Запуск на твоём компьютере: PowerShell и Visual Studio 2026

Открой PowerShell и выполни:

```powershell
cd 'C:\Users\1\Documents\ChatGPT\GitHub\ООП\task 1'

# CMake уже установлен вместе с Visual Studio.
# Добавляем его в PATH только текущего окна консоли.
$cmakeBin = 'D:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin'
$env:Path = "$cmakeBin;$env:Path"

# 1. Подготовить сборку и скачать GoogleTest при первом запуске.
cmake -S . -B .build/cmake -G 'Visual Studio 18 2026' -A x64

# 2. Скомпилировать библиотеку, программу и тесты.
cmake --build .build/cmake --config Debug --parallel

# 3. Запустить все тесты.
ctest --test-dir .build/cmake -C Debug --output-on-failure
```

Команды выполняются по очереди. При ошибке сначала исправь её, затем переходи
к следующему шагу. Для первой настройки нужен интернет: GoogleTest скачивается
из официального репозитория. После успешной настройки повторная сборка и
запуск тестов используют уже скачанную копию в `.build/cmake/_deps`.

Генератор `Visual Studio 18 2026` требует CMake 4.2 или новее. Установленная
у тебя версия CMake 4.3.1-msvc1 подходит. Сам `CMakeLists.txt` требует CMake
3.24 или новее; с другой версией Visual Studio можно выбрать соответствующий
генератор, например `Visual Studio 17 2022`.

После изменения C++-кода обычно достаточно повторять шаги 2 и 3. Если меняешь
`CMakeLists.txt`, CMake проверяет его при сборке и обновляет файлы сборки.
После добавления нового `TEST(...)` пересобери проект: список тестов обновится
автоматически.

## Что означают команды

| Команда или параметр | Назначение |
|---|---|
| `cmake -S .` | Прочитать корневой `CMakeLists.txt` из текущей папки |
| `-B .build/cmake` | Хранить сгенерированные проекты и результаты сборки в отдельной папке |
| `-G 'Visual Studio 18 2026'` | Сгенерировать файлы сборки для Visual Studio 2026 |
| `-A x64` | Собирать 64-битные программы |
| `cmake --build ...` | Вызвать выбранную систему сборки, в данном случае MSBuild |
| `--config Debug` | Собрать конфигурацию для отладки |
| `--parallel` | Разрешить параллельную сборку |
| `ctest --test-dir ...` | Запустить тесты, зарегистрированные в указанной папке сборки |
| `-C Debug` | Выбрать тестовый исполняемый файл из конфигурации Debug |
| `--output-on-failure` | Показать подробный вывод тех тестов, которые не прошли |

Ожидаемый итог успешного запуска:

```text
100% tests passed, 0 tests failed out of 34
```

## Как связаны инструменты

```text
CMakeLists.txt
    |
    v
CMake создаёт файлы сборки
    |
    v
MSBuild вызывает компилятор MSVC и компоновщик
    |
    +--> bigint.lib       - реализация BigInt
    +--> BigIntDemo.exe   - демонстрационная программа
    +--> BigIntTests.exe  - программа с Google Test
                              |
                              v
                        CTest запускает проверки
```

**CMake** описывает, из каких файлов и зависимостей собрать проект.
**Компилятор** превращает C++-код в объектные файлы, а **компоновщик** связывает
их с библиотеками и создаёт исполняемые файлы. **Google Test** предоставляет
`TEST`, `EXPECT_EQ`, `EXPECT_THROW` и остальные проверки.
**CTest** запускает зарегистрированные тесты и составляет отчёт.

Сначала нужно собрать тестовую программу. Сам `ctest` не компилирует
изменённые исходники.

## Что находится в CMakeLists.txt

Корневой файл описывает общий проект:

| Запись | Что делает |
|---|---|
| `cmake_minimum_required(VERSION 3.24)` | Устанавливает минимальную версию CMake |
| `project(BigIntProject LANGUAGES CXX)` | Объявляет C++-проект |
| `CMAKE_CXX_STANDARD 20` | Выбирает C++20 |
| `CMAKE_CXX_STANDARD_REQUIRED ON` | Требует выбранный стандарт вместо перехода на более старый |
| `CMAKE_CXX_EXTENSIONS OFF` | Отключает зависящие от компилятора расширения стандарта |
| `add_compile_options(/utf-8)` | Для MSVC задаёт UTF-8 для исходников и строк |
| `add_library(bigint STATIC ...)` | Собирает реализацию класса в статическую библиотеку |
| `target_include_directories(bigint PUBLIC ...)` | Даёт библиотеке и её пользователям путь к `BigInt.h` |
| `add_executable(BigIntDemo main.cpp)` | Создаёт демонстрационную программу |
| `target_link_libraries(BigIntDemo PRIVATE bigint)` | Подключает к программе реализацию класса |
| `include(CTest)` | Включает тестирование и создаёт опцию `BUILD_TESTING` |
| `add_subdirectory(tests)` | Читает настройки сборки тестов из подпапки |

В `tests/CMakeLists.txt`:

| Запись | Что делает |
|---|---|
| `include(FetchContent)` | Подключает механизм загрузки исходников зависимостей |
| `FetchContent_Declare(googletest ...)` | Указывает версию GoogleTest 1.17.0 и адрес архива |
| `URL_HASH SHA256=...` | Проверяет, что скачан именно ожидаемый архив |
| `DOWNLOAD_EXTRACT_TIMESTAMP TRUE` | Использует время распаковки для файлов зависимости, чтобы корректно пересобирать её при обновлении |
| `gtest_force_shared_crt ON` | Для MSVC согласует выбор библиотеки времени выполнения с основным проектом |
| `BUILD_GMOCK OFF` | Отключает ненужный этому проекту Google Mock |
| `INSTALL_GTEST OFF` | Отключает установку GoogleTest в систему |
| `FetchContent_MakeAvailable(googletest)` | Получает исходники GoogleTest и добавляет его цели сборки |
| `add_executable(BigIntTests BigIntTests.cpp)` | Создаёт тестовую программу |
| `target_link_libraries(... bigint GTest::gtest_main)` | Подключает BigInt, GoogleTest и готовую функцию `main` для запуска тестов |
| `include(GoogleTest)` | Подключает модуль интеграции GoogleTest с CTest |
| `gtest_add_tests(TARGET BigIntTests SOURCES BigIntTests.cpp)` | Находит объявления `TEST(...)` в исходном файле и регистрирует каждую проверку в CTest |

Таким образом, одна библиотека `bigint` используется и программой, и тестами.
Файл `main.cpp` не включается в тестовую программу: у неё уже есть `main`
из `GTest::gtest_main`.

Используется регистрация через `gtest_add_tests`: она подходит для всех текущих
обычных `TEST(...)` и не создаёт служебный JSON-файл при поиске тестов.
Это позволяет работать с папкой `ООП` в текущей связке Windows, CMake и
GoogleTest. При изменении файла тестов CMake автоматически обновляет список
во время следующей сборки. Если позже появятся параметризованные тесты,
нужно будет отдельно выбрать способ регистрации их отдельных вариантов.

## Как читать и добавлять тесты

Уже существующий тест:

```cpp
TEST(Addition, CarriesAndSigns) {
    EXPECT_EQ(text(BigInt("99999999999999999999") + 1),
              "100000000000000000000");
    EXPECT_EQ(BigInt(-123) + -456, -579);
    // Остальные проверки этого теста находятся в BigIntTests.cpp.
}
```

`Addition` - группа, `CarriesAndSigns` - название теста.
Полное имя в отчёте: `Addition.CarriesAndSigns`.
`EXPECT_EQ(полученный_результат, ожидаемый_результат)` проверяет равенство.
`text(...)` - небольшая функция проекта, превращающая BigInt в строку.
Если значения различаются, GoogleTest показывает файл, строку и оба результата.

Новый тест можно дописать в `tests/BigIntTests.cpp`, например:

```cpp
TEST(Addition, TwoPositiveNumbers) {
    const BigInt a(12);
    const BigInt b(30);
    EXPECT_EQ(a + b, BigInt(42));
}
```

Этот пример в исходники не добавлен: он показывает, как написать следующую
проверку. После добавления пересобери проект и запусти CTest. Отдельно менять
`CMakeLists.txt` для нового `TEST(...)` в том же файле не нужно.
Если создаёшь новый файл тестов, добавь его в `add_executable(BigIntTests ...)`.

Полезные проверки:

| Макрос | Условие |
|---|---|
| `EXPECT_EQ(a, b)` | `a == b` |
| `EXPECT_NE(a, b)` | `a != b` |
| `EXPECT_LT(a, b)` | `a < b` |
| `EXPECT_LE(a, b)` | `a <= b` |
| `EXPECT_GT(a, b)` | `a > b` |
| `EXPECT_GE(a, b)` | `a >= b` |
| `EXPECT_TRUE(condition)` | Условие истинно |
| `EXPECT_FALSE(condition)` | Условие ложно |
| `EXPECT_THROW(expression, std::domain_error)` | Выражение выбрасывает указанное исключение |

Проверка `EXPECT_*` при неудаче помечает тест как проваленный и позволяет
выполнять следующие проверки. Аналогичная `ASSERT_*` прерывает текущую функцию
теста при неудаче. Исключения и аварийное завершение могут остановить выполнение
независимо от этого различия.

## Дополнительные команды

Все команды ниже выполняются из папки проекта после подготовки PATH.

```powershell
# Показать имена тестов, не выполняя их.
ctest --test-dir .build/cmake -C Debug -N

# Запустить только группу сравнений. -R принимает регулярное выражение.
ctest --test-dir .build/cmake -C Debug -R '^Comparison\.' --output-on-failure

# Показать подробный вывод всех тестов.
ctest --test-dir .build/cmake -C Debug -V

# Запустить демонстрационную программу.
& '.\.build\cmake\Debug\BigIntDemo.exe'

# Запустить GoogleTest напрямую, без CTest, с его собственным фильтром.
& '.\.build\cmake\tests\Debug\BigIntTests.exe' '--gtest_filter=Division.*'

# Собрать и проверить Release.
cmake --build .build/cmake --config Release --parallel
ctest --test-dir .build/cmake -C Release --output-on-failure
```

Чтобы собрать только демонстрационную программу и не скачивать GoogleTest,
используй отдельную папку сборки:

```powershell
cmake -S . -B .build/cmake-demo -G 'Visual Studio 18 2026' -A x64 -DBUILD_TESTING=OFF
cmake --build .build/cmake-demo --config Debug --parallel
```

Старые `.slnx` и `.vcxproj` остаются самостоятельным способом сборки.
Их GoogleTest приходит из NuGet; CMake использует свою копию из исходников.
Сгенерированные CMake проекты лежат в `.build/cmake` и не заменяют исходные
файлы Visual Studio.

В Git нужно добавлять исходные `CMakeLists.txt`, эту инструкцию и изменения
тестов. Папки сборки и скачанные зависимости добавлять не требуется.

## Официальная документация

- [GoogleTest: начало работы с CMake](https://google.github.io/googletest/quickstart-cmake.html)
- [CMake: интеграция GoogleTest и gtest_add_tests](https://cmake.org/cmake/help/latest/module/GoogleTest.html)
- [CMake: модуль CTest и BUILD_TESTING](https://cmake.org/cmake/help/latest/module/CTest.html)
