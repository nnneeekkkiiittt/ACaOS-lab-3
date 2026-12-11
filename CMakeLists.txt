cmake_minimum_required(VERSION 3.16)

project(ACaOS_lab_3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

add_executable(processor
    main.cpp
    producer/producer.cpp
    consumer/consumer.cpp
    parser/parser.cpp
    aggregator/aggregator.cpp
)

target_include_directories(processor PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(processor PRIVATE
    Threads::Threads
)
