#include "consumer_jni.hpp"
#include "api/media_stream_interface.h"

namespace msjni {

JniConsumerListener::JniConsumerListener(JNIEnv* env, jobject listenerObj) {
    listener_ = env->NewGlobalRef(listenerObj);
}

JniConsumerListener::~JniConsumerListener() {
    ScopedJniEnv scoped;
    if (scoped.env() && listener_) scoped.env()->DeleteGlobalRef(listener_);
}

void JniConsumerListener::OnTransportClose(mediasoupclient::Consumer* consumer) {
    ScopedJniEnv scoped;
    JNIEnv* env = scoped.env();
    if (!env || !listener_) return;
    jclass cls = env->GetObjectClass(listener_);
    jmethodID mid = env->GetMethodID(cls, "onTransportClose", "(Ljava/lang/String;)V");
    jstring jId = StdStringToJString(env, consumer->GetId());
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
Java_org_mediasoup_droid_Consumer_nativeGetId(JNIEnv* env, jobject thiz, jlong ptr) {
    return StdStringToJString(env, reinterpret_cast<ConsumerHolder*>(ptr)->consumer->GetId());
}

JNIEXPORT jstring JNICALL
Java_org_mediasoup_droid_Consumer_nativeGetProducerId(JNIEnv* env, jobject thiz, jlong ptr) {
    return StdStringToJString(env, reinterpret_cast<ConsumerHolder*>(ptr)->consumer->GetProducerId());
}

JNIEXPORT jstring JNICALL
Java_org_mediasoup_droid_Consumer_nativeGetKind(JNIEnv* env, jobject thiz, jlong ptr) {
    return StdStringToJString(env, reinterpret_cast<ConsumerHolder*>(ptr)->consumer->GetKind());
}

JNIEXPORT jstring JNICALL
Java_org_mediasoup_droid_Consumer_nativeGetRtpParameters(JNIEnv* env, jobject thiz, jlong ptr) {
    return StdStringToJString(env, reinterpret_cast<ConsumerHolder*>(ptr)->consumer->GetRtpParameters().dump());
}

JNIEXPORT jstring JNICALL
Java_org_mediasoup_droid_Consumer_nativeGetAppData(JNIEnv* env, jobject thiz, jlong ptr) {
    return StdStringToJString(env, reinterpret_cast<ConsumerHolder*>(ptr)->consumer->GetAppData().dump());
}

JNIEXPORT jlong JNICALL
Java_org_mediasoup_droid_Consumer_nativeGetTrack(JNIEnv* env, jobject thiz, jlong ptr) {
    auto* track = reinterpret_cast<ConsumerHolder*>(ptr)->consumer->GetTrack();
    if (!track) return 0;
    // Java MediaStreamTrack 构造后会接管一份引用并在 dispose() 时调用 Release()，必须先 AddRef()
    track->AddRef();
    return reinterpret_cast<jlong>(track);
}

JNIEXPORT jstring JNICALL
Java_org_mediasoup_droid_Consumer_nativeGetStats(JNIEnv* env, jobject thiz, jlong ptr) {
    try {
        return StdStringToJString(env, reinterpret_cast<ConsumerHolder*>(ptr)->consumer->GetStats().dump());
    } catch (const std::exception& e) {
        ThrowJavaRuntimeException(env, e.what());
        return StdStringToJString(env, "{}");
    }
}

JNIEXPORT jboolean JNICALL
Java_org_mediasoup_droid_Consumer_nativeIsPaused(JNIEnv* env, jobject thiz, jlong ptr) {
    return reinterpret_cast<ConsumerHolder*>(ptr)->consumer->IsPaused() ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jboolean JNICALL
Java_org_mediasoup_droid_Consumer_nativeIsClosed(JNIEnv* env, jobject thiz, jlong ptr) {
    return reinterpret_cast<ConsumerHolder*>(ptr)->consumer->IsClosed() ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT void JNICALL
Java_org_mediasoup_droid_Consumer_nativePause(JNIEnv* env, jobject thiz, jlong ptr) {
    reinterpret_cast<ConsumerHolder*>(ptr)->consumer->Pause();
}

JNIEXPORT void JNICALL
Java_org_mediasoup_droid_Consumer_nativeResume(JNIEnv* env, jobject thiz, jlong ptr) {
    reinterpret_cast<ConsumerHolder*>(ptr)->consumer->Resume();
}

JNIEXPORT void JNICALL
Java_org_mediasoup_droid_Consumer_nativeClose(JNIEnv* env, jobject thiz, jlong ptr) {
    reinterpret_cast<ConsumerHolder*>(ptr)->consumer->Close();
}

JNIEXPORT void JNICALL
Java_org_mediasoup_droid_Consumer_nativeReleaseConsumer(JNIEnv* env, jobject thiz, jlong ptr) {
    delete reinterpret_cast<ConsumerHolder*>(ptr);
}

} // extern "C"
