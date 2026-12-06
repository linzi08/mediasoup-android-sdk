#pragma once

#include "jni_common.hpp"
#include "DataProducer.hpp"

namespace msjni {

class JniDataProducerListener : public mediasoupclient::DataProducer::Listener {
public:
    JniDataProducerListener(JNIEnv* env, jobject listenerObj);
    ~JniDataProducerListener() override;

    void OnOpen(mediasoupclient::DataProducer* dataProducer) override;
    void OnClose(mediasoupclient::DataProducer* dataProducer) override;
    void OnBufferedAmountChange(mediasoupclient::DataProducer* dataProducer, uint64_t sentDataSize) override;
    void OnTransportClose(mediasoupclient::DataProducer* dataProducer) override;

private:
    jobject listener_ = nullptr;
};

struct DataProducerHolder {
    mediasoupclient::DataProducer* dataProducer = nullptr;
    JniDataProducerListener* listener = nullptr;

    ~DataProducerHolder() {
        delete dataProducer;
        delete listener;
    }
};

} // namespace msjni
