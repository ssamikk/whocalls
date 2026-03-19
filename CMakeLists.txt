cmake_minimum_required(VERSION 3.16)

project(whocalls VERSION 1.0 LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Ищем Qt 5 вместо Qt 6
find_package(Qt5 REQUIRED COMPONENTS Quick Concurrent)

qt5_add_resources(RESOURCES_SRC resource.qrc)

add_executable(whocalls
    main.cpp
    ${RESOURCES_SRC}
    model/callmodel.cpp
    model/callmodel.h
    call/call.h
    call/call.cpp
    call/csvload.h
    call/csvload.cpp
    call/csvsaver.h
    call/csvsaver.cpp
    model/mysortfilterproxymodel.h model/mysortfilterproxymodel.cpp
)

target_include_directories(whocalls PRIVATE "model" "call")

set_target_properties(whocalls PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

# Используем таргеты Qt5::
target_link_libraries(whocalls PRIVATE
    Qt5::Quick
    Qt5::Concurrent
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
        "${CMAKE_CURRENT_SOURCE_DIR}/data.csv"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/data.csv"
    COMMENT "Copying data.csv to build directory"
)

include(GNUInstallDirs)
install(TARGETS whocalls
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(FILES data.csv DESTINATION ${CMAKE_INSTALL_BINDIR})
