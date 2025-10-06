# Автоматический MOC, RCC, UIC
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Библиотека с логикой игры
add_library(minesweeper_core
    Board.cpp
    Stats.cpp
)
target_include_directories(minesweeper_core PUBLIC ${CMAKE_SOURCE_DIR}/src)

# Исполняемый файл приложения
add_executable(minesweeper_app
    main.cpp
    MainWindow.cpp
    resources.qrc
)
target_link_libraries(minesweeper_app PRIVATE Qt6::Widgets minesweeper_core)
