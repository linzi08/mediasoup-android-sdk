#pragma once

#include "jni_common.hpp"
#include "Transport.hpp"

namespace msjni {

class JniSendTransportListener : public mediasoupclient::SendTransport::Listener {
public:
    JniSendTransportListener(JNIEnv* env, jobject listenerObj);
    ~JniSendTransportListener() override;

    std::future<void> OnConnect(
            mediasoupclient::Transport* transport,
            const nlohmann::json& dtlsParameters) override;

    void OnConnectionStateChange(
            mediasoupclient::Transport* transport,
            const std::string& connectionState) override;

    std::future<std::string> OnProduce(
            mediasoupclient::SendTransport* transport,
            const std::string& kind,
            nlohmann::json rtpParameters,
            const nlohmann::json& appData) override;

    std::future<std::string> OnProduceData(
            mediasoupclient::SendTransport* transport,
            const nlohmann::json& sctpStreamParameters,
            const std::string& label,
            const std::string& protocol,
            const nlohmann::json& appData) override;

private:
    jobject listener_ = nullptr;
};

class JniRecvTransportListener : public mediasoupclient::RecvTransport::Listener {
public:
    JniRecvTransportListener(JNIEnv* env, jobject listenerObj);
    ~JniRecvTransportListener() override;

    std::future<void> OnConnect(
            mediasoupclient::Transport* transport,
            const nlohmann::json& dtlsParameters) override;

    void OnConnectionStateChange(
            mediasoupclient::Transport* transport,
            const std::string& connectionState) override;

private:
    jobject listener_ = nullptr;
};

struct TransportHolder {
    mediasoupclient::Transport* transport = nullptr;
    JniSendTransportListener* sendListener = nullptr;
    JniRecvTransportListener* recvListener = nullptr;

    ~TransportHolder() {
        delete transport;
        delete sendListener;
        delete recvListener;
    }
};

} // namespace msjni
