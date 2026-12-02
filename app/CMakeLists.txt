cmake_minimum_required(VERSION 3.21)
project(AutoMake VERSION 0.1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(Qt6 6.8 REQUIRED COMPONENTS Core Gui Quick QuickControls2 Qml Multimedia)
qt_standard_project_setup(REQUIRES 6.8)
qt_add_executable(AutoMake
    src/main.cpp
    src/ProjectController.cpp src/ProjectController.h
    src/VideoEngineAdapter.cpp src/VideoEngineAdapter.h
    src/MltProjectWriter.cpp src/MltProjectWriter.h
    src/FramePreviewAdapter.cpp src/FramePreviewAdapter.h
    src/PreviewProxyService.cpp src/PreviewProxyService.h
    src/PlaybackSmoke.cpp src/PlaybackSmoke.h
)
qt_add_qml_module(AutoMake URI AutoMake VERSION 1.0 QML_FILES qml/Main.qml qml/TimelinePanel.qml)
target_link_libraries(AutoMake PRIVATE Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick Qt6::QuickControls2 Qt6::Multimedia)
# Qt Test is linked only in CI builds, not the distributed application.
option(AUTOMAKE_GUI_TESTS "Enable automated Qt Quick pointer tests" OFF)
if(AUTOMAKE_GUI_TESTS)
    find_package(Qt6 6.8 REQUIRED COMPONENTS Test)
    target_sources(AutoMake PRIVATE src/TimelineUiSmoke.cpp src/TimelineUiSmoke.h)
    target_compile_definitions(AutoMake PRIVATE AUTOMAKE_GUI_TESTS)
    target_link_libraries(AutoMake PRIVATE Qt6::Test)
endif()
set_target_properties(AutoMake PROPERTIES WIN32_EXECUTABLE TRUE MACOSX_BUNDLE FALSE)
install(TARGETS AutoMake RUNTIME DESTINATION bin)
