package org.mediasoup.droid

class Device {
    private var nativePtr: Long = nativeCreateDevice()

    fun load(routerRtpCapabilitiesJson: String, options: PeerConnectionOptions? = null): Boolean {
        checkNotDisposed()
        val factoryPtr = options?.peerConnectionFactory?.nativePeerConnectionFactory ?: 0L
        return nativeLoad(
            nativePtr,
            routerRtpCapabilitiesJson,
            factoryPtr,
            options?.iceServersJson,
            options?.forceRelay ?: false
        )
    }

    val isLoaded: Boolean
        get() {
            checkNotDisposed()
            return nativeIsLoaded(nativePtr)
        }

    val rtpCapabilities: String
        get() {
            checkNotDisposed()
            return nativeGetRtpCapabilities(nativePtr)
        }

    val sctpCapabilities: String
        get() {
            checkNotDisposed()
            return nativeGetSctpCapabilities(nativePtr)
        }

    fun canProduce(kind: String): Boolean {
        checkNotDisposed()
        return nativeCanProduce(nativePtr, kind)
    }

    fun createSendTransport(
        listener: SendTransport.Listener,
        id: String,
        iceParametersJson: String,
        iceCandidatesJson: String,
        dtlsParametersJson: String,
        sctpParametersJson: String? = null,
        options: PeerConnectionOptions? = null,
        appDataJson: String? = null
    ): SendTransport {
        checkNotDisposed()
        val factoryPtr = options?.peerConnectionFactory?.nativePeerConnectionFactory ?: 0L
        val ptr = nativeCreateSendTransport(
            nativePtr,
            id,
            iceParametersJson,
            iceCandidatesJson,
            dtlsParametersJson,
            sctpParametersJson,
            factoryPtr,
            options?.iceServersJson,
            options?.forceRelay ?: false,
            appDataJson,
            listener
        )
        return SendTransport(ptr)
    }

    fun createRecvTransport(
        listener: RecvTransport.Listener,
        id: String,
        iceParametersJson: String,
        iceCandidatesJson: String,
        dtlsParametersJson: String,
        sctpParametersJson: String? = null,
        options: PeerConnectionOptions? = null,
        appDataJson: String? = null
    ): RecvTransport {
        checkNotDisposed()
        val factoryPtr = options?.peerConnectionFactory?.nativePeerConnectionFactory ?: 0L
        val ptr = nativeCreateRecvTransport(
            nativePtr,
            id,
            iceParametersJson,
            iceCandidatesJson,
            dtlsParametersJson,
            sctpParametersJson,
            factoryPtr,
            options?.iceServersJson,
            options?.forceRelay ?: false,
            appDataJson,
            listener
        )
        return RecvTransport(ptr)
    }

    fun dispose() {
        if (nativePtr != 0L) {
            nativeReleaseDevice(nativePtr)
            nativePtr = 0L
        }
    }

    private fun checkNotDisposed() {
        check(nativePtr != 0L) { "Device has been disposed" }
    }

    private external fun nativeCreateDevice(): Long
    private external fun nativeLoad(
        devicePtr: Long,
        routerRtpCapabilitiesJson: String,
        factoryPtr: Long,
        iceServersJson: String?,
        forceRelay: Boolean
    ): Boolean
    private external fun nativeIsLoaded(devicePtr: Long): Boolean
    private external fun nativeGetRtpCapabilities(devicePtr: Long): String
    private external fun nativeGetSctpCapabilities(devicePtr: Long): String
    private external fun nativeCanProduce(devicePtr: Long, kind: String): Boolean
    private external fun nativeCreateSendTransport(
        devicePtr: Long,
        id: String,
        iceParametersJson: String,
        iceCandidatesJson: String,
        dtlsParametersJson: String,
        sctpParametersJson: String?,
        factoryPtr: Long,
        iceServersJson: String?,
        forceRelay: Boolean,
        appDataJson: String?,
        listener: SendTransport.Listener
    ): Long
    private external fun nativeCreateRecvTransport(
        devicePtr: Long,
        id: String,
        iceParametersJson: String,
        iceCandidatesJson: String,
        dtlsParametersJson: String,
        sctpParametersJson: String?,
        factoryPtr: Long,
        iceServersJson: String?,
        forceRelay: Boolean,
        appDataJson: String?,
        listener: RecvTransport.Listener
    ): Long
    private external fun nativeReleaseDevice(devicePtr: Long)
}
