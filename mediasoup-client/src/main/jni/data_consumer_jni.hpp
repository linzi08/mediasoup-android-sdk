#pragma once

#include "jni_common.hpp"
#include "DataConsumer.hpp"

namespace msjni {

class JniDataConsumerListener : public mediasoupclient::DataConsumer::Listener {
public:
    JniDataConsumerListener(JNIEnv* env, jobject listenerObj);
    ~JniDataConsumerListener() override;

    void OnConnecting(mediasoupclient::DataConsumer* dataConsumer) override;
    void OnOpen(mediasoupclient::DataConsumer* dataConsumer) override;
    void OnClosing(mediasoupclient::DataConsumer* dataConsumer) override;
    void OnClose(mediasoupclient::DataConsumer* dataConsumer) override;
    void OnMessage(mediasoupclient::DataConsumer* dataConsumer, const webrtc::DataBuffer& buffer) override;
    void OnTransportClose(mediasoupclient::DataConsumer* dataConsumer) override;

private:
    jobject listener_ = nullptr;
};

struct DataConsumerHolder {
    mediasoupclient::DataConsumer* dataConsumer = nullptr;
    JniDataConsumerListener* listener = nullptr;

    ~DataConsumerHolder() {
        delete dataConsumer;
        delete listener;
    }
};

} // namespace msjni
