#include "jni_common.hpp"
#include "api/peer_connection_interface.h"
#include "sdk/android/native_api/base/init.h"

// 如果你的 include/webrtc 中包含 sdk/android/native_api/base/init.h，
// 取消下面两行注释以在 JNI_OnLoad 中初始化 WebRTC Android JVM 环境：
// #include "sdk/android/native_api/base/init.h"
// #define HAS_WEBRTC_INIT_ANDROID 1

static JavaVM* g_jvm = nullptr;

extern "C" JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM* vm, void* reserved) {
    g_jvm = vm;
    __android_log_print(ANDROID_LOG_INFO, "mediasoup_jni", "JNI_OnLoad enter, vm=%p", vm);
// #ifdef HAS_WEBRTC_INIT_ANDROID
    webrtc::InitAndroid(vm);
    __android_log_print(ANDROID_LOG_INFO, "mediasoup_jni", "InitAndroid done");
// #endif
    LOGI("JNI_OnLoad completed");
    return JNI_VERSION_1_6;
}

namespace msjni {

JavaVM* GetJavaVM() {
    return g_jvm;
}

ScopedJniEnv::ScopedJniEnv() {
    if (!g_jvm) return;
    if (g_jvm->GetEnv(reinterpret_cast<void**>(&env_), JNI_VERSION_1_6) == JNI_EDETACHED) {
        if (g_jvm->AttachCurrentThread(&env_, nullptr) == 0) {
            attached_ = true;
        }
    }
}

ScopedJniEnv::~ScopedJniEnv() {
    if (attached_ && g_jvm) {
        g_jvm->DetachCurrentThread();
    }
}

std::string JStringToStdString(JNIEnv* env, jstring jstr) {
    if (!jstr) return "";
    const char* chars = env->GetStringUTFChars(jstr, nullptr);
    std::string out(chars ? chars : "");
    if (chars) env->ReleaseStringUTFChars(jstr, chars);
    return out;
}

jstring StdStringToJString(JNIEnv* env, const std::string& str) {
    return env->NewStringUTF(str.c_str());
}

nlohmann::json ParseJsonOrEmpty(JNIEnv* env, jstring jstr) {
    std::string s = JStringToStdString(env, jstr);
    if (s.empty()) return nlohmann::json::object();
    return nlohmann::json::parse(s);
}

void ThrowJavaRuntimeException(JNIEnv* env, const std::string& msg) {
    if (env->ExceptionCheck()) return;
    jclass cls = env->FindClass("java/lang/RuntimeException");
    if (cls) {
        env->ThrowNew(cls, msg.c_str());
        env->DeleteLocalRef(cls);
    }
}

bool ConsumeJavaException(JNIEnv* env, std::string& outError) {
    if (!env || !env->ExceptionCheck()) return false;
    jthrowable exc = env->ExceptionOccurred();
    env->ExceptionClear();
    outError = "Java exception thrown in JNI callback";
    if (exc) {
        jclass cls = env->GetObjectClass(exc);
        jmethodID mid = env->GetMethodID(cls, "toString", "()Ljava/lang/String;");
        if (mid) {
            auto jMsg = reinterpret_cast<jstring>(env->CallObjectMethod(exc, mid));
            if (jMsg) {
                outError = JStringToStdString(env, jMsg);
                env->DeleteLocalRef(jMsg);
            }
        }
        env->DeleteLocalRef(cls);
        env->DeleteLocalRef(exc);
    }
    LOGE("%s", outError.c_str());
    return true;
}

bool FillPeerConnectionOptions(
        JNIEnv* env,
        jlong nativeFactoryPtr,
        jstring iceServersJson,
        jboolean forceRelay,
        mediasoupclient::PeerConnection::Options& outOptions) {
    bool configured = false;

    if (nativeFactoryPtr != 0) {
        outOptions.factory = reinterpret_cast<webrtc::PeerConnectionFactoryInterface*>(nativeFactoryPtr);
        configured = true;
    }

    std::string serversRaw = JStringToStdString(env, iceServersJson);
    if (!serversRaw.empty()) {
        auto arr = nlohmann::json::parse(serversRaw);
        if (arr.is_array()) {
            for (const auto& item : arr) {
                webrtc::PeerConnectionInterface::IceServer server;
                if (item.contains("urls")) {
                    if (item["urls"].is_array()) {
                        for (const auto& u : item["urls"]) {
                            if (u.is_string()) server.urls.push_back(u.get<std::string>());
                        }
                    } else if (item["urls"].is_string()) {
                        server.urls.push_back(item["urls"].get<std::string>());
                    }
                }
                if (item.contains("username") && item["username"].is_string()) {
                    server.username = item["username"].get<std::string>();
                }
                if (item.contains("credential") && item["credential"].is_string()) {
                    server.password = item["credential"].get<std::string>();
                }
                if (!server.urls.empty()) {
                    outOptions.config.servers.push_back(server);
                    configured = true;
                }
            }
        }
    }

    if (forceRelay == JNI_TRUE) {
        outOptions.config.type = webrtc::PeerConnectionInterface::kRelay;
        configured = true;
    }

    return configured;
}

std::vector<webrtc::RtpEncodingParameters> ParseRtpEncodings(const std::string& encodingsJson) {
    std::vector<webrtc::RtpEncodingParameters> result;
    if (encodingsJson.empty()) return result;

    auto arr = nlohmann::json::parse(encodingsJson);
    if (!arr.is_array()) return result;

    for (const auto& item : arr) {
        webrtc::RtpEncodingParameters enc;
        if (item.contains("rid") && item["rid"].is_string()) {
            enc.rid = item["rid"].get<std::string>();
        }
        if (item.contains("active") && item["active"].is_boolean()) {
            enc.active = item["active"].get<bool>();
        }
        if (item.contains("maxBitrateBps") && item["maxBitrateBps"].is_number_integer()) {
            enc.max_bitrate_bps = item["maxBitrateBps"].get<int>();
        }
        if (item.contains("minBitrateBps") && item["minBitrateBps"].is_number_integer()) {
            enc.min_bitrate_bps = item["minBitrateBps"].get<int>();
        }
        if (item.contains("maxFramerate") && item["maxFramerate"].is_number()) {
            enc.max_framerate = item["maxFramerate"].get<double>();
        }
        if (item.contains("scaleResolutionDownBy") && item["scaleResolutionDownBy"].is_number()) {
            enc.scale_resolution_down_by = item["scaleResolutionDownBy"].get<double>();
        }
        if (item.contains("numTemporalLayers") && item["numTemporalLayers"].is_number_integer()) {
            enc.num_temporal_layers = item["numTemporalLayers"].get<int>();
        }
        result.push_back(enc);
    }
    return result;
}

} // namespace msjni
