#pragma once

#include "jni_common.hpp"
#include "Consumer.hpp"

namespace msjni {

class JniConsumerListener : public mediasoupclient::Consumer::Listener {
public:
    JniConsumerListener(JNIEnv* env, jobject listenerObj);
    ~JniConsumerListener() override;

    void OnTransportClose(mediasoupclient::Consumer* consumer) override;

private:
    jobject listener_ = nullptr;
};

struct ConsumerHolder {
    mediasoupclient::Consumer* consumer = nullptr;
    JniConsumerListener* listener = nullptr;

    ~ConsumerHolder() {
        delete consumer;
        delete listener;
    }
};

} // namespace msjni
