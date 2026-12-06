cmake_minimum_required(VERSION 3.22.1)
project("mediasoup_jni" LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(LIBS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/libs/${ANDROID_ABI})
set(INC_DIR  ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_library(mediasoupclient STATIC IMPORTED)
set_target_properties(mediasoupclient PROPERTIES
    IMPORTED_LOCATION ${LIBS_DIR}/libmediasoupclient.a
)

add_library(sdptransform STATIC IMPORTED)
set_target_properties(sdptransform PROPERTIES
    IMPORTED_LOCATION ${LIBS_DIR}/libsdptransform.a
)

add_library(webrtc STATIC IMPORTED)
set_target_properties(webrtc PROPERTIES
    IMPORTED_LOCATION ${LIBS_DIR}/libwebrtc.a
)

add_library(mediasoup_jni SHARED
    jni_common.cpp
    logger_jni.cpp
    device_jni.cpp
    transport_jni.cpp
    producer_jni.cpp
    consumer_jni.cpp
    data_producer_jni.cpp
    data_consumer_jni.cpp
)

target_include_directories(mediasoup_jni PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${INC_DIR}
    ${INC_DIR}/mediasoupclient
    ${INC_DIR}/sdptransform
    ${INC_DIR}/webrtc
    ${INC_DIR}/webrtc/third_party/abseil-cpp
)

target_compile_definitions(mediasoup_jni PRIVATE
    WEBRTC_POSIX=1
    WEBRTC_ANDROID=1
    HAS_WEBRTC_INIT_ANDROID=1
)

target_compile_options(mediasoup_jni PRIVATE
    -ffunction-sections
    -fdata-sections
    -fexceptions
)

target_link_options(mediasoup_jni PRIVATE
    -Wl,--gc-sections
    -Wl,--exclude-libs,ALL
    -Wl,--version-script=${CMAKE_CURRENT_SOURCE_DIR}/exports.map
)

find_library(log-lib log)
find_library(android-lib android)
find_library(gles2-lib GLESv2)
find_library(egl-lib EGL)
find_library(opensles-lib OpenSLES)
find_library(jnigraphics-lib jnigraphics)
find_library(mediandk-lib mediandk)
find_library(z-lib z)

target_link_libraries(mediasoup_jni
    -Wl,--whole-archive
    mediasoupclient
    sdptransform
    webrtc
    -Wl,--no-whole-archive
    ${log-lib}
    ${android-lib}
    ${egl-lib}
    ${gles2-lib}
    ${opensles-lib}
    ${jnigraphics-lib}
    ${mediandk-lib}
    ${z-lib}
    # 若编译 webrtc.a 时开启了 AAudio，取消下一行注释：
    # aaudio
)
