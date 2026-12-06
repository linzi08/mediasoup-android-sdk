#pragma once

#include <jni.h>
#include <string>
#include <vector>
#include <stdexcept>
#include <android/log.h>

#include "PeerConnection.hpp"
#include "nlohmann/json.hpp"
#include "api/rtp_parameters.h"

#define LOG_TAG "MediasoupJNI"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO,  LOG_TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN,  LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

namespace msjni {

JavaVM* GetJavaVM();

class ScopedJniEnv {
public:
    ScopedJniEnv();
    ~ScopedJniEnv();
    JNIEnv* env() const { return env_; }

private:
    JNIEnv* env_ = nullptr;
    bool attached_ = false;
};

std::string JStringToStdString(JNIEnv* env, jstring jstr);
jstring StdStringToJString(JNIEnv* env, const std::string& str);
nlohmann::json ParseJsonOrEmpty(JNIEnv* env, jstring jstr);
void ThrowJavaRuntimeException(JNIEnv* env, const std::string& msg);

/**
 * 检查并清除 Java 异常，将其转为异常描述字符串（供 std::promise::set_exception 使用）
 */
bool ConsumeJavaException(JNIEnv* env, std::string& outError);

/**
 * 填充 mediasoupclient::PeerConnection::Options（绑定 Java PeerConnectionFactory + ICE 配置）
 */
bool FillPeerConnectionOptions(
        JNIEnv* env,
        jlong nativeFactoryPtr,
        jstring iceServersJson,
        jboolean forceRelay,
        mediasoupclient::PeerConnection::Options& outOptions);

/**
 * 将 JSON 数组解析为 std::vector<webrtc::RtpEncodingParameters>
 */
std::vector<webrtc::RtpEncodingParameters> ParseRtpEncodings(const std::string& encodingsJson);

} // namespace msjni
