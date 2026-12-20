cmake_minimum_required(VERSION 3.19)
project(untitled LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(untitled
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    ccircle.h ccircle.cpp
    mystorage.h mystorage.cpp
    cshape.h cshape.cpp
    cellipse.h cellipse.cpp
    crectangle.h crectangle.cpp
    csquare.h csquare.cpp
    ctriangle.h ctriangle.cpp
    cline.h cline.cpp
    canvas.h canvas.cpp
)

target_link_libraries(untitled
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS untitled
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET untitled
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
target_include_directories(untitled PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

