package org.mediasoup.droid

import android.content.Context
import org.webrtc.PeerConnectionFactory

object MediasoupClient {
    enum class LogLevel(val value: Int) {
        LOG_NONE(0),
        LOG_ERROR(1),
        LOG_WARN(2),
        LOG_DEBUG(3),
        LOG_TRACE(4)
    }

    init {
        System.loadLibrary("mediasoup_jni")
    }

    fun initWebRtc(context: Context) {
        val options = PeerConnectionFactory.InitializationOptions.builder(context.applicationContext)
            .setNativeLibraryName("mediasoup_jni")
            .createInitializationOptions()
        PeerConnectionFactory.initialize(options)
    }

    fun initialize(logLevel: LogLevel = LogLevel.LOG_WARN): String {
        val ver = nativeInit()
        nativeSetLogLevel(logLevel.value)
        nativeEnableLogcatHandler()
        return ver
    }

    fun setLogLevel(level: LogLevel) = nativeSetLogLevel(level.value)

    fun cleanup() = nativeCleanup()

    private external fun nativeInit(): String
    private external fun nativeCleanup()
    private external fun nativeSetLogLevel(level: Int)
    private external fun nativeEnableLogcatHandler()
}
