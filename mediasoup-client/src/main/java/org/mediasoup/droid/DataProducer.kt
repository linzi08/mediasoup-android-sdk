package org.mediasoup.droid

class DataProducer(private var nativePtr: Long) {

    interface Listener {
        fun onOpen(dataProducerId: String)
        fun onClose(dataProducerId: String)
        fun onBufferedAmountChange(dataProducerId: String, sentDataSize: Long)
        fun onTransportClose(dataProducerId: String)
    }

    val id: String
        get() = nativeGetId(nativePtr)

    val label: String
        get() = nativeGetLabel(nativePtr)

    val protocol: String
        get() = nativeGetProtocol(nativePtr)

    val sctpStreamParameters: String
        get() = nativeGetSctpStreamParameters(nativePtr)

    val appData: String
        get() = nativeGetAppData(nativePtr)

    val readyState: Int
        get() = nativeGetReadyState(nativePtr)

    val bufferedAmount: Long
        get() = nativeGetBufferedAmount(nativePtr)

    val isClosed: Boolean
        get() = nativePtr == 0L || nativeIsClosed(nativePtr)

    fun send(text: String) = nativeSendText(nativePtr, text)

    fun send(data: ByteArray) = nativeSendBinary(nativePtr, data)

    fun close() {
        if (nativePtr != 0L) nativeClose(nativePtr)
    }

    fun dispose() {
        if (nativePtr != 0L) {
            nativeReleaseDataProducer(nativePtr)
            nativePtr = 0L
        }
    }

    private external fun nativeGetId(ptr: Long): String
    private external fun nativeGetLabel(ptr: Long): String
    private external fun nativeGetProtocol(ptr: Long): String
    private external fun nativeGetSctpStreamParameters(ptr: Long): String
    private external fun nativeGetAppData(ptr: Long): String
    private external fun nativeGetReadyState(ptr: Long): Int
    private external fun nativeGetBufferedAmount(ptr: Long): Long
    private external fun nativeIsClosed(ptr: Long): Boolean
    private external fun nativeSendText(ptr: Long, text: String)
    private external fun nativeSendBinary(ptr: Long, data: ByteArray)
    private external fun nativeClose(ptr: Long)
    private external fun nativeReleaseDataProducer(ptr: Long)
}
