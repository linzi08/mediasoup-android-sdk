#pragma once

#include "jni_common.hpp"
#include "Producer.hpp"

namespace msjni {

class JniProducerListener : public mediasoupclient::Producer::Listener {
public:
    JniProducerListener(JNIEnv* env, jobject listenerObj);
    ~JniProducerListener() override;

    void OnTransportClose(mediasoupclient::Producer* producer) override;

private:
    jobject listener_ = nullptr;
};

struct ProducerHolder {
    mediasoupclient::Producer* producer = nullptr;
    JniProducerListener* listener = nullptr;

    ~ProducerHolder() {
        delete producer;
        delete listener;
    }
};

} // namespace msjni
