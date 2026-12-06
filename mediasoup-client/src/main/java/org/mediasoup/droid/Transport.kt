package org.mediasoup.droid

import org.webrtc.MediaStreamTrack
import org.webrtc.RTCUtils

abstract class Transport(protected var nativePtr: Long) {

    interface Listener {
        fun onConnect(transportId: String, dtlsParametersJson: String)
        fun onConnectionStateChange(transportId: String, connectionState: String)
    }

    val id: String
        get() {
            checkNotDisposed()
            return nativeGetId(nativePtr)
        }

    val connectionState: String
        get() {
            checkNotDisposed()
            return nativeGetConnectionState(nativePtr)
        }

    val appData: String
        get() {
            checkNotDisposed()
            return nativeGetAppData(nativePtr)
        }

    val isClosed: Boolean
        get() = nativePtr == 0L || nativeIsClosed(nativePtr)

    fun getStats(): String {
        checkNotDisposed()
        return nativeGetStats(nativePtr)
    }

    fun restartIce(iceParametersJson: String) {
        checkNotDisposed()
        nativeRestartIce(nativePtr, iceParametersJson)
    }

    fun updateIceServers(iceServersJson: String) {
        checkNotDisposed()
        nativeUpdateIceServers(nativePtr, iceServersJson)
    }

    fun close() {
        if (nativePtr != 0L) {
            nativeClose(nativePtr)
        }
    }

    fun dispose() {
        if (nativePtr != 0L) {
            nativeReleaseTransport(nativePtr)
            nativePtr = 0L
        }
    }

    protected fun checkNotDisposed() {
        check(nativePtr != 0L) { "Transport has been disposed" }
    }

    private external fun nativeGetId(transportPtr: Long): String
    private external fun nativeGetConnectionState(transportPtr: Long): String
    private external fun nativeGetAppData(transportPtr: Long): String
    private external fun nativeGetStats(transportPtr: Long): String
    private external fun nativeIsClosed(transportPtr: Long): Boolean
    private external fun nativeRestartIce(transportPtr: Long, iceParametersJson: String)
    private external fun nativeUpdateIceServers(transportPtr: Long, iceServersJson: String)
    private external fun nativeClose(transportPtr: Long)
    private external fun nativeReleaseTransport(transportPtr: Long)
}

class SendTransport(nativePtr: Long) : Transport(nativePtr) {

    interface Listener : Transport.Listener {
        fun onProduce(transportId: String, kind: String, rtpParametersJson: String, appDataJson: String): String
        fun onProduceData(
            transportId: String,
            sctpStreamParametersJson: String,
            label: String,
            protocol: String,
            appDataJson: String
        ): String = ""
    }

    fun produce(
        listener: Producer.Listener,
        track: MediaStreamTrack,
        encodingsJson: String? = null,
        codecOptionsJson: String? = null,
        codecJson: String? = null,
        appDataJson: String? = null
    ): Producer {
        checkNotDisposed()
        val nativeTrackPtr = RTCUtils.getNativeMediaStreamTrack(track)
        val ptr = nativeProduce(
            nativePtr,
            nativeTrackPtr,
            encodingsJson,
            codecOptionsJson,
            codecJson,
            appDataJson,
            listener
        )
        return Producer(ptr, track)
    }

    fun produceData(
        listener: DataProducer.Listener,
        label: String = "",
        protocol: String = "",
        ordered: Boolean = true,
        maxRetransmits: Int = 0,
        maxPacketLifeTime: Int = 0,
        appDataJson: String? = null
    ): DataProducer {
        checkNotDisposed()
        val ptr = nativeProduceData(
            nativePtr,
            label,
            protocol,
            ordered,
            maxRetransmits,
            maxPacketLifeTime,
            appDataJson,
            listener
        )
        return DataProducer(ptr)
    }

    private external fun nativeProduce(
        transportPtr: Long,
        nativeTrackPtr: Long,
        encodingsJson: String?,
        codecOptionsJson: String?,
        codecJson: String?,
        appDataJson: String?,
        listener: Producer.Listener
    ): Long

    private external fun nativeProduceData(
        transportPtr: Long,
        label: String,
        protocol: String,
        ordered: Boolean,
        maxRetransmits: Int,
        maxPacketLifeTime: Int,
        appDataJson: String?,
        listener: DataProducer.Listener
    ): Long
}

class RecvTransport(nativePtr: Long) : Transport(nativePtr) {

    interface Listener : Transport.Listener

    fun consume(
        listener: Consumer.Listener,
        id: String,
        producerId: String,
        kind: String,
        rtpParametersJson: String,
        appDataJson: String? = null
    ): Consumer {
        checkNotDisposed()
        val ptr = nativeConsume(
            nativePtr,
            id,
            producerId,
            kind,
            rtpParametersJson,
            appDataJson,
            listener
        )
        return Consumer(ptr)
    }

    fun consumeData(
        listener: DataConsumer.Listener,
        id: String,
        producerId: String,
        streamId: Int,
        label: String,
        protocol: String = "",
        appDataJson: String? = null
    ): DataConsumer {
        checkNotDisposed()
        val ptr = nativeConsumeData(
            nativePtr,
            id,
            producerId,
            streamId,
            label,
            protocol,
            appDataJson,
            listener
        )
        return DataConsumer(ptr)
    }

    private external fun nativeConsume(
        transportPtr: Long,
        id: String,
        producerId: String,
        kind: String,
        rtpParametersJson: String,
        appDataJson: String?,
        listener: Consumer.Listener
    ): Long

    private external fun nativeConsumeData(
        transportPtr: Long,
        id: String,
        producerId: String,
        streamId: Int,
        label: String,
        protocol: String,
        appDataJson: String?,
        listener: DataConsumer.Listener
    ): Long
}
