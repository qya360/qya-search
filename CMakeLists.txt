cmake_minimum_required(VERSION 3.24)
project(qya_search LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")

if(MSVC)
    add_compile_options(/utf-8 /W4 /permissive- /Zc:__cplusplus /external:anglebrackets /external:W0)
    add_compile_definitions(UNICODE _UNICODE NOMINMAX WINVER=0x0A00 _WIN32_WINNT=0x0A00)
endif()

if(NOT TARGET qya_ui_ext)
    add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../qya-viewer" "${CMAKE_BINARY_DIR}/_deps/qya-viewer" EXCLUDE_FROM_ALL)
endif()
if(NOT TARGET qya_core_base)
    add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../qya-core" "${CMAKE_BINARY_DIR}/_deps/qya-core" EXCLUDE_FROM_ALL)
endif()
if(NOT TARGET qya_comm_ipc)
    add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../qya-common" "${CMAKE_BINARY_DIR}/_deps/qya-common" EXCLUDE_FROM_ALL)
endif()
if(NOT TARGET qya_platform_shell)
    add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../qya-platform" "${CMAKE_BINARY_DIR}/_deps/qya-platform" EXCLUDE_FROM_ALL)
endif()

set(QYA_SEARCH_LIBS
    qya_ui_base qya_ui_theme qya_ui_render qya_ui_layout qya_ui_window qya_ui_controls qya_ui_ext
    qya_core_base qya_core_settings qya_core_desktop qya_core_search
    qya_comm_base qya_comm_ipc
    qya_platform_win32 qya_platform_fs qya_platform_config qya_platform_shell
)

set(QYA_SEARCH_WIN_LIBS
    user32 gdi32 gdiplus imm32 shell32 ole32 oleaut32 advapi32 comctl32 shlwapi dwmapi
)

function(qya_search_dll target output_name)
    add_library(${target} SHARED ${ARGN})
    set_target_properties(${target} PROPERTIES OUTPUT_NAME "${output_name}")
    target_include_directories(${target} PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
endfunction()

qya_search_dll(qya_search_services "QYaSearch.Services"
    "${CMAKE_CURRENT_SOURCE_DIR}/app/services/file_icon_service.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/app/services/file_search_client.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/app/models/file_result_model.cpp"
)
target_link_libraries(qya_search_services PUBLIC ${QYA_SEARCH_LIBS} PRIVATE ${QYA_SEARCH_WIN_LIBS})

qya_search_dll(qya_search_page "QYaSearch.Page"
    "${CMAKE_CURRENT_SOURCE_DIR}/app/pages/common/feature_page.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/app/pages/file_search_page.cpp"
)
target_link_libraries(qya_search_page PUBLIC qya_search_services ${QYA_SEARCH_LIBS})

qya_search_dll(qya_search_shell "QYaSearch.Shell"
    "${CMAKE_CURRENT_SOURCE_DIR}/app/search_host.cpp"
)
target_link_libraries(qya_search_shell PUBLIC qya_search_page qya_search_services ${QYA_SEARCH_LIBS} PRIVATE ${QYA_SEARCH_WIN_LIBS})

set(QYA_APP_ICON "${CMAKE_CURRENT_SOURCE_DIR}/resources/qya-search-plate.ico")
configure_file("${CMAKE_CURRENT_SOURCE_DIR}/resources/app.rc.in" "${CMAKE_BINARY_DIR}/resources/app.rc" @ONLY)
set(QYA_APP_RC "${CMAKE_BINARY_DIR}/resources/app.rc")
add_executable(qya_search WIN32 "${CMAKE_CURRENT_SOURCE_DIR}/app/main.cpp" "${QYA_APP_RC}")
set_target_properties(qya_search PROPERTIES OUTPUT_NAME "QYaSearch")
target_link_libraries(qya_search PRIVATE qya_search_shell ${QYA_SEARCH_LIBS} ${QYA_SEARCH_WIN_LIBS})

add_executable(qya_search_svc WIN32 "${CMAKE_CURRENT_SOURCE_DIR}/app/search_service_main.cpp")
set_target_properties(qya_search_svc PROPERTIES OUTPUT_NAME "QYaSearchSvc")
if(MSVC)
    target_link_options(qya_search_svc PRIVATE /ENTRY:mainCRTStartup)
endif()
target_link_libraries(qya_search_svc PRIVATE ${QYA_SEARCH_LIBS} ${QYA_SEARCH_WIN_LIBS})