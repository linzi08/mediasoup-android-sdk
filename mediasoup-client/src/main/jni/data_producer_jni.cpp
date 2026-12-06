#include "data_producer_jni.hpp"
#include "api/data_channel_interface.h"

namespace msjni {

JniDataProducerListener::JniDataProducerListener(JNIEnv* env, jobject listenerObj) {
    listener_ = env->NewGlobalRef(listenerObj);
}

JniDataProducerListener::~JniDataProducerListener() {
    ScopedJniEnv scoped;
    if (scoped.env() && listener_) scoped.env()->DeleteGlobalRef(listener_);
}

static void CallDataProducerVoidMethod(jobject listener, const char* methodName, const std::string& id) {
    ScopedJniEnv scoped;
    JNIEnv* env = scoped.env();
    if (!env || !listener) return;
    jclass cls = env->GetObjectClass(listener);
    jmethodID mid = env->GetMethodID(cls, methodName, "(Ljava/lang/String;)V");
    jstring jId = StdStringToJString(env, id);
    env->CallVoidMethod(listener, mid, jId);
    env->DeleteLocalRef(jId);
    env->DeleteLocalRef(cls);

    std::string err;
    ConsumeJavaException(env, err);
}

void JniDataProducerListener::OnOpen(mediasoupclient::DataProducer* dp) {
    CallDataProducerVoidMethod(listener_, "onOpen", dp->GetId());
}

void JniDataProducerListener::OnClose(mediasoupclient::DataProducer* dp) {
    CallDataProducerVoidMethod(listener_, "onClose", dp->GetId());
}

void JniDataProducerListener::OnTransportClose(mediasoupclient::DataProducer* dp) {
    CallDataProducerVoidMethod(listener_, "onTransportClose", dp->GetId());
}

void JniDataProducerListener::OnBufferedAmountChange(mediasoupclient::DataProducer* dp, uint64_t sentDataSize) {
    ScopedJniEnv scoped;
    JNIEnv* env = scoped.env();
    if (!env || !listener_) return;
    jclass cls = env->GetObjectClass(listener_);
    jmethodID mid = env->GetMethodID(cls, "onBufferedAmountChange", "(Ljava/lang/String;J)V");
    jstring jId = StdStringToJString(env, dp->GetId());
    env->CallVoidMethod(listener_, mid, jId, static_cast<jlong>(sentDataSize));
    env->DeleteLocalRef(jId);
    env->DeleteLocalRef(cls);

    std::string err;
    ConsumeJavaException(env, err);
}

} // namespace msjni

using namespace msjni;

extern "C" {

JNIEXPORT jstring JNICALL
Java_org_mediasoup_droid_DataProducer_nativeGetId(JNIEnv* env, jobject thiz, jlong ptr) {
    return StdStringToJString(env, reinterpret_cast<DataProducerHolder*>(ptr)->dataProducer->GetId());
}

JNIEXPORT jstring JNICALL
Java_org_mediasoup_droid_DataProducer_nativeGetLabel(JNIEnv* env, jobject thiz, jlong ptr) {
    return StdStringToJString(env, reinterpret_cast<DataProducerHolder*>(ptr)->dataProducer->GetLabel());
}

JNIEXPORT jstring JNICALL
Java_org_mediasoup_droid_DataProducer_nativeGetProtocol(JNIEnv* env, jobject thiz, jlong ptr) {
    return StdStringToJString(env, reinterpret_cast<DataProducerHolder*>(ptr)->dataProducer->GetProtocol());
}

JNIEXPORT jstring JNICALL
Java_org_mediasoup_droid_DataProducer_nativeGetSctpStreamParameters(JNIEnv* env, jobject thiz, jlong ptr) {
    return StdStringToJString(env, reinterpret_cast<DataProducerHolder*>(ptr)->dataProducer->GetSctpStreamParameters().dump());
}

JNIEXPORT jstring JNICALL
Java_org_mediasoup_droid_DataProducer_nativeGetAppData(JNIEnv* env, jobject thiz, jlong ptr) {
    return StdStringToJString(env, reinterpret_cast<DataProducerHolder*>(ptr)->dataProducer->GetAppData().dump());
}

JNIEXPORT jint JNICALL
Java_org_mediasoup_droid_DataProducer_nativeGetReadyState(JNIEnv* env, jobject thiz, jlong ptr) {
    return static_cast<jint>(reinterpret_cast<DataProducerHolder*>(ptr)->dataProducer->GetReadyState());
}

JNIEXPORT jlong JNICALL
Java_org_mediasoup_droid_DataProducer_nativeGetBufferedAmount(JNIEnv* env, jobject thiz, jlong ptr) {
    return static_cast<jlong>(reinterpret_cast<DataProducerHolder*>(ptr)->dataProducer->GetBufferedAmount());
}

JNIEXPORT jboolean JNICALL
Java_org_mediasoup_droid_DataProducer_nativeIsClosed(JNIEnv* env, jobject thiz, jlong ptr) {
    return reinterpret_cast<DataProducerHolder*>(ptr)->dataProducer->IsClosed() ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT void JNICALL
Java_org_mediasoup_droid_DataProducer_nativeSendText(JNIEnv* env, jobject thiz, jlong ptr, jstring text) {
    std::string str = JStringToStdString(env, text);
    webrtc::DataBuffer buffer(str);
    reinterpret_cast<DataProducerHolder*>(ptr)->dataProducer->Send(buffer);
}

JNIEXPORT void JNICALL
Java_org_mediasoup_droid_DataProducer_nativeSendBinary(JNIEnv* env, jobject thiz, jlong ptr, jbyteArray data) {
    jsize len = env->GetArrayLength(data);
    jbyte* bytes = env->GetByteArrayElements(data, nullptr);
    // 自动兼容 WebRTC M140 的 webrtc::CopyOnWriteBuffer 与旧版 rtc::CopyOnWriteBuffer
    using CowBuffer = decltype(webrtc::DataBuffer::data);
    CowBuffer cow(reinterpret_cast<const uint8_t*>(bytes), static_cast<size_t>(len));
    webrtc::DataBuffer buffer(cow, true);
    reinterpret_cast<DataProducerHolder*>(ptr)->dataProducer->Send(buffer);
    env->ReleaseByteArrayElements(data, bytes, JNI_ABORT);
}

JNIEXPORT void JNICALL
Java_org_mediasoup_droid_DataProducer_nativeClose(JNIEnv* env, jobject thiz, jlong ptr) {
    reinterpret_cast<DataProducerHolder*>(ptr)->dataProducer->Close();
}

JNIEXPORT void JNICALL
Java_org_mediasoup_droid_DataProducer_nativeReleaseDataProducer(JNIEnv* env, jobject thiz, jlong ptr) {
    delete reinterpret_cast<DataProducerHolder*>(ptr);
}

} // extern "C"
