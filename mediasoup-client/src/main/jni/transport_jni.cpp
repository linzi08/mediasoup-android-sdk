#include "transport_jni.hpp"
#include "producer_jni.hpp"
#include "consumer_jni.hpp"
#include "data_producer_jni.hpp"
#include "data_consumer_jni.hpp"
#include "api/media_stream_interface.h"

namespace msjni {

static std::future<void> InvokeOnConnect(
        jobject listener, mediasoupclient::Transport* transport, const nlohmann::json& dtlsParameters) {
    std::promise<void> promise;
    ScopedJniEnv scoped;
    JNIEnv* env = scoped.env();
    if (env && listener) {
        jclass cls = env->GetObjectClass(listener);
        jmethodID mid = env->GetMethodID(cls, "onConnect", "(Ljava/lang/String;Ljava/lang/String;)V");
        jstring jId = StdStringToJString(env, transport->GetId());
        jstring jDtls = StdStringToJString(env, dtlsParameters.dump());
        env->CallVoidMethod(listener, mid, jId, jDtls);
        env->DeleteLocalRef(jId);
        env->DeleteLocalRef(jDtls);
        env->DeleteLocalRef(cls);

        std::string err;
        if (ConsumeJavaException(env, err)) {
            promise.set_exception(std::make_exception_ptr(std::runtime_error(err)));
            return promise.get_future();
        }
    }
    promise.set_value();
    return promise.get_future();
}

static void InvokeOnConnectionStateChange(
        jobject listener, mediasoupclient::Transport* transport, const std::string& state) {
    ScopedJniEnv scoped;
    JNIEnv* env = scoped.env();
    if (!env || !listener) return;

    jclass cls = env->GetObjectClass(listener);
    jmethodID mid = env->GetMethodID(cls, "onConnectionStateChange", "(Ljava/lang/String;Ljava/lang/String;)V");
    jstring jId = StdStringToJString(env, transport->GetId());
    jstring jState = StdStringToJString(env, state);
    env->CallVoidMethod(listener, mid, jId, jState);
    env->DeleteLocalRef(jId);
    env->DeleteLocalRef(jState);
    env->DeleteLocalRef(cls);

    std::string err;
    ConsumeJavaException(env, err);
}

// ---------------- JniSendTransportListener ----------------
JniSendTransportListener::JniSendTransportListener(JNIEnv* env, jobject listenerObj) {
    listener_ = env->NewGlobalRef(listenerObj);
}

JniSendTransportListener::~JniSendTransportListener() {
    ScopedJniEnv scoped;
    if (scoped.env() && listener_) {
        scoped.env()->DeleteGlobalRef(listener_);
    }
}

std::future<void> JniSendTransportListener::OnConnect(
        mediasoupclient::Transport* transport, const nlohmann::json& dtlsParameters) {
    return InvokeOnConnect(listener_, transport, dtlsParameters);
}

void JniSendTransportListener::OnConnectionStateChange(
        mediasoupclient::Transport* transport, const std::string& connectionState) {
    InvokeOnConnectionStateChange(listener_, transport, connectionState);
}

std::future<std::string> JniSendTransportListener::OnProduce(
        mediasoupclient::SendTransport* transport,
        const std::string& kind,
        nlohmann::json rtpParameters,
        const nlohmann::json& appData) {
    std::promise<std::string> promise;
    std::string producerId;

    ScopedJniEnv scoped;
    JNIEnv* env = scoped.env();
    if (env && listener_) {
        jclass cls = env->GetObjectClass(listener_);
        jmethodID mid = env->GetMethodID(
                cls, "onProduce",
                "(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;)Ljava/lang/String;");
        jstring jId = StdStringToJString(env, transport->GetId());
        jstring jKind = StdStringToJString(env, kind);
        jstring jRtp = StdStringToJString(env, rtpParameters.dump());
        jstring jApp = StdStringToJString(env, appData.dump());
        auto jRes = reinterpret_cast<jstring>(env->CallObjectMethod(listener_, mid, jId, jKind, jRtp, jApp));
        env->DeleteLocalRef(jId);
        env->DeleteLocalRef(jKind);
        env->DeleteLocalRef(jRtp);
        env->DeleteLocalRef(jApp);
        env->DeleteLocalRef(cls);

        std::string err;
        if (ConsumeJavaException(env, err)) {
            if (jRes) env->DeleteLocalRef(jRes);
            promise.set_exception(std::make_exception_ptr(std::runtime_error(err)));
            return promise.get_future();
        }
        producerId = JStringToStdString(env, jRes);
        if (jRes) env->DeleteLocalRef(jRes);
    }
    promise.set_value(producerId);
    return promise.get_future();
}

std::future<std::string> JniSendTransportListener::OnProduceData(
        mediasoupclient::SendTransport* transport,
        const nlohmann::json& sctpStreamParameters,
        const std::string& label,
        const std::string& protocol,
        const nlohmann::json& appData) {
    std::promise<std::string> promise;
    std::string dataProducerId;

    ScopedJniEnv scoped;
    JNIEnv* env = scoped.env();
    if (env && listener_) {
        jclass cls = env->GetObjectClass(listener_);
        jmethodID mid = env->GetMethodID(
                cls, "onProduceData",
                "(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;)Ljava/lang/String;");
        jstring jId = StdStringToJString(env, transport->GetId());
        jstring jSctp = StdStringToJString(env, sctpStreamParameters.dump());
        jstring jLabel = StdStringToJString(env, label);
        jstring jProto = StdStringToJString(env, protocol);
        jstring jApp = StdStringToJString(env, appData.dump());
        auto jRes = reinterpret_cast<jstring>(env->CallObjectMethod(listener_, mid, jId, jSctp, jLabel, jProto, jApp));
        env->DeleteLocalRef(jId);
        env->DeleteLocalRef(jSctp);
        env->DeleteLocalRef(jLabel);
        env->DeleteLocalRef(jProto);
        env->DeleteLocalRef(jApp);
        env->DeleteLocalRef(cls);

        std::string err;
        if (ConsumeJavaException(env, err)) {
            if (jRes) env->DeleteLocalRef(jRes);
            promise.set_exception(std::make_exception_ptr(std::runtime_error(err)));
            return promise.get_future();
        }
        dataProducerId = JStringToStdString(env, jRes);
        if (jRes) env->DeleteLocalRef(jRes);
    }
    promise.set_value(dataProducerId);
    return promise.get_future();
}

// ---------------- JniRecvTransportListener ----------------
JniRecvTransportListener::JniRecvTransportListener(JNIEnv* env, jobject listenerObj) {
    listener_ = env->NewGlobalRef(listenerObj);
}

JniRecvTransportListener::~JniRecvTransportListener() {
    ScopedJniEnv scoped;
    if (scoped.env() && listener_) {
        scoped.env()->DeleteGlobalRef(listener_);
    }
}

std::future<void> JniRecvTransportListener::OnConnect(
        mediasoupclient::Transport* transport, const nlohmann::json& dtlsParameters) {
    return InvokeOnConnect(listener_, transport, dtlsParameters);
}

void JniRecvTransportListener::OnConnectionStateChange(
        mediasoupclient::Transport* transport, const std::string& connectionState) {
    InvokeOnConnectionStateChange(listener_, transport, connectionState);
}

} // namespace msjni

