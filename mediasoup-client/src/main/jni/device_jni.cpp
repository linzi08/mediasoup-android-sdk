#include "jni_common.hpp"
#include "transport_jni.hpp"
#include "Device.hpp"

using namespace msjni;

extern "C" {

JNIEXPORT jlong JNICALL
Java_org_mediasoup_droid_Device_nativeCreateDevice(JNIEnv* env, jobject thiz) {
    return reinterpret_cast<jlong>(new mediasoupclient::Device());
}

JNIEXPORT jboolean JNICALL
Java_org_mediasoup_droid_Device_nativeLoad(
        JNIEnv* env, jobject thiz, jlong devicePtr, jstring rtpCapsStr,
        jlong factoryPtr, jstring iceServersStr, jboolean forceRelay) {
    auto* device = reinterpret_cast<mediasoupclient::Device*>(devicePtr);
    try {
        auto rtpCaps = nlohmann::json::parse(JStringToStdString(env, rtpCapsStr));
        mediasoupclient::PeerConnection::Options pcOptions;
        bool hasOptions = FillPeerConnectionOptions(env, factoryPtr, iceServersStr, forceRelay, pcOptions);
        device->Load(rtpCaps, hasOptions ? &pcOptions : nullptr);
        return JNI_TRUE;
    } catch (const std::exception& e) {
        LOGE("Device::Load failed: %s", e.what());
        ThrowJavaRuntimeException(env, e.what());
        return JNI_FALSE;
    }
}

JNIEXPORT jboolean JNICALL
Java_org_mediasoup_droid_Device_nativeIsLoaded(
        JNIEnv* env, jobject thiz, jlong devicePtr) {
    return reinterpret_cast<mediasoupclient::Device*>(devicePtr)->IsLoaded() ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jstring JNICALL
Java_org_mediasoup_droid_Device_nativeGetRtpCapabilities(
        JNIEnv* env, jobject thiz, jlong devicePtr) {
    try {
        auto* device = reinterpret_cast<mediasoupclient::Device*>(devicePtr);
        return StdStringToJString(env, device->GetRtpCapabilities().dump());
    } catch (const std::exception& e) {
        ThrowJavaRuntimeException(env, e.what());
        return StdStringToJString(env, "{}");
    }
}

JNIEXPORT jstring JNICALL
Java_org_mediasoup_droid_Device_nativeGetSctpCapabilities(
        JNIEnv* env, jobject thiz, jlong devicePtr) {
    try {
        auto* device = reinterpret_cast<mediasoupclient::Device*>(devicePtr);
        return StdStringToJString(env, device->GetSctpCapabilities().dump());
    } catch (const std::exception& e) {
        ThrowJavaRuntimeException(env, e.what());
        return StdStringToJString(env, "{}");
    }
}

JNIEXPORT jboolean JNICALL
Java_org_mediasoup_droid_Device_nativeCanProduce(
        JNIEnv* env, jobject thiz, jlong devicePtr, jstring kindStr) {
    try {
        auto* device = reinterpret_cast<mediasoupclient::Device*>(devicePtr);
        return device->CanProduce(JStringToStdString(env, kindStr)) ? JNI_TRUE : JNI_FALSE;
    } catch (const std::exception& e) {
        ThrowJavaRuntimeException(env, e.what());
        return JNI_FALSE;
    }
}

JNIEXPORT jlong JNICALL
Java_org_mediasoup_droid_Device_nativeCreateSendTransport(
        JNIEnv* env, jobject thiz, jlong devicePtr,
        jstring idStr, jstring iceParamsStr, jstring iceCandsStr,
        jstring dtlsParamsStr, jstring sctpParamsStr,
        jlong factoryPtr, jstring iceServersStr, jboolean forceRelay,
        jstring appDataStr, jobject listenerObj) {
    auto* device = reinterpret_cast<mediasoupclient::Device*>(devicePtr);
    try {
        auto id = JStringToStdString(env, idStr);
        auto iceParams = nlohmann::json::parse(JStringToStdString(env, iceParamsStr));
        auto iceCands = nlohmann::json::parse(JStringToStdString(env, iceCandsStr));
        auto dtlsParams = nlohmann::json::parse(JStringToStdString(env, dtlsParamsStr));
        auto appData = ParseJsonOrEmpty(env, appDataStr);

        mediasoupclient::PeerConnection::Options pcOptions;
        const auto* pcOptPtr = FillPeerConnectionOptions(env, factoryPtr, iceServersStr, forceRelay, pcOptions)
                ? &pcOptions : nullptr;

        auto* holder = new TransportHolder();
        holder->sendListener = new JniSendTransportListener(env, listenerObj);

        std::string sctpRaw = JStringToStdString(env, sctpParamsStr);
        if (!sctpRaw.empty()) {
            auto sctpParams = nlohmann::json::parse(sctpRaw);
            holder->transport = device->CreateSendTransport(
                    holder->sendListener, id, iceParams, iceCands, dtlsParams, sctpParams, pcOptPtr, appData);
        } else {
            holder->transport = device->CreateSendTransport(
                    holder->sendListener, id, iceParams, iceCands, dtlsParams, pcOptPtr, appData);
        }
        return reinterpret_cast<jlong>(holder);
    } catch (const std::exception& e) {
        LOGE("CreateSendTransport failed: %s", e.what());
        ThrowJavaRuntimeException(env, e.what());
        return 0;
    }
}

JNIEXPORT jlong JNICALL
Java_org_mediasoup_droid_Device_nativeCreateRecvTransport(
        JNIEnv* env, jobject thiz, jlong devicePtr,
        jstring idStr, jstring iceParamsStr, jstring iceCandsStr,
        jstring dtlsParamsStr, jstring sctpParamsStr,
        jlong factoryPtr, jstring iceServersStr, jboolean forceRelay,
        jstring appDataStr, jobject listenerObj) {
    auto* device = reinterpret_cast<mediasoupclient::Device*>(devicePtr);
    try {
        auto id = JStringToStdString(env, idStr);
        auto iceParams = nlohmann::json::parse(JStringToStdString(env, iceParamsStr));
        auto iceCands = nlohmann::json::parse(JStringToStdString(env, iceCandsStr));
        auto dtlsParams = nlohmann::json::parse(JStringToStdString(env, dtlsParamsStr));
        auto appData = ParseJsonOrEmpty(env, appDataStr);

        mediasoupclient::PeerConnection::Options pcOptions;
        const auto* pcOptPtr = FillPeerConnectionOptions(env, factoryPtr, iceServersStr, forceRelay, pcOptions)
                ? &pcOptions : nullptr;

        auto* holder = new TransportHolder();
        holder->recvListener = new JniRecvTransportListener(env, listenerObj);

        std::string sctpRaw = JStringToStdString(env, sctpParamsStr);
        if (!sctpRaw.empty()) {
            auto sctpParams = nlohmann::json::parse(sctpRaw);
            holder->transport = device->CreateRecvTransport(
                    holder->recvListener, id, iceParams, iceCands, dtlsParams, sctpParams, pcOptPtr, appData);
        } else {
            holder->transport = device->CreateRecvTransport(
                    holder->recvListener, id, iceParams, iceCands, dtlsParams, pcOptPtr, appData);
        }
        return reinterpret_cast<jlong>(holder);
    } catch (const std::exception& e) {
        LOGE("CreateRecvTransport failed: %s", e.what());
        ThrowJavaRuntimeException(env, e.what());
        return 0;
    }
}

JNIEXPORT void JNICALL
Java_org_mediasoup_droid_Device_nativeReleaseDevice(
        JNIEnv* env, jobject thiz, jlong devicePtr) {
    delete reinterpret_cast<mediasoupclient::Device*>(devicePtr);
}

} // extern "C"
