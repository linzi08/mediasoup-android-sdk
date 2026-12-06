package org.mediasoup.droid

class DataConsumer(private var nativePtr: Long) {

    interface Listener {
        fun onConnecting(dataConsumerId: String)
        fun onOpen(dataConsumerId: String)
        fun onClosing(dataConsumerId: String)
        fun onClose(dataConsumerId: String)
        fun onMessage(dataConsumerId: String, data: ByteArray, isBinary: Boolean)
        fun onTransportClose(dataConsumerId: String)
    }

    val id: String
        get() = nativeGetId(nativePtr)

    val dataProducerId: String
        get() = nativeGetDataProducerId(nativePtr)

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

    val isClosed: Boolean
        get() = nativePtr == 0L || nativeIsClosed(nativePtr)

    fun close() {
        if (nativePtr != 0L) nativeClose(nativePtr)
    }

    fun dispose() {
        if (nativePtr != 0L) {
            nativeReleaseDataConsumer(nativePtr)
            nativePtr = 0L
        }
    }

    private external fun nativeGetId(ptr: Long): String
    private external fun nativeGetDataProducerId(ptr: Long): String
    private external fun nativeGetLabel(ptr: Long): String
    private external fun nativeGetProtocol(ptr: Long): String
    private external fun nativeGetSctpStreamParameters(ptr: Long): String
    private external fun nativeGetAppData(ptr: Long): String
    private external fun nativeGetReadyState(ptr: Long): Int
    private external fun nativeIsClosed(ptr: Long): Boolean
    private external fun nativeClose(ptr: Long)
    private external fun nativeReleaseDataConsumer(ptr: Long)
}