using namespace msjni;

extern "C" {

// ============================================================================
// Transport (Base)
// ============================================================================
JNIEXPORT jstring JNICALL
Java_org_mediasoup_droid_Transport_nativeGetId(JNIEnv* env, jobject thiz, jlong ptr) {
    return StdStringToJString(env, reinterpret_cast<TransportHolder*>(ptr)->transport->GetId());
}

JNIEXPORT jstring JNICALL
Java_org_mediasoup_droid_Transport_nativeGetConnectionState(JNIEnv* env, jobject thiz, jlong ptr) {
    return StdStringToJString(env, reinterpret_cast<TransportHolder*>(ptr)->transport->GetConnectionState());
}

JNIEXPORT jstring JNICALL
Java_org_mediasoup_droid_Transport_nativeGetAppData(JNIEnv* env, jobject thiz, jlong ptr) {
    return StdStringToJString(env, reinterpret_cast<TransportHolder*>(ptr)->transport->GetAppData().dump());
}

JNIEXPORT jstring JNICALL
Java_org_mediasoup_droid_Transport_nativeGetStats(JNIEnv* env, jobject thiz, jlong ptr) {
    try {
        return StdStringToJString(env, reinterpret_cast<TransportHolder*>(ptr)->transport->GetStats().dump());
    } catch (const std::exception& e) {
        ThrowJavaRuntimeException(env, e.what());
        return StdStringToJString(env, "{}");
    }
}

JNIEXPORT jboolean JNICALL
Java_org_mediasoup_droid_Transport_nativeIsClosed(JNIEnv* env, jobject thiz, jlong ptr) {
    return reinterpret_cast<TransportHolder*>(ptr)->transport->IsClosed() ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT void JNICALL
Java_org_mediasoup_droid_Transport_nativeRestartIce(
        JNIEnv* env, jobject thiz, jlong ptr, jstring iceParamsStr) {
    try {
        reinterpret_cast<TransportHolder*>(ptr)->transport->RestartIce(
                nlohmann::json::parse(JStringToStdString(env, iceParamsStr)));
    } catch (const std::exception& e) {
        ThrowJavaRuntimeException(env, e.what());
    }
}

JNIEXPORT void JNICALL
Java_org_mediasoup_droid_Transport_nativeUpdateIceServers(
        JNIEnv* env, jobject thiz, jlong ptr, jstring iceServersStr) {
    try {
        reinterpret_cast<TransportHolder*>(ptr)->transport->UpdateIceServers(
                nlohmann::json::parse(JStringToStdString(env, iceServersStr)));
    } catch (const std::exception& e) {
        ThrowJavaRuntimeException(env, e.what());
    }
}

JNIEXPORT void JNICALL
Java_org_mediasoup_droid_Transport_nativeClose(JNIEnv* env, jobject thiz, jlong ptr) {
    reinterpret_cast<TransportHolder*>(ptr)->transport->Close();
}

JNIEXPORT void JNICALL
Java_org_mediasoup_droid_Transport_nativeReleaseTransport(JNIEnv* env, jobject thiz, jlong ptr) {
    delete reinterpret_cast<TransportHolder*>(ptr);
}

// ============================================================================
// SendTransport: Produce & ProduceData
// ============================================================================
JNIEXPORT jlong JNICALL
Java_org_mediasoup_droid_SendTransport_nativeProduce(
        JNIEnv* env, jobject thiz, jlong ptr, jlong nativeTrackPtr,
        jstring encodingsStr, jstring codecOptionsStr, jstring codecStr,
        jstring appDataStr, jobject listenerObj) {
    auto* holder = reinterpret_cast<TransportHolder*>(ptr);
    auto* sendTransport = static_cast<mediasoupclient::SendTransport*>(holder->transport);
    auto* track = reinterpret_cast<webrtc::MediaStreamTrackInterface*>(nativeTrackPtr);

    try {
        auto encodings = ParseRtpEncodings(JStringToStdString(env, encodingsStr));
        const auto* encodingsPtr = encodings.empty() ? nullptr : &encodings;

        nlohmann::json codecOptions;
        std::string codecOptRaw = JStringToStdString(env, codecOptionsStr);
        const nlohmann::json* codecOptionsPtr = nullptr;
        if (!codecOptRaw.empty()) {
            codecOptions = nlohmann::json::parse(codecOptRaw);
            codecOptionsPtr = &codecOptions;
        }

        nlohmann::json codec;
        std::string codecRaw = JStringToStdString(env, codecStr);
        const nlohmann::json* codecPtr = nullptr;
        if (!codecRaw.empty()) {
            codec = nlohmann::json::parse(codecRaw);
            codecPtr = &codec;
        }

        auto appData = ParseJsonOrEmpty(env, appDataStr);

        auto* prodHolder = new ProducerHolder();
        prodHolder->listener = new JniProducerListener(env, listenerObj);
        prodHolder->producer = sendTransport->Produce(
                prodHolder->listener, track, encodingsPtr, codecOptionsPtr, codecPtr, appData);
        return reinterpret_cast<jlong>(prodHolder);
    } catch (const std::exception& e) {
        LOGE("SendTransport::Produce failed: %s", e.what());
        ThrowJavaRuntimeException(env, e.what());
        return 0;
    }
}

JNIEXPORT jlong JNICALL
Java_org_mediasoup_droid_SendTransport_nativeProduceData(
        JNIEnv* env, jobject thiz, jlong ptr,
        jstring labelStr, jstring protocolStr, jboolean ordered,
        jint maxRetransmits, jint maxPacketLifeTime, jstring appDataStr, jobject listenerObj) {
    auto* holder = reinterpret_cast<TransportHolder*>(ptr);
    auto* sendTransport = static_cast<mediasoupclient::SendTransport*>(holder->transport);

    try {
        auto* dpHolder = new DataProducerHolder();
        dpHolder->listener = new JniDataProducerListener(env, listenerObj);
        dpHolder->dataProducer = sendTransport->ProduceData(
                dpHolder->listener,
                JStringToStdString(env, labelStr),
                JStringToStdString(env, protocolStr),
                ordered == JNI_TRUE,
                maxRetransmits,
                maxPacketLifeTime,
                ParseJsonOrEmpty(env, appDataStr));
        return reinterpret_cast<jlong>(dpHolder);
    } catch (const std::exception& e) {
        LOGE("SendTransport::ProduceData failed: %s", e.what());
        ThrowJavaRuntimeException(env, e.what());
        return 0;
    }
}

// ============================================================================
// RecvTransport: Consume & ConsumeData
// ============================================================================
JNIEXPORT jlong JNICALL
Java_org_mediasoup_droid_RecvTransport_nativeConsume(
        JNIEnv* env, jobject thiz, jlong ptr,
        jstring idStr, jstring producerIdStr, jstring kindStr,
        jstring rtpParamsStr, jstring appDataStr, jobject listenerObj) {
    auto* holder = reinterpret_cast<TransportHolder*>(ptr);
    auto* recvTransport = static_cast<mediasoupclient::RecvTransport*>(holder->transport);

    try {
        auto rtpParams = nlohmann::json::parse(JStringToStdString(env, rtpParamsStr));
        auto appData = ParseJsonOrEmpty(env, appDataStr);

        auto* consHolder = new ConsumerHolder();
        consHolder->listener = new JniConsumerListener(env, listenerObj);
        consHolder->consumer = recvTransport->Consume(
                consHolder->listener,
                JStringToStdString(env, idStr),
                JStringToStdString(env, producerIdStr),
                JStringToStdString(env, kindStr),
                &rtpParams,
                appData);
        return reinterpret_cast<jlong>(consHolder);
    } catch (const std::exception& e) {
        LOGE("RecvTransport::Consume failed: %s", e.what());
        ThrowJavaRuntimeException(env, e.what());
        return 0;
    }
}

JNIEXPORT jlong JNICALL
Java_org_mediasoup_droid_RecvTransport_nativeConsumeData(
        JNIEnv* env, jobject thiz, jlong ptr,
        jstring idStr, jstring producerIdStr, jint streamId,
        jstring labelStr, jstring protocolStr, jstring appDataStr, jobject listenerObj) {
    auto* holder = reinterpret_cast<TransportHolder*>(ptr);
    auto* recvTransport = static_cast<mediasoupclient::RecvTransport*>(holder->transport);

    try {
        auto* dcHolder = new DataConsumerHolder();
        dcHolder->listener = new JniDataConsumerListener(env, listenerObj);
        dcHolder->dataConsumer = recvTransport->ConsumeData(
                dcHolder->listener,
                JStringToStdString(env, idStr),
                JStringToStdString(env, producerIdStr),
                static_cast<uint16_t>(streamId),
                JStringToStdString(env, labelStr),
                JStringToStdString(env, protocolStr),
                ParseJsonOrEmpty(env, appDataStr));
        return reinterpret_cast<jlong>(dcHolder);
    } catch (const std::exception& e) {
        LOGE("RecvTransport::ConsumeData failed: %s", e.what());
        ThrowJavaRuntimeException(env, e.what());
        return 0;
    }
}

} // extern "C"
