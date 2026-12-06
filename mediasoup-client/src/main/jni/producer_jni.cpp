#include "producer_jni.hpp"
#include "api/media_stream_interface.h"

namespace msjni {

JniProducerListener::JniProducerListener(JNIEnv* env, jobject listenerObj) {
    listener_ = env->NewGlobalRef(listenerObj);
}

JniProducerListener::~JniProducerListener() {
    ScopedJniEnv scoped;
    if (scoped.env() && listener_) scoped.env()->DeleteGlobalRef(listener_);
}

void JniProducerListener::OnTransportClose(mediasoupclient::Producer* producer) {
    ScopedJniEnv scoped;
    JNIEnv* env = scoped.env();
    if (!env || !listener_) return;
    jclass cls = env->GetObjectClass(listener_);
    jmethodID mid = env->GetMethodID(cls, "onTransportClose", "(Ljava/lang/String;)V");
    jstring jId = StdStringToJString(env, producer->GetId());
    env->CallVoidMethod(listener_, mid, jId);
    env->DeleteLocalRef(jId);
    env->DeleteLocalRef(cls);

    std::string err;
    ConsumeJavaException(env, err);
}

} // namespace msjni

using namespace msjni;

extern "C" {

JNIEXPORT jstring JNICALL
Java_org_mediasoup_droid_Producer_nativeGetId(JNIEnv* env, jobject thiz, jlong ptr) {
    return StdStringToJString(env, reinterpret_cast<ProducerHolder*>(ptr)->producer->GetId());
}

JNIEXPORT jstring JNICALL
Java_org_mediasoup_droid_Producer_nativeGetKind(JNIEnv* env, jobject thiz, jlong ptr) {
    return StdStringToJString(env, reinterpret_cast<ProducerHolder*>(ptr)->producer->GetKind());
}

JNIEXPORT jstring JNICALL
Java_org_mediasoup_droid_Producer_nativeGetRtpParameters(JNIEnv* env, jobject thiz, jlong ptr) {
    return StdStringToJString(env, reinterpret_cast<ProducerHolder*>(ptr)->producer->GetRtpParameters().dump());
}

JNIEXPORT jstring JNICALL
Java_org_mediasoup_droid_Producer_nativeGetAppData(JNIEnv* env, jobject thiz, jlong ptr) {
    return StdStringToJString(env, reinterpret_cast<ProducerHolder*>(ptr)->producer->GetAppData().dump());
}

JNIEXPORT jstring JNICALL
Java_org_mediasoup_droid_Producer_nativeGetStats(JNIEnv* env, jobject thiz, jlong ptr) {
    try {
        return StdStringToJString(env, reinterpret_cast<ProducerHolder*>(ptr)->producer->GetStats().dump());
    } catch (const std::exception& e) {
        ThrowJavaRuntimeException(env, e.what());
        return StdStringToJString(env, "{}");
    }
}

JNIEXPORT jboolean JNICALL
Java_org_mediasoup_droid_Producer_nativeIsPaused(JNIEnv* env, jobject thiz, jlong ptr) {
    return reinterpret_cast<ProducerHolder*>(ptr)->producer->IsPaused() ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jboolean JNICALL
Java_org_mediasoup_droid_Producer_nativeIsClosed(JNIEnv* env, jobject thiz, jlong ptr) {
    return reinterpret_cast<ProducerHolder*>(ptr)->producer->IsClosed() ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jint JNICALL
Java_org_mediasoup_droid_Producer_nativeGetMaxSpatialLayer(JNIEnv* env, jobject thiz, jlong ptr) {
    return static_cast<jint>(reinterpret_cast<ProducerHolder*>(ptr)->producer->GetMaxSpatialLayer());
}

JNIEXPORT void JNICALL
Java_org_mediasoup_droid_Producer_nativePause(JNIEnv* env, jobject thiz, jlong ptr) {
    reinterpret_cast<ProducerHolder*>(ptr)->producer->Pause();
}

JNIEXPORT void JNICALL
Java_org_mediasoup_droid_Producer_nativeResume(JNIEnv* env, jobject thiz, jlong ptr) {
    reinterpret_cast<ProducerHolder*>(ptr)->producer->Resume();
}

JNIEXPORT void JNICALL
Java_org_mediasoup_droid_Producer_nativeReplaceTrack(
        JNIEnv* env, jobject thiz, jlong ptr, jlong nativeTrackPtr) {
    try {
        auto* track = reinterpret_cast<webrtc::MediaStreamTrackInterface*>(nativeTrackPtr);
        reinterpret_cast<ProducerHolder*>(ptr)->producer->ReplaceTrack(track);
    } catch (const std::exception& e) {
        ThrowJavaRuntimeException(env, e.what());
    }
}

JNIEXPORT void JNICALL
Java_org_mediasoup_droid_Producer_nativeSetMaxSpatialLayer(
        JNIEnv* env, jobject thiz, jlong ptr, jint spatialLayer) {
    try {
        reinterpret_cast<ProducerHolder*>(ptr)->producer->SetMaxSpatialLayer(static_cast<uint8_t>(spatialLayer));
    } catch (const std::exception& e) {
        ThrowJavaRuntimeException(env, e.what());
    }
}

JNIEXPORT void JNICALL
Java_org_mediasoup_droid_Producer_nativeClose(JNIEnv* env, jobject thiz, jlong ptr) {
    reinterpret_cast<ProducerHolder*>(ptr)->producer->Close();
}

JNIEXPORT void JNICALL
Java_org_mediasoup_droid_Producer_nativeReleaseProducer(JNIEnv* env, jobject thiz, jlong ptr) {
    delete reinterpret_cast<ProducerHolder*>(ptr);
}

} // extern "C"
