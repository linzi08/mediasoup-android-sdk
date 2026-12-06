package org.webrtc;

public class RTCUtils {
    public static long getNativeMediaStreamTrack(MediaStreamTrack track) {
        return track.getNativeMediaStreamTrack();
    }

    public static MediaStreamTrack createMediaStreamTrack(long nativeTrack) {
        return MediaStreamTrack.createMediaStreamTrack(nativeTrack);
    }
}
