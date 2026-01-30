add_library(common STATIC
    TcpSocket.cpp
 "UnitState.h" "Protocol.cpp")

target_include_directories(common PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# Windows sockets
if (WIN32)
    target_link_libraries(common ws2_32)
endif()

