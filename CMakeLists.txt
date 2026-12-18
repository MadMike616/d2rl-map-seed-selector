cmake_minimum_required(VERSION 3.29)

file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/VERSION" RELEASE_VERSION LIMIT_COUNT 1)
project(MapSeedSelector VERSION ${RELEASE_VERSION} LANGUAGES CXX RC ASM_MASM)

include(FetchContent)

set(D2RLPLUGIN_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(D2RLPLUGIN_BUILD_TESTS OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    D2RLoaderPluginSDK
    SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/PluginSDK"
)
FetchContent_MakeAvailable(D2RLoaderPluginSDK)

set(MAP_SEED_SELECTOR_GENERATED_DIR "${CMAKE_CURRENT_BINARY_DIR}/generated")
file(MAKE_DIRECTORY "${MAP_SEED_SELECTOR_GENERATED_DIR}")
set(MAP_SEED_SELECTOR_BUTTON_SPRITE
    "${CMAKE_CURRENT_SOURCE_DIR}/resources/add-seed-button.sprite")
set(MAP_SEED_SELECTOR_BUTTON_LOWEND_SPRITE
    "${CMAKE_CURRENT_SOURCE_DIR}/resources/add-seed-button.lowend.sprite")
set(MAP_SEED_SELECTOR_QUESTION_BUTTON_SPRITE
    "${CMAKE_CURRENT_SOURCE_DIR}/resources/question-button.sprite")
set(MAP_SEED_SELECTOR_QUESTION_BUTTON_LOWEND_SPRITE
    "${CMAKE_CURRENT_SOURCE_DIR}/resources/question-button.lowend.sprite")
set(MAP_SEED_SELECTOR_MODAL_BUTTON_SPRITE
    "${CMAKE_CURRENT_SOURCE_DIR}/resources/modal-button.sprite")
set(MAP_SEED_SELECTOR_MODAL_BUTTON_LOWEND_SPRITE
    "${CMAKE_CURRENT_SOURCE_DIR}/resources/modal-button.lowend.sprite")
set(MAP_SEED_SELECTOR_CURRENT_SEED_PANEL_SPRITE
    "${CMAKE_CURRENT_SOURCE_DIR}/resources/current-seed-panel.sprite")
set(MAP_SEED_SELECTOR_CURRENT_SEED_PANEL_LOWEND_SPRITE
    "${CMAKE_CURRENT_SOURCE_DIR}/resources/current-seed-panel.lowend.sprite")
set(MAP_SEED_SELECTOR_CURRENT_SEED_PANEL_BUTTON_SPRITE
    "${CMAKE_CURRENT_SOURCE_DIR}/resources/current-seed-panel-button.sprite")
set(MAP_SEED_SELECTOR_CURRENT_SEED_PANEL_BUTTON_LOWEND_SPRITE
    "${CMAKE_CURRENT_SOURCE_DIR}/resources/current-seed-panel-button.lowend.sprite")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    "${MAP_SEED_SELECTOR_BUTTON_SPRITE}"
    "${MAP_SEED_SELECTOR_BUTTON_LOWEND_SPRITE}"
    "${MAP_SEED_SELECTOR_QUESTION_BUTTON_SPRITE}"
    "${MAP_SEED_SELECTOR_QUESTION_BUTTON_LOWEND_SPRITE}"
    "${MAP_SEED_SELECTOR_MODAL_BUTTON_SPRITE}"
    "${MAP_SEED_SELECTOR_MODAL_BUTTON_LOWEND_SPRITE}"
    "${MAP_SEED_SELECTOR_CURRENT_SEED_PANEL_SPRITE}"
    "${MAP_SEED_SELECTOR_CURRENT_SEED_PANEL_LOWEND_SPRITE}"
    "${MAP_SEED_SELECTOR_CURRENT_SEED_PANEL_BUTTON_SPRITE}"
    "${MAP_SEED_SELECTOR_CURRENT_SEED_PANEL_BUTTON_LOWEND_SPRITE}")
set(MAP_SEED_SELECTOR_BUTTON_HEADER
    "${MAP_SEED_SELECTOR_GENERATED_DIR}/add_seed_button_sprite.hpp")
file(WRITE "${MAP_SEED_SELECTOR_BUTTON_HEADER}"
    "#pragma once\n#include <array>\n#include <cstdint>\nnamespace MapSeedSelector::EmbeddedAssets {\n")
foreach(_asset IN ITEMS
        "AddSeedButtonSprite|${MAP_SEED_SELECTOR_BUTTON_SPRITE}"
        "AddSeedButtonLowEndSprite|${MAP_SEED_SELECTOR_BUTTON_LOWEND_SPRITE}"
        "QuestionButtonSprite|${MAP_SEED_SELECTOR_QUESTION_BUTTON_SPRITE}"
        "QuestionButtonLowEndSprite|${MAP_SEED_SELECTOR_QUESTION_BUTTON_LOWEND_SPRITE}"
        "ModalButtonSprite|${MAP_SEED_SELECTOR_MODAL_BUTTON_SPRITE}"
        "ModalButtonLowEndSprite|${MAP_SEED_SELECTOR_MODAL_BUTTON_LOWEND_SPRITE}"
        "CurrentSeedPanelSprite|${MAP_SEED_SELECTOR_CURRENT_SEED_PANEL_SPRITE}"
        "CurrentSeedPanelLowEndSprite|${MAP_SEED_SELECTOR_CURRENT_SEED_PANEL_LOWEND_SPRITE}"
        "CurrentSeedPanelButtonSprite|${MAP_SEED_SELECTOR_CURRENT_SEED_PANEL_BUTTON_SPRITE}"
        "CurrentSeedPanelButtonLowEndSprite|${MAP_SEED_SELECTOR_CURRENT_SEED_PANEL_BUTTON_LOWEND_SPRITE}")
    string(REPLACE "|" ";" _asset_fields "${_asset}")
    list(GET _asset_fields 0 _asset_name)
    list(GET _asset_fields 1 _asset_path)
    file(READ "${_asset_path}" _asset_hex HEX)
    string(LENGTH "${_asset_hex}" _asset_hex_length)
    math(EXPR _asset_byte_count "${_asset_hex_length} / 2")
    string(REGEX REPLACE "([0-9a-fA-F][0-9a-fA-F])" "0x\\1,"
        _asset_bytes "${_asset_hex}")
    file(APPEND "${MAP_SEED_SELECTOR_BUTTON_HEADER}"
        "inline constexpr std::array<std::uint8_t, ${_asset_byte_count}> ${_asset_name}{${_asset_bytes}};\n")
endforeach()
file(APPEND "${MAP_SEED_SELECTOR_BUTTON_HEADER}" "}\n")

add_library(map_seed_selector SHARED
    src/plugin.cpp
    src/map_seed_selector.cpp
    src/native_dropdown_art.cpp
    src/map_seed_selector.asm
    src/plugin.rc
)
target_link_libraries(map_seed_selector PRIVATE
    D2RLPlugin::D2RLPlugin
    User32
)
target_compile_features(map_seed_selector PRIVATE cxx_std_20)
target_compile_definitions(map_seed_selector PRIVATE
    WIN32_LEAN_AND_MEAN NOMINMAX UNICODE _UNICODE
)
target_include_directories(map_seed_selector PRIVATE
    src
    "${MAP_SEED_SELECTOR_GENERATED_DIR}"
)
set_target_properties(map_seed_selector PROPERTIES
    OUTPUT_NAME "d2rl-map-seed-selector"
    PREFIX ""
)

d2rlplugin_embed_config(
    TARGET map_seed_selector
    FILE "${CMAKE_CURRENT_SOURCE_DIR}/config/map-seed-selector.toml"
)

if(MSVC)
    target_compile_options(map_seed_selector PRIVATE
        $<$<COMPILE_LANGUAGE:CXX>:/W4>
        $<$<COMPILE_LANGUAGE:CXX>:/permissive->
        $<$<COMPILE_LANGUAGE:CXX>:/EHsc>
        $<$<COMPILE_LANGUAGE:CXX>:/utf-8>
    )
    target_link_options(map_seed_selector PRIVATE /INCREMENTAL:NO /Brepro)
endif()

include(CTest)
if(BUILD_TESTING)
  add_executable(delete_prompt_tests tests/delete_prompt_tests.cpp src/native_dropdown_art.cpp src/map_seed_selector.asm)
  target_include_directories(delete_prompt_tests PRIVATE src "${MAP_SEED_SELECTOR_GENERATED_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/generated")
  target_link_libraries(delete_prompt_tests PRIVATE D2RLPlugin::D2RLPlugin User32)
  target_compile_features(delete_prompt_tests PRIVATE cxx_std_20)
  target_compile_definitions(delete_prompt_tests PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX UNICODE _UNICODE)
  target_compile_options(delete_prompt_tests PRIVATE $<$<COMPILE_LANGUAGE:CXX>:/EHsc;/utf-8;/W4>)
  add_test(NAME delete_prompt COMMAND delete_prompt_tests)
endif()

find_package(Python3 REQUIRED COMPONENTS Interpreter)
execute_process(COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/cmake/verify_sdk.py" "${CMAKE_CURRENT_SOURCE_DIR}/third_party/PluginSDK" COMMAND_ERROR_IS_FATAL ANY)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/VERSION")
string(REPLACE "." "," PLUGIN_VERSION_RESOURCE "${PROJECT_VERSION},0")
file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/generated")
configure_file(cmake/release_version.h.in generated/release_version.h @ONLY)
target_include_directories(map_seed_selector PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/generated")
set(release_docs README.md BUILD.md CHANGELOG.md LICENSE HOOK_INVENTORY.md SDK-0.5.0-LICENSE COMPATIBILITY.md)
install(TARGETS map_seed_selector RUNTIME DESTINATION d2rloader/plugins COMPONENT Runtime)
install(FILES ${release_docs} DESTINATION d2rloader/plugins/map-seed-selector COMPONENT Runtime)
set(source_root "map-seed-selector-${PROJECT_VERSION}-source")
install(FILES ${release_docs} VERSION CMakeLists.txt CMakePresets.json .gitattributes .gitignore DESTINATION "${source_root}" COMPONENT Source)
install(DIRECTORY src config resources tools tests cmake third_party DESTINATION "${source_root}" COMPONENT Source PATTERN "__pycache__" EXCLUDE)
set(CPACK_GENERATOR ZIP)
set(CPACK_PACKAGE_NAME map-seed-selector)
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_VENDOR MadMike)
set(CPACK_ARCHIVE_COMPONENT_INSTALL ON)
set(CPACK_COMPONENTS_ALL Runtime Source)
set(CPACK_ARCHIVE_RUNTIME_FILE_NAME "map-seed-selector-${PROJECT_VERSION}-windows-x64")
set(CPACK_ARCHIVE_SOURCE_FILE_NAME "map-seed-selector-${PROJECT_VERSION}-source")
include(CPack)
