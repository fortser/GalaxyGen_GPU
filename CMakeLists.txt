cmake_minimum_required(VERSION 3.16)

project(GalaxySimulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- ВАЖНО: ПУТЬ К ЭКСПОРТУ БИБЛИОТЕК ---
set(VCPKG_EXPORT_ROOT "t:/test_python/solorsim/SolarOrbitalSimulator/qt3d_export_new/vcpkg-export-20251216-192917/installed/x64-windows")

list(APPEND CMAKE_PREFIX_PATH "${VCPKG_EXPORT_ROOT}")

# --- НАСТРОЙКИ QT ---
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

if(MSVC)
    add_compile_options(/utf-8)
endif()

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets 3DCore 3DRender 3DExtras)

# --- ИСХОДНИКИ ---
# (Пути относительные, так как мы скопировали папку src)
set(SOURCES
    src/main.cpp
    src/ui/MainWindow.cpp
)

set(HEADERS
    src/ui/MainWindow.h
    src/ui/ParticleRenderer.h
    src/core/Types.h
    src/core/GalaxyGenerator.h
)

add_executable(GalaxySimulator ${SOURCES} ${HEADERS})

target_link_libraries(GalaxySimulator PRIVATE
    Qt6::Core Qt6::Gui Qt6::Widgets Qt6::3DCore Qt6::3DRender Qt6::3DExtras
)

# --- BRUTE-FORCE DEPLOYMENT (КОПИРОВАНИЕ DLL) ---
if(WIN32)
    # 1. Копируем DLL из VCPKG bin
    add_custom_command(TARGET GalaxySimulator POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${VCPKG_EXPORT_ROOT}/bin"
        "$<TARGET_FILE_DIR:GalaxySimulator>"
        COMMENT "Clean copy of DLLs..."
    )

    # 2. Копируем плагины
    add_custom_command(TARGET GalaxySimulator POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${VCPKG_EXPORT_ROOT}/Qt6/plugins"
        "$<TARGET_FILE_DIR:GalaxySimulator>/plugins"
        COMMENT "Clean copy of Plugins..."
    )

    # 3. qt.conf
    add_custom_command(TARGET GalaxySimulator POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E echo "[Paths]" > qt.conf
        COMMAND ${CMAKE_COMMAND} -E echo "Plugins = plugins" >> qt.conf
        WORKING_DIRECTORY $<TARGET_FILE_DIR:GalaxySimulator>
    )
endif()