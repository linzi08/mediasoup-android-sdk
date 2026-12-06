# mediasoup-android-sdk (WebRTC M140 + libmediasoupclient 3.5.0)

包名已统一重构为标准 SDK 命名空间 `org.mediasoup.droid`。

## 1. 需要补入的二进制与头文件

1. **Java 包**：
   - 将你的 WebRTC M140 `libwebrtc.jar` 放到：
     `mediasoup-client/libs/libwebrtc.jar`
2. **静态库 `.a`**（按 ABI 放入对应目录，若只支持 `arm64-v8a` 请同步修改 `mediasoup-client/build.gradle` 中的 `abiFilters`）：
   - `mediasoup-client/src/main/jni/libs/arm64-v8a/libwebrtc.a`
   - `mediasoup-client/src/main/jni/libs/arm64-v8a/libmediasoupclient.a`
   - `mediasoup-client/src/main/jni/libs/arm64-v8a/libsdptransform.a`
   - （可选 `armeabi-v7a` 同上）
3. **libmediasoupclient / sdptransform / nlohmann 头文件**：
   - `mediasoup-client/src/main/jni/include/mediasoupclient/`（含 `Device.hpp`、`PeerConnection.hpp`、`nlohmann/json.hpp` 等）
   - `mediasoup-client/src/main/jni/include/sdptransform/`
4. **自动提取最小 WebRTC M140 头文件**：
   在放好上面 3 项后执行：
   ```bash
   export ANDROID_NDK_HOME=/path/to/android-ndk
   export WEBRTC_SRC=/path/to/webrtc/src
   chmod +x scripts/extract_webrtc_headers.sh
   ./scripts/extract_webrtc_headers.sh
   ```

## 2. 本地编译 AAR 与验证

在工程根目录执行（首次用 Android Studio 打开或先执行 `gradle wrapper` 生成 `gradlew`）：
```bash
./gradlew :mediasoup-client:assembleRelease :mediasoup-client:publishReleasePublicationToMavenLocal
```
AAR 产物位置：`mediasoup-client/build/outputs/aar/mediasoup-client-release.aar`

## 3. 发布到 JitPack 并引用

1. 修改 `mediasoup-client/build.gradle` 中的 `groupId` / `artifactId` / `version`。
2. 推送到 GitHub 并创建 Tag（如 `1.0.0`），若单个 `.a` 超 100MB 请使用 Git LFS 或在 `jitpack.yml` 中下载。
3. 外部工程 `settings.gradle` 加入 `maven { url 'https://jitpack.io' }`，然后一句引用：
   ```groovy
   implementation 'com.github.你的用户名:你的仓库名:1.0.0'
   ```
4. 外部工程初始化顺序：
   ```kotlin
   import org.mediasoup.droid.MediasoupClient

   MediasoupClient.initWebRtc(applicationContext)
   MediasoupClient.initialize(MediasoupClient.LogLevel.LOG_WARN)
   ```

# mediasoup-android-sdk

