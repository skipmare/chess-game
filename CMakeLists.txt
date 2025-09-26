cmake_minimum_required(VERSION 3.6)
project(schaken)

set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_AUTOMOC ON)

set(Qt6Core_DIR "C:\\Qt\\6.9.2\\mingw_64\\lib\\cmake\\Qt6Core")
set(Qt6Widgets_DIR "C:\\Qt\\6.9.2\\mingw_64\\lib\\cmake\\Qt6Widgets")
set(Qt6Gui_DIR "C:\\Qt\\6.9.2\\mingw_64\\lib\\cmake\\Qt6Gui")

find_package(Qt6Core REQUIRED)
find_package(Qt6Widgets REQUIRED)
find_package(Qt6Gui REQUIRED)

set(CMAKE_CXX_STANDARD 11)
set(SOURCE_FILES main.cpp guicode/ChessWindow.cpp guicode/ChessWindow.h guicode/chessboard.cpp guicode/chessboard.h game.cpp game.h SchaakStuk.cpp SchaakStuk.h guicode/resources.h SchaakGUI.cpp SchaakGUI.h guicode/message.cpp guicode/message.h guicode/fileIO.cpp guicode/fileIO.h)
add_executable(schaken ${SOURCE_FILES})

target_link_libraries(schaken Qt6::Core Qt6::Widgets Qt6::Gui)
