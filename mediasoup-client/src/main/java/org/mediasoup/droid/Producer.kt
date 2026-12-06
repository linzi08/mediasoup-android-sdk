package org.mediasoup.droid

import org.webrtc.MediaStreamTrack
import org.webrtc.RTCUtils

class Producer(
    private var nativePtr: Long,
    var track: MediaStreamTrack
) {
    interface Listener {
        fun onTransportClose(producerId: String)
    }

    val id: String
        get() = nativeGetId(nativePtr)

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

    val maxSpatialLayer: Int
        get() = nativeGetMaxSpatialLayer(nativePtr)

    fun pause() = nativePause(nativePtr)

    fun resume() = nativeResume(nativePtr)

    fun replaceTrack(newTrack: MediaStreamTrack) {
        val nativeTrackPtr = RTCUtils.getNativeMediaStreamTrack(newTrack)
        nativeReplaceTrack(nativePtr, nativeTrackPtr)
        this.track = newTrack
    }

    fun setMaxSpatialLayer(spatialLayer: Int) = nativeSetMaxSpatialLayer(nativePtr, spatialLayer)

    fun getStats(): String = nativeGetStats(nativePtr)

    fun close() {
        if (nativePtr != 0L) nativeClose(nativePtr)
    }

    fun dispose() {
        if (nativePtr != 0L) {
            nativeReleaseProducer(nativePtr)
            nativePtr = 0L
        }
    }

    private external fun nativeGetId(producerPtr: Long): String
    private external fun nativeGetKind(producerPtr: Long): String
    private external fun nativeGetRtpParameters(producerPtr: Long): String
    private external fun nativeGetAppData(producerPtr: Long): String
    private external fun nativeGetStats(producerPtr: Long): String
    private external fun nativeIsPaused(producerPtr: Long): Boolean
    private external fun nativeIsClosed(producerPtr: Long): Boolean
    private external fun nativeGetMaxSpatialLayer(producerPtr: Long): Int
    private external fun nativePause(producerPtr: Long)
    private external fun nativeResume(producerPtr: Long)
    private external fun nativeReplaceTrack(producerPtr: Long, nativeTrackPtr: Long)
    private external fun nativeSetMaxSpatialLayer(producerPtr: Long, spatialLayer: Int)
    private external fun nativeClose(producerPtr: Long)
    private external fun nativeReleaseProducer(producerPtr: Long)
}
