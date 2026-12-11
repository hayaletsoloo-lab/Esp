cmake_minimum_required(VERSION 3.20)
project(EspCore CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(esp_core INTERFACE)
target_include_directories(esp_core INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

# İlk .cpp dosyası (okuyucu arka ucu, BuildFrame) gelince şu iki satırı aç:
# add_library(espnative SHARED EspCore.cpp)
# target_link_libraries(espnative PRIVATE esp_core log)
