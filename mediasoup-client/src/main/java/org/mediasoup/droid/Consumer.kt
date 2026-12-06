package org.mediasoup.droid

import org.webrtc.MediaStreamTrack
import org.webrtc.RTCUtils

class Consumer(private var nativePtr: Long) {

    interface Listener {
        fun onTransportClose(consumerId: String)
    }

    val track: MediaStreamTrack? by lazy {
        val nativeTrackPtr = nativeGetTrack(nativePtr)
        RTCUtils.createMediaStreamTrack(nativeTrackPtr)
    }

    val id: String
        get() = nativeGetId(nativePtr)

    val producerId: String
        get() = nativeGetProducerId(nativePtr)

    val kind: String
        get() = nativeGetKind(nativePtr)

    val rtpParameters: String
        get() = nativeGetRtpParameters(nativePtr)

    val appData: String
        get() = nativeGetAppData(nativePtr)

    val isPaused: Boolean
        get() = nativeIsPaused(nativePtr)

    val isClosed: Boolean
        get() = nativePtr == 0L || nativeIsClosed(nativePtr)

    fun pause() = nativePause(nativePtr)

    fun resume() = nativeResume(nativePtr)

    fun getStats(): String = nativeGetStats(nativePtr)

    fun close() {
        if (nativePtr != 0L) nativeClose(nativePtr)
    }

    fun dispose() {
        if (nativePtr != 0L) {
            nativeReleaseConsumer(nativePtr)
            nativePtr = 0L
        }
    }

    private external fun nativeGetId(consumerPtr: Long): String
    private external fun nativeGetProducerId(consumerPtr: Long): String
    private external fun nativeGetKind(consumerPtr: Long): String
    private external fun nativeGetRtpParameters(consumerPtr: Long): String
    private external fun nativeGetAppData(consumerPtr: Long): String
    private external fun nativeGetTrack(consumerPtr: Long): Long
    private external fun nativeGetStats(consumerPtr: Long): String
    private external fun nativeIsPaused(consumerPtr: Long): Boolean
    private external fun nativeIsClosed(consumerPtr: Long): Boolean
    private external fun nativePause(consumerPtr: Long)
    private external fun nativeResume(consumerPtr: Long)
    private external fun nativeClose(consumerPtr: Long)
    private external fun nativeReleaseConsumer(consumerPtr: Long)
}
