cmake_minimum_required(VERSION 3.16)
project(ClashStone VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Настройка Qt
set(QT_VERSION 6)
set(REQUIRED_LIBS Core Gui Widgets Network Bluetooth)
set(REQUIRED_LIBS_QT ${REQUIRED_LIBS})

find_package(Qt6 REQUIRED COMPONENTS ${REQUIRED_LIBS_QT})

# Исполняемый файл
add_executable(ClashStone
    src/main.cpp
    src/core/GameEngine.cpp
    src/core/Player.cpp
    src/core/Card.cpp
    src/core/Minion.cpp
    src/core/Spell.cpp
    src/core/GameBoard.cpp
    src/core/GameState.cpp
    src/core/PhaseSkipSystem.cpp
    src/network/BluetoothManager.cpp
    src/network/GameProtocol.cpp
    src/network/Packet.cpp
    src/network/NetworkCommand.cpp
    src/ui/MainWindow.cpp
    src/ui/HandWidget.cpp
    src/ui/CardWidget.cpp
    src/ui/GameBoardWidget.cpp
    src/ui/BattleScreen.cpp
    src/ui/ConnectionDialog.cpp
    src/cards/CardManager.cpp
    src/cards/CardFactory.cpp
    src/cards/CardDatabase.cpp
    src/utils/JsonLoader.cpp
    src/utils/TextureCache.cpp
    src/utils/AnimationManager.cpp
)

# Подключение Qt модулей
target_link_libraries(ClashStone
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Network
    Qt6::Bluetooth
)

# Ресурсы
qt_add_resources(ClashStone "resources"
    PREFIX "/"
    FILES
        resources/images/cards/placeholder.png
        resources/images/ui/background.png
        resources/fonts/default.ttf
)

# Настройки для релиза
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    target_compile_definitions(ClashStone PRIVATE QT_NO_DEBUG_OUTPUT)
endif()

# Установка
install(TARGETS ClashStone DESTINATION bin)