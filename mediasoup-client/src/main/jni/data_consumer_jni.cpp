#include "data_consumer_jni.hpp"
#include "api/data_channel_interface.h"

namespace msjni {

JniDataConsumerListener::JniDataConsumerListener(JNIEnv* env, jobject listenerObj) {
    listener_ = env->NewGlobalRef(listenerObj);
}

JniDataConsumerListener::~JniDataConsumerListener() {
    ScopedJniEnv scoped;
    if (scoped.env() && listener_) scoped.env()->DeleteGlobalRef(listener_);
}

static void CallDataConsumerVoidMethod(jobject listener, const char* methodName, const std::string& id) {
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

void JniDataConsumerListener::OnConnecting(mediasoupclient::DataConsumer* dc) {
    CallDataConsumerVoidMethod(listener_, "onConnecting", dc->GetId());
}

void JniDataConsumerListener::OnOpen(mediasoupclient::DataConsumer* dc) {
    CallDataConsumerVoidMethod(listener_, "onOpen", dc->GetId());
}

void JniDataConsumerListener::OnClosing(mediasoupclient::DataConsumer* dc) {
    CallDataConsumerVoidMethod(listener_, "onClosing", dc->GetId());
}

void JniDataConsumerListener::OnClose(mediasoupclient::DataConsumer* dc) {
    CallDataConsumerVoidMethod(listener_, "onClose", dc->GetId());
}

void JniDataConsumerListener::OnTransportClose(mediasoupclient::DataConsumer* dc) {
    CallDataConsumerVoidMethod(listener_, "onTransportClose", dc->GetId());
}

void JniDataConsumerListener::OnMessage(mediasoupclient::DataConsumer* dc, const webrtc::DataBuffer& buffer) {
    ScopedJniEnv scoped;
    JNIEnv* env = scoped.env();
    if (!env || !listener_) return;
    jclass cls = env->GetObjectClass(listener_);
    jmethodID mid = env->GetMethodID(cls, "onMessage", "(Ljava/lang/String;[BZ)V");
    jstring jId = StdStringToJString(env, dc->GetId());
    jbyteArray jData = env->NewByteArray(static_cast<jsize>(buffer.size()));
    env->SetByteArrayRegion(jData, 0, static_cast<jsize>(buffer.size()),
                            reinterpret_cast<const jbyte*>(buffer.data.data()));
    env->CallVoidMethod(listener_, mid, jId, jData, buffer.binary ? JNI_TRUE : JNI_FALSE);
    env->DeleteLocalRef(jId);
    env->DeleteLocalRef(jData);
    env->DeleteLocalRef(cls);

    std::string err;
    ConsumeJavaException(env, err);
}

} // namespace msjni

using namespace msjni;

extern "C" {

JNIEXPORT jstring JNICALL
Java_org_mediasoup_droid_DataConsumer_nativeGetId(JNIEnv* env, jobject thiz, jlong ptr) {
    return StdStringToJString(env, reinterpret_cast<DataConsumerHolder*>(ptr)->dataConsumer->GetId());
}

JNIEXPORT jstring JNICALL
Java_org_mediasoup_droid_DataConsumer_nativeGetDataProducerId(JNIEnv* env, jobject thiz, jlong ptr) {
    return StdStringToJString(env, reinterpret_cast<DataConsumerHolder*>(ptr)->dataConsumer->GetDataProducerId());
}

JNIEXPORT jstring JNICALL
Java_org_mediasoup_droid_DataConsumer_nativeGetLabel(JNIEnv* env, jobject thiz, jlong ptr) {
    return StdStringToJString(env, reinterpret_cast<DataConsumerHolder*>(ptr)->dataConsumer->GetLabel());
}

JNIEXPORT jstring JNICALL
Java_org_mediasoup_droid_DataConsumer_nativeGetProtocol(JNIEnv* env, jobject thiz, jlong ptr) {
    return StdStringToJString(env, reinterpret_cast<DataConsumerHolder*>(ptr)->dataConsumer->GetProtocol());
}

JNIEXPORT jstring JNICALL
Java_org_mediasoup_droid_DataConsumer_nativeGetSctpStreamParameters(JNIEnv* env, jobject thiz, jlong ptr) {
    return StdStringToJString(env, reinterpret_cast<DataConsumerHolder*>(ptr)->dataConsumer->GetSctpStreamParameters().dump());
}

JNIEXPORT jstring JNICALL
Java_org_mediasoup_droid_DataConsumer_nativeGetAppData(JNIEnv* env, jobject thiz, jlong ptr) {
    return StdStringToJString(env, reinterpret_cast<DataConsumerHolder*>(ptr)->dataConsumer->GetAppData().dump());
}

JNIEXPORT jint JNICALL
Java_org_mediasoup_droid_DataConsumer_nativeGetReadyState(JNIEnv* env, jobject thiz, jlong ptr) {
    return static_cast<jint>(reinterpret_cast<DataConsumerHolder*>(ptr)->dataConsumer->GetReadyState());
}

JNIEXPORT jboolean JNICALL
Java_org_mediasoup_droid_DataConsumer_nativeIsClosed(JNIEnv* env, jobject thiz, jlong ptr) {
    return reinterpret_cast<DataConsumerHolder*>(ptr)->dataConsumer->IsClosed() ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT void JNICALL
Java_org_mediasoup_droid_DataConsumer_nativeClose(JNIEnv* env, jobject thiz, jlong ptr) {
    reinterpret_cast<DataConsumerHolder*>(ptr)->dataConsumer->Close();
}

JNIEXPORT void JNICALL
Java_org_mediasoup_droid_DataConsumer_nativeReleaseDataConsumer(JNIEnv* env, jobject thiz, jlong ptr) {
    delete reinterpret_cast<DataConsumerHolder*>(ptr);
}

} // extern "C"
