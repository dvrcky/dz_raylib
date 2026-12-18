# Как собрать проект

Проект собирается CMake. raylib не нужно устанавливать отдельно: CMake скачает
исходники при первой конфигурации и соберёт статическую библиотеку внутри
каталога сборки. Отдельных зависимостей у готового бинарника нет.

## Структура

```
raylib/
├── CMakeLists.txt
├── flake.nix        # devShell для NixOS
├── mingw.cmake      # toolchain-файл для кросс-сборки под Windows
├── .gitignore
├── BUILD.md
└── src/
    └── main.cc
```

## Требования

- CMake 3.20 или новее
- Компилятор C++17 (GCC, Clang или MSVC)
- Git — CMake использует его, чтобы скачать raylib
- Linux: заголовки и библиотеки OpenGL и X11

На Windows с MSVC отдельные пакеты не нужны.

## NixOS / Nix (рекомендуется)

В репозитории есть `flake.nix` с готовым окружением.

Нативная сборка:

```bash
nix develop
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bin/highway
```

Кросс-сборка под Windows:

```bash
nix develop .#windows
cmake -B build-win -G Ninja -DCMAKE_TOOLCHAIN_FILE=mingw.cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build-win -j
# результат: build-win/bin/highway.exe
```

Оба варианта проверены. Первая конфигурация занимает несколько минут: CMake
клонирует raylib и собирает её. Повторные сборки быстрые.

## Обычный Linux

Пакеты для дистрибутивов:

```bash
# Debian / Ubuntu
sudo apt install build-essential cmake git ninja-build libgl1-mesa-dev libx11-dev \
                 libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libxext-dev

# Fedora
sudo dnf install gcc-c++ cmake git ninja-build mesa-libGL-devel libX11-devel \
                 libXrandr-devel libXinerama-devel libXcursor-devel libXi-devel libXext-devel

# Arch
sudo pacman -S base-devel cmake git ninja mesa libx11 libxrandr libxinerama libxcursor libxi libxext
```

Сборка:

```bash
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bin/highway
```

Без Ninja можно использовать генератор по умолчанию (Makefiles) — просто
уберите `-G Ninja`.

## Windows (MSVC)

Из «x64 Native Tools Command Prompt for VS 2022»:

```bat
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
build\bin\Release\highway.exe
```

Статический CRT (`/MT`) уже прописан в `CMakeLists.txt`, поэтому `.exe` не
требует установленного Visual C++ Redistributable.

## Windows (MSYS2 / MinGW-w64 нативно)

Если MinGW установлен в MSYS2 (`pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake mingw-w64-x86_64-ninja`):

```bash
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

Флаги `-static -static-libgcc -static-libstdc++` уже прописаны для компилятора
MinGW.

## Кросс-компиляция с Linux (без Nix)

Нужен mingw-w64:

```bash
sudo apt install mingw-w64 cmake ninja-build git
# или: sudo pacman -S mingw-w64-gcc cmake ninja git
```

Сборка:

```bash
cmake -B build-win -G Ninja -DCMAKE_TOOLCHAIN_FILE=mingw.cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build-win -j
# результат: build-win/bin/highway.exe
```

## Проверка переносимости .exe

Проверить, какие DLL нужны бинарнику:

```bash
x86_64-w64-mingw32-objdump -p build-win/bin/highway.exe | grep "DLL Name"
```

Для текущей сборки список такой:

```
GDI32.dll
KERNEL32.dll
msvcrt.dll
SHELL32.dll
USER32.dll
WINMM.dll
```

Все это системные библиотеки Windows, они есть на любой установке.
OpenGL загружается в рантайме через `LoadLibrary`, поэтому в списке его нет.
Любая другая DLL в этом списке означала бы, что зависимость слинкована
динамически.

Финальная проверка: скопировать один `highway.exe` в пустую папку на чистой
Windows (или в VM) и запустить.

## Полезные команды

```bash
cmake --build build --clean-first                 # пересборка с нуля
cmake -B build -DCMAKE_BUILD_TYPE=Debug           # отладочная сборка
cmake -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON # compile_commands.json для clangd
```

## LSP / clangd

`CMakeLists.txt` включает `CMAKE_EXPORT_COMPILE_COMMANDS`, поэтому после любой
конфигурации создаётся `build/compile_commands.json`. В корне лежит симлинк
`compile_commands.json -> build/compile_commands.json` — по нему clangd находит
и пути к `raylib.h` (`build/_deps/raylib-src/src`), и системные заголовки C++.

Если проект скопирован в другую машину или VM без каталога `build/`, симлинк
ломается и LSP перестаёт видеть raylib. Достаточно один раз выполнить
конфигурацию (`cmake -B build ...`) — база пересоздастся.

Для расширения C/C++ (cpptools) в `.vscode/c_cpp_properties.json` прописан
`compileCommands` и запасные `includePath`. Для clangd в `.clangd` добавлен
запасной `-Ibuild/_deps/raylib-src/src`.

## Если что-то не собирается

- **`Could NOT find X11` / `Could NOT find OpenGL`** — не хватает
  dev-пакетов. На NixOS используйте `nix develop` из этого репозитория.
- **Ошибка сети при конфигурации** — CMake не смог склонировать raylib.
  Проверьте доступ к github.com, затем удалите `build/_deps` и повторите.
- **`cannot find -lmcfgthread`** при кросс-сборке на NixOS — запускайте сборку
  через `nix develop .#windows`, там путь к библиотеке прописан автоматически.
- **Чёрное окно без отрисовки** — проблема с драйвером или ускорением OpenGL.
  На Linux проверьте `glxinfo | grep "OpenGL version"`.