[English](#english) | [涓枃](#涓枃)

---

<a name="english"></a>
## English

An Android client SDK wrapping **libmediasoupclient 3.5.0** and **Google WebRTC M140** (`branch-heads/7339`) into a single unified **AAR** package with Kotlin/Java APIs and C++20 JNI bindings.

### Key Specifications

| Component | Version / Requirement |
| :--- | :--- |
| **WebRTC** | M140 (`branch-heads/7339`, unified `libwebrtc.a` + `libwebrtc.jar`) |
| **libmediasoupclient** | `3.5.0` (`libmediasoupclient.a` + `libsdptransform.a`) |
| **C++ Standard** | **C++20** (`-std=c++20`, `CMAKE_CXX_STANDARD 20`) |
| **Android NDK** | `28.1.13356709` |
| **CMake** | `3.22.1` |
| **STL** | `c++_shared` |
| **Android Gradle Plugin** | `8.5.2` (JDK 17 required) |
| **Android SDK** | `minSdk 24` / `compileSdk 34` / `targetSdk 34` |
| **ABIs** | `arm64-v8a`, `armeabi-v7a` |
| **Package / Namespace** | `org.mediasoup.droid` |

### Highlights
- **Single Unified `.so` (`libmediasoup_jni.so`)**: Statically links `libmediasoupclient.a`, `libsdptransform.a`, and `libwebrtc.a` into one shared library.
- **Clean Symbol Export**: Uses `--whole-archive` + `--gc-sections` + `--exclude-libs,ALL` with `exports.map` so all `Java_org_webrtc_*`, `Java_org_mediasoup_droid_*`, and `JNI_OnLoad` symbols are preserved while internal C++/Abseil/BoringSSL symbols stay hidden.
- **Complete Mediasoup v3 API**: Supports `Device`, `SendTransport`, `RecvTransport`, `Producer`, `Consumer`, `DataProducer`, `DataConsumer`, `PeerConnectionOptions`, and `MediasoupClient` logging bridge.

---

### Installation (JitPack)

1. Add JitPack to your root `settings.gradle` (or `settings.gradle.kts`):

```groovy
dependencyResolutionManagement {
    repositories {
        google()
        mavenCentral()
        maven { url 'https://jitpack.io' }
    }
}
```

2. Add the dependency in your app module's `build.gradle`:

```groovy
dependencies {
    implementation 'com.github.linzi08:mediasoup-android-sdk:1.0.0'
}
```

---

### Quick Start

> **Important**: Because WebRTC native code is bundled inside `libmediasoup_jni.so` instead of `libjingle_peerconnection_so.so`, always call `MediasoupClient.initWebRtc(applicationContext)` before creating a `PeerConnectionFactory`.

```kotlin
import org.mediasoup.droid.Device
import org.mediasoup.droid.MediasoupClient
import org.mediasoup.droid.PeerConnectionOptions
import org.webrtc.PeerConnectionFactory

// 1. Initialize WebRTC (binds native library name to "mediasoup_jni") and libmediasoupclient
MediasoupClient.initWebRtc(applicationContext)
val version = MediasoupClient.initialize(MediasoupClient.LogLevel.LOG_WARN)

// 2. Create PeerConnectionFactory & load Device
val factory = PeerConnectionFactory.builder().createPeerConnectionFactory()
val pcOptions = PeerConnectionOptions(
    peerConnectionFactory = factory,
    iceServersJson = """[{"urls":["stun:stun.l.google.com:19302"]}]""",
    forceRelay = false
)

val device = Device()
device.load(routerRtpCapabilitiesJson, pcOptions)
```

---

### Build from Source

#### 1. Prerequisites
- JDK 17
- Android SDK (`compileSdk 34`)
- Android NDK **`28.1.13356709`** & CMake **`3.22.1`**
- Prebuilt WebRTC M140 (`use_custom_libcxx=false` recommended to match NDK `c++_shared` STL ABI) & `libmediasoupclient 3.5.0` static libraries (compiled with `-std=c++20`)

#### 2. Place Binaries & Headers
Place the prebuilt artifacts into the following paths:

```text
mediasoup-client/
鈹溾攢鈹€ libs/
鈹�   鈹斺攢鈹€ libwebrtc.jar
鈹斺攢鈹€ src/main/jni/
    鈹溾攢鈹€ include/
    鈹�   鈹溾攢鈹€ mediasoupclient/    # libmediasoupclient 3.5.0 headers + nlohmann/json.hpp
    鈹�   鈹溾攢鈹€ sdptransform/       # libsdptransform headers
    鈹�   鈹斺攢鈹€ webrtc/             # WebRTC M140 headers (incl. third_party/abseil-cpp & gen/*.h)
    鈹斺攢鈹€ libs/
        鈹溾攢鈹€ arm64-v8a/
        鈹�   鈹溾攢鈹€ libwebrtc.a
        鈹�   鈹溾攢鈹€ libmediasoupclient.a
        鈹�   鈹斺攢鈹€ libsdptransform.a
        鈹斺攢鈹€ armeabi-v7a/
            鈹溾攢鈹€ libwebrtc.a
            鈹溾攢鈹€ libmediasoupclient.a
            鈹斺攢鈹€ libsdptransform.a
```

*(Optional)* Extract required Android headers from a WebRTC M140 checkout using `scripts/extract_webrtc_headers.sh` (or copy `.h`/`.hpp`/`.inc` from `src/` and `out/<config>/gen/`).

#### 3. Build Release AAR & Publish Locally
```bash
./gradlew :mediasoup-client:assembleRelease :mediasoup-client:publishReleasePublicationToMavenLocal
```
Output AAR path:
`mediasoup-client/build/outputs/aar/mediasoup-client-release.aar`

### ProGuard / R8
Consumer ProGuard rules (`consumer-rules.pro`) are automatically bundled inside the AAR to keep `org.webrtc.**` and `org.mediasoup.droid.**` classes.

---

<a name="涓枃"></a>
## 涓枃

鍩轰簬 **libmediasoupclient 3.5.0** 涓� **Google WebRTC M140**锛坄branch-heads/7339`锛夊皝瑁呯殑 Android 瀹㈡埛绔� SDK锛屼娇鐢� **C++20** 涓� NDK JNI 妗ユ帴锛屽苟杈撳嚭鍖呭惈鍏ㄩ儴蹇呰绗﹀彿鐨勭粺涓€ **AAR** 鍖呫€�

### 鐜涓庣増鏈姹�

| 缁勪欢 | 鐗堟湰 / 瑕佹眰 |
| :--- | :--- |
| **WebRTC** | M140锛坄branch-heads/7339`锛岄渶闈欐€佸簱 `libwebrtc.a` + `libwebrtc.jar`锛� |
| **libmediasoupclient** | `3.5.0`锛坄libmediasoupclient.a` + `libsdptransform.a`锛� |
| **C++ 鏍囧噯** | **C++20**锛坄-std=c++20`锛宍CMAKE_CXX_STANDARD 20`锛� |
| **Android NDK** | `28.1.13356709` |
| **CMake** | `3.22.1` |
| **C++ STL** | `c++_shared`锛堢紪璇� `.a` 鏃跺缓璁娇鐢� `use_custom_libcxx=false` 淇濇寔 STL ABI 涓€鑷达級 |
| **Android Gradle Plugin** | `8.5.2`锛堥渶 JDK 17锛� |
| **Android SDK** | `minSdk 24` / `compileSdk 34` / `targetSdk 34` |
| **鏀寔鏋舵瀯 (ABI)** | `arm64-v8a`銆乣armeabi-v7a` |
| **鍖呭悕 / 鍛藉悕绌洪棿** | `org.mediasoup.droid` |

### 鐗规€ц鏄�
- **缁熶竴鍗� `.so` 灏佽锛坄libmediasoup_jni.so`锛�**锛氬皢 `libmediasoupclient.a`銆乣libsdptransform.a` 涓� `libwebrtc.a` 闈欐€侀摼鎺ヤ负涓€涓姩鎬佸簱銆�
- **绮剧‘绗﹀彿瀵煎嚭涓庝綋绉鍓�**锛氶€氳繃 `--whole-archive`銆乣--gc-sections`銆乣--exclude-libs,ALL` 涓� `exports.map` 閰嶅悎锛屽畬鏁翠繚鐣� `JNI_OnLoad`銆乣Java_org_webrtc_*` 鍜� `Java_org_mediasoup_droid_*` JNI 鍏ュ彛绗﹀彿锛屽悓鏃堕殣钘� C++/Abseil/BoringSSL 鍐呴儴绗﹀彿锛岄伩鍏嶄笌瀹夸富 App 鍏朵粬涓夋柟搴撳啿绐併€�
- **瀹屾暣 Mediasoup v3 鎺ュ彛**锛氭敮鎸� `Device`銆乣SendTransport`銆乣RecvTransport`銆乣Producer`銆乣Consumer`銆乣DataProducer`銆乣DataConsumer`銆乣PeerConnectionOptions` 涓� Logcat 鏃ュ織妗ユ帴銆�

---

### 涓€鍙ユ帴鍏ワ紙JitPack锛�

1. 鍦ㄥ涓诲伐绋嬫牴鐩綍鐨� `settings.gradle` 涓坊鍔� JitPack 浠撳簱锛�

```groovy
dependencyResolutionManagement {
    repositories {
        google()
        mavenCentral()
        maven { url 'https://jitpack.io' }
    }
}
```

2. 鍦� App 妯″潡鐨� `build.gradle` 涓坊鍔犱緷璧栵細

```groovy
dependencies {
    implementation 'com.github.linzi08:mediasoup-android-sdk:1.0.0'
}
```

---

### 蹇€熶娇鐢�

> **娉ㄦ剰**锛氱敱浜� WebRTC 鍘熺敓灞傚凡鍚堝苟杩� `libmediasoup_jni.so`锛堜笉鍐嶅崟鐙娇鐢� `libjingle_peerconnection_so.so`锛夛紝鍒涘缓 `PeerConnectionFactory` 鍓嶅姟蹇呭厛璋冪敤 `MediasoupClient.initWebRtc(applicationContext)`銆�

```kotlin
import org.mediasoup.droid.Device
import org.mediasoup.droid.MediasoupClient
import org.mediasoup.droid.PeerConnectionOptions
import org.webrtc.PeerConnectionFactory

// 1. 鍒濆鍖� WebRTC锛堟寚瀹氬姞杞� mediasoup_jni锛変笌 libmediasoupclient
MediasoupClient.initWebRtc(applicationContext)
val version = MediasoupClient.initialize(MediasoupClient.LogLevel.LOG_WARN)

// 2. 鍒涘缓 PeerConnectionFactory 骞跺姞杞� Device
val factory = PeerConnectionFactory.builder().createPeerConnectionFactory()
val pcOptions = PeerConnectionOptions(
    peerConnectionFactory = factory,
    iceServersJson = """[{"urls":["stun:stun.l.google.com:19302"]}]""",
    forceRelay = false
)

val device = Device()
device.load(routerRtpCapabilitiesJson, pcOptions)
```

---

### 浠庢簮鐮佺紪璇� AAR

#### 1. 鍓嶇疆鍑嗗
- JDK 17
- Android SDK锛坄compileSdk 34`锛�
- Android NDK **`28.1.13356709`** 涓� CMake **`3.22.1`**
- 宸蹭氦鍙夌紪璇戝ソ鐨� Android 鐗� WebRTC M140锛堝缓璁紑鍚� `use_custom_libcxx=false`锛変笌 `libmediasoupclient 3.5.0`锛堝紑鍚� `-std=c++20`锛�

#### 2. 鏀剧疆棰勭紪璇戝簱涓庡ご鏂囦欢

```text
mediasoup-client/
鈹溾攢鈹€ libs/
鈹�   鈹斺攢鈹€ libwebrtc.jar
鈹斺攢鈹€ src/main/jni/
    鈹溾攢鈹€ include/
    鈹�   鈹溾攢鈹€ mediasoupclient/    # libmediasoupclient 3.5.0 澶存枃浠跺強 nlohmann/json.hpp
    鈹�   鈹溾攢鈹€ sdptransform/       # libsdptransform 澶存枃浠�
    鈹�   鈹斺攢鈹€ webrtc/             # WebRTC M140 澶存枃浠讹紙鍚� third_party/abseil-cpp 鍙� out/.../gen/*.h锛�
    鈹斺攢鈹€ libs/
        鈹溾攢鈹€ arm64-v8a/
        鈹�   鈹溾攢鈹€ libwebrtc.a
        鈹�   鈹溾攢鈹€ libmediasoupclient.a
        鈹�   鈹斺攢鈹€ libsdptransform.a
        鈹斺攢鈹€ armeabi-v7a/
            鈹溾攢鈹€ libwebrtc.a
            鈹溾攢鈹€ libmediasoupclient.a
            鈹斺攢鈹€ libsdptransform.a
```

#### 3. 鎵ц缂栬瘧涓庢湰鍦板彂甯�
```bash
./gradlew :mediasoup-client:assembleRelease :mediasoup-client:publishReleasePublicationToMavenLocal
```
缂栬瘧浜х墿璺緞锛�
`mediasoup-client/build/outputs/aar/mediasoup-client-release.aar`

### 娣锋穯閰嶇疆锛圥roGuard / R8锛�
`consumer-rules.pro` 宸查殢 AAR 鑷姩鎵撳寘锛屽閮ㄥ伐绋嬫棤闇€棰濆閰嶇疆鍗冲彲淇濈暀 `org.webrtc.**` 涓� `org.mediasoup.droid.**`銆�

---

## License

MIT / Apache-2.0 (Subject to upstream WebRTC and libmediasoupclient licenses)
