#include "jni_common.hpp"
#include "mediasoupclient.hpp"
#include "Logger.hpp"

namespace {

class AndroidLogHandler : public mediasoupclient::Logger::LogHandlerInterface {
public:
    void OnLog(mediasoupclient::Logger::LogLevel level, char* payload, size_t len) override {
        int prio = ANDROID_LOG_DEBUG;
        switch (level) {
            case mediasoupclient::Logger::LogLevel::LOG_ERROR: prio = ANDROID_LOG_ERROR; break;
            case mediasoupclient::Logger::LogLevel::LOG_WARN:  prio = ANDROID_LOG_WARN;  break;
            case mediasoupclient::Logger::LogLevel::LOG_DEBUG: prio = ANDROID_LOG_DEBUG; break;
            case mediasoupclient::Logger::LogLevel::LOG_TRACE: prio = ANDROID_LOG_VERBOSE; break;
            default: return;
        }
        __android_log_print(prio, "libmediasoupclient", "%.*s", static_cast<int>(len), payload);
    }
};

AndroidLogHandler* g_logHandler = nullptr;

} // namespace

extern "C" {

JNIEXPORT jstring JNICALL
Java_org_mediasoup_droid_MediasoupClient_nativeInit(JNIEnv* env, jobject thiz) {
    mediasoupclient::Initialize();
    std::string ver = mediasoupclient::Version();
    LOGI("libmediasoupclient initialized, version=%s", ver.c_str());
    return msjni::StdStringToJString(env, ver);
}

JNIEXPORT void JNICALL
Java_org_mediasoup_droid_MediasoupClient_nativeCleanup(JNIEnv* env, jobject thiz) {
    mediasoupclient::Cleanup();
    LOGI("libmediasoupclient cleaned up");
}

JNIEXPORT void JNICALL
Java_org_mediasoup_droid_MediasoupClient_nativeSetLogLevel(
        JNIEnv* env, jobject thiz, jint level) {
    mediasoupclient::Logger::SetLogLevel(static_cast<mediasoupclient::Logger::LogLevel>(level));
}

JNIEXPORT void JNICALL
Java_org_mediasoup_droid_MediasoupClient_nativeEnableLogcatHandler(
        JNIEnv* env, jobject thiz) {
    if (!g_logHandler) {
        g_logHandler = new AndroidLogHandler();
    }
    mediasoupclient::Logger::SetHandler(g_logHandler);
}

} // extern "C"
