package org.mediasoup.droid

import org.webrtc.PeerConnectionFactory

/**
 * 传递给 Device.load / CreateSendTransport / CreateRecvTransport 的配置项
 * iceServersJson 示例:
 * [{"urls":["stun:stun.l.google.com:19302"]},{"urls":["turn:x.x.x.x:3478"],"username":"u","credential":"p"}]
 */
data class PeerConnectionOptions(
    val peerConnectionFactory: PeerConnectionFactory? = null,
    val iceServersJson: String? = null,
    val forceRelay: Boolean = false
)
