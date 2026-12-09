function(add_qt_test name)
    cmake_parse_arguments(ARG "" "" "SOURCES" ${ARGN})
    qt_add_executable(${name} ${name}.cpp ${ARG_SOURCES})
    target_link_libraries(${name} PRIVATE Qt6::Core Qt6::Network Qt6::Test)
    target_include_directories(${name} PRIVATE ${PROJECT_SOURCE_DIR} ${PROJECT_SOURCE_DIR}/include)
    set_target_properties(${name} PROPERTIES AUTOMOC ON)
    add_test(NAME ${name} COMMAND ${name})
    set_tests_properties(${name} PROPERTIES
    TIMEOUT 30
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen;SDL_VIDEO_DRIVER=dummy")
endfunction()
add_qt_test(tst_outgoing_server
    SOURCES
        ${PROJECT_SOURCE_DIR}/src/outgoingserver.cpp
        ${PROJECT_SOURCE_DIR}/include/outgoingserver.hpp
)
add_qt_test(tst_pwmmath
    SOURCES
        ${PROJECT_SOURCE_DIR}/src/pwmmath.cpp
        ${PROJECT_SOURCE_DIR}/include/pwmmath.hpp
)
target_link_libraries(tst_pwmmath PRIVATE SDL3::SDL3)