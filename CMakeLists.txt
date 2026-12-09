cmake_minimum_required(VERSION 3.20)
project(n_body_astro_cpp LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

list(APPEND CMAKE_PREFIX_PATH "C:/Qt/6.12.1/mingw_64")
find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets OpenGL)
qt_standard_project_setup()


include(FetchContent)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
set(YAML_BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(YAML_CPP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(YAML_CPP_BUILD_TOOLS OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
        yaml-cpp
        GIT_REPOSITORY https://github.com/jbeder/yaml-cpp.git
        GIT_TAG 0.8.0
        GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(yaml-cpp)

qt_add_executable(n_body_astro_cpp
        main.cpp
        src/mainscene2d.cpp
        src/mainscene3d.cpp
        src/error.cpp
        src/body.cpp
        src/vec3.cpp
        src/simulation.cpp
        src/integrators.cpp
        src/presenter.cpp
        src/parser.cpp
)

target_link_libraries(n_body_astro_cpp PRIVATE
        Qt6::Core
        Qt6::Widgets
        Qt6::OpenGL
        yaml-cpp::yaml-cpp
)

if(WIN32)
    target_link_libraries(n_body_astro_cpp PRIVATE opengl32)
    get_target_property(QT_QMAKE_EXECUTABLE Qt6::qmake IMPORTED_LOCATION)
    get_filename_component(QT_BIN_DIR "${QT_QMAKE_EXECUTABLE}" DIRECTORY)
    find_program(WINDEPLOYQT_EXECUTABLE
            windeployqt
            HINTS "${QT_BIN_DIR}"
            REQUIRED
    )
    add_custom_command(TARGET n_body_astro_cpp POST_BUILD
            COMMAND "${WINDEPLOYQT_EXECUTABLE}"
            --compiler-runtime
            --no-translations
            --dir "$<TARGET_FILE_DIR:n_body_astro_cpp>"
            "$<TARGET_FILE:n_body_astro_cpp>"
    )
endif()

set_target_properties(n_body_astro_cpp PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}"
)