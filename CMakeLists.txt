cmake_minimum_required(VERSION 3.31)
project(Semestralny_projekt C)

set(CMAKE_C_STANDARD 11)

include_directories(include)

find_package(Threads REQUIRED)

set(CHAT_COMMON
        src/ch_buf.c
        src/ch_conn.c
        src/ch_err.c
        src/ch_frame.c
        src/ch_net.c
        src/ch_str.c)

add_executable(chat_server apps/chat_server.c src/ch_list.c ${CHAT_COMMON})
target_link_libraries(chat_server Threads::Threads)

add_executable(chat_client apps/chat_client.c ${CHAT_COMMON})
target_link_libraries(chat_client Threads::Threads)