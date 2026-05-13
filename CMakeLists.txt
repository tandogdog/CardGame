cmake_minimum_required(VERSION 3.10)

set(APP_NAME CardGame)
project(${APP_NAME})

if(NOT DEFINED COCOS2DX_ROOT)
    message(FATAL_ERROR "Please provide -DCOCOS2DX_ROOT=<path-to-cocos2d-x-3.17>")
endif()

get_filename_component(COCOS2DX_ROOT "${COCOS2DX_ROOT}" ABSOLUTE)
set(COCOS2DX_ROOT_PATH "${COCOS2DX_ROOT}")
set(COCOS2D_PATH "${COCOS2DX_ROOT}/cocos")
set(CMAKE_MODULE_PATH "${COCOS2DX_ROOT}/cmake/Modules")

include(CocosBuildSet)

set(BUILD_ENGINE_DONE TRUE)
add_subdirectory("${COCOS2D_PATH}" "${CMAKE_BINARY_DIR}/cocos/core")

set(GAME_SOURCE
    Classes/AppDelegate.cpp
    Classes/CardGameScene.cpp
    Classes/CardSprite.cpp
    Classes/UndoManager.cpp
    proj.win32/main.cpp
)

set(GAME_HEADER
    Classes/AppDelegate.h
    Classes/CardGameScene.h
    Classes/CardSprite.h
    Classes/CardModel.h
    Classes/GameConfig.h
    Classes/UndoManager.h
    proj.win32/main.h
    proj.win32/resource.h
)

set(GAME_RES_FOLDER
    "${CMAKE_CURRENT_SOURCE_DIR}/Resources"
)

cocos_mark_multi_resources(common_res_files RES_TO "Resources" FOLDERS ${GAME_RES_FOLDER})

list(APPEND GAME_SOURCE
    proj.win32/game.rc
    ${common_res_files}
)

add_executable(${APP_NAME}
    ${GAME_HEADER}
    ${GAME_SOURCE}
)

target_link_libraries(${APP_NAME} cocos2d)

set(EXT_ROOT "${COCOS2DX_ROOT}/external")
set(EXT_WIN "${EXT_ROOT}/win32-specific")
set(EXT_PREBUILT_WIN "${EXT_ROOT}/glfw3/prebuilt/win32")
set(EXT_PREBUILT_PNG "${EXT_ROOT}/png/prebuilt/win32")
set(EXT_PREBUILT_JPEG "${EXT_ROOT}/jpeg/prebuilt/win32")
set(EXT_PREBUILT_WEBP "${EXT_ROOT}/webp/prebuilt/win32")
set(EXT_PREBUILT_FREETYPE "${EXT_ROOT}/freetype2/prebuilt/win32")
set(EXT_PREBUILT_CHIPMUNK "${EXT_ROOT}/chipmunk/prebuilt/win32/release-lib")
set(EXT_PREBUILT_BULLET "${EXT_ROOT}/bullet/prebuilt/win32/release")
set(EXT_PREBUILT_ZLIB "${EXT_WIN}/zlib/prebuilt")
set(EXT_PREBUILT_GLES "${EXT_WIN}/gles/prebuilt")

target_link_libraries(${APP_NAME}
    "${EXT_PREBUILT_WIN}/glfw3.lib"
    "${EXT_PREBUILT_GLES}/glew32.lib"
    "${EXT_PREBUILT_PNG}/libpng.lib"
    "${EXT_PREBUILT_JPEG}/libjpeg.lib"
    "${EXT_PREBUILT_WEBP}/libwebp.lib"
    "${EXT_PREBUILT_FREETYPE}/freetype.lib"
    "${EXT_PREBUILT_CHIPMUNK}/libchipmunk.lib"
    "${EXT_PREBUILT_BULLET}/libbullet.lib"
    "${EXT_PREBUILT_ZLIB}/libzlib.lib"
)

if(WIN32)
    target_link_libraries(${APP_NAME}
        opengl32
        gdi32
        winmm
        userenv
        uuid
    )
endif()

target_include_directories(${APP_NAME} PRIVATE
    Classes
    "${COCOS2DX_ROOT}"
    "${COCOS2D_PATH}"
    "${COCOS2D_PATH}/audio/include"
    "${COCOS2DX_ROOT}/external"
    "${COCOS2D_PATH}/platform"
)

setup_cocos_app_config(${APP_NAME})
cocos_copy_target_dll(${APP_NAME})

cocos_get_resource_path(APP_RES_DIR ${APP_NAME})
cocos_copy_target_res(${APP_NAME} LINK_TO ${APP_RES_DIR} FOLDERS ${GAME_RES_FOLDER})
