cmake_minimum_required(VERSION 3.16)
project(GestionCommandes LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(GestionCommandes
    src/main.cpp
    src/EnglishTranslator.h
    src/EnglishTranslator.cpp
    src/models/Order.h
    src/models/OrderModel.h
    src/models/OrderModel.cpp
    src/views/ConfigView.h
    src/views/ConfigView.cpp
    src/views/OrderEntryView.h
    src/views/OrderEntryView.cpp
    src/views/ManageCommandsDialog.h
    src/views/ManageCommandsDialog.cpp
    src/controllers/AppController.h
    src/controllers/AppController.cpp
)
target_include_directories(GestionCommandes PRIVATE src)
target_link_libraries(GestionCommandes PRIVATE Qt6::Widgets)
if(WIN32)
    set_target_properties(GestionCommandes PROPERTIES WIN32_EXECUTABLE ON)
endif()
