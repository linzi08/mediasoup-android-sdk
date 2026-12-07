cat << 'EOF' > README.md
# mediasoup-android-sdk

[English](#english) | [中文](#中文)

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
| **ABIs** | `arm64-v8a` |
| **Package / Namespace** | `org.mediasoup.droid` |

### Highlights
- **Single Unified `.so` (`libmediasoup_jni.so`)**: Statically links `libmediasoupclient.a`, `libsdptransform.a`, and `libwebrtc.a` into one shared library.
- **Clean Symbol Export**: Uses `--whole-archive` + `--gc-sections` with `exports.map` so all `Java_org_webrtc_*`, `Java_org_mediasoup_droid_*`, and `JNI_OnLoad` symbols are exported cleanly while internal C++/Abseil/BoringSSL symbols stay local.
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
android {
    defaultConfig {
        minSdk 24
        ndk {
            abiFilters 'arm64-v8a'
        }
    }
}

dependencies {
    implementation 'com.github.linzi08:mediasoup-android-sdk:v1.0.0'
}
```

> **Note**: Do **not** add another WebRTC dependency (`google-webrtc` / `libwebrtc`) in the host app, as `libwebrtc.jar` and native WebRTC are already bundled in this SDK.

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
- Prebuilt WebRTC M140 (`use_custom_libcxx=false` to match NDK `c++_shared` STL ABI, including `sdk/android` JNI objects) & `libmediasoupclient 3.5.0` static libraries (compiled with `-std=c++20`)

#### 2. Place Binaries & Headers
```text
mediasoup-client/
├── libs/
│   └── libwebrtc.jar
└── src/main/jni/
    ├── include/
    │   ├── mediasoupclient/    # libmediasoupclient 3.5.0 headers + nlohmann/json.hpp
    │   ├── sdptransform/       # libsdptransform headers
    │   └── webrtc/             # WebRTC M140 headers (incl. third_party/abseil-cpp & gen/*.h)
    └── libs/
        └── arm64-v8a/
            ├── libwebrtc.a
            ├── libmediasoupclient.a
            └── libsdptransform.a
```

#### 3. Build Release AAR & Publish Locally
```bash
./gradlew :mediasoup-client:assembleRelease :mediasoup-client:publishReleasePublicationToMavenLocal
```
Output AAR path:
`mediasoup-client/build/outputs/aar/mediasoup-client-release.aar`

### ProGuard / R8
Consumer ProGuard rules (`consumer-rules.pro`) are automatically bundled inside the AAR to keep `org.webrtc.**` and `org.mediasoup.droid.**` classes.

---

<a name="中文"></a>
## 中文

基于 **libmediasoupclient 3.5.0** 与 **Google WebRTC M140**（`branch-heads/7339`）封装的 Android 客户端 SDK，使用 **C++20** 与 NDK JNI 桥接，输出包含完整符号的统一 **AAR** 包。

### 环境与版本要求

| 组件 | 版本 / 要求 |
| :--- | :--- |
| **WebRTC** | M140（`branch-heads/7339`，统一静态库 `libwebrtc.a` + `libwebrtc.jar`） |
| **libmediasoupclient** | `3.5.0`（`libmediasoupclient.a` + `libsdptransform.a`） |
| **C++ 标准** | **C++20**（`-std=c++20`，`CMAKE_CXX_STANDARD 20`） |
| **Android NDK** | `28.1.13356709` |
| **CMake** | `3.22.1` |
| **C++ STL** | `c++_shared`（编译 `.a` 时须使用 `use_custom_libcxx=false` 保持 STL ABI 一致） |
| **Android Gradle Plugin** | `8.5.2`（需 JDK 17） |
| **Android SDK** | `minSdk 24` / `compileSdk 34` / `targetSdk 34` |
| **支持架构 (ABI)** | `arm64-v8a` |
| **包名 / 命名空间** | `org.mediasoup.droid` |

### 特性说明
- **统一单 `.so` 封装（`libmediasoup_jni.so`）**：将 `libmediasoupclient.a`、`libsdptransform.a` 与 `libwebrtc.a` 静态链接为同一个动态库。
- **精确符号导出与体积裁剪**：通过 `--whole-archive`、`--gc-sections` 与 `exports.map` 配合，完整导出 `JNI_OnLoad`、`Java_org_webrtc_*` 和 `Java_org_mediasoup_droid_*` JNI 入口符号，同时将内部 C++/Abseil/BoringSSL 符号设为 `local` 隐藏，避免与宿主 App 其他三方库冲突。
- **完整 Mediasoup v3 接口**：支持 `Device`、`SendTransport`、`RecvTransport`、`Producer`、`Consumer`、`DataProducer`、`DataConsumer`、`PeerConnectionOptions` 与 Logcat 日志桥接。

---

### 一句接入（JitPack）

1. 在宿主工程根目录的 `settings.gradle`（或 `settings.gradle.kts`）中添加 JitPack 仓库：

```groovy
dependencyResolutionManagement {
    repositories {
        google()
        mavenCentral()
        maven { url 'https://jitpack.io' }
    }
}
```

2. 在 App 模块的 `build.gradle` 中添加依赖：

```groovy
android {
    defaultConfig {
        minSdk 24
        ndk {
            abiFilters 'arm64-v8a'
        }
    }
}

dependencies {
    implementation 'com.github.linzi08:mediasoup-android-sdk:v1.0.0'
}
```

> **注意**：宿主工程请勿再额外引入其他 WebRTC 依赖，本 SDK 已内置 `libwebrtc.jar` 与原生 WebRTC M140 库，重复引入会导致类冲突。

---

### 快速使用

> **重要**：由于 WebRTC 原生层已合并进 `libmediasoup_jni.so`（不再单独使用 `libjingle_peerconnection_so.so`），创建 `PeerConnectionFactory` 前务必先调用 `MediasoupClient.initWebRtc(applicationContext)`。

```kotlin
import org.mediasoup.droid.Device
import org.mediasoup.droid.MediasoupClient
import org.mediasoup.droid.PeerConnectionOptions
import org.webrtc.PeerConnectionFactory

// 1. 初始化 WebRTC（指定加载 mediasoup_jni）与 libmediasoupclient
MediasoupClient.initWebRtc(applicationContext)
val version = MediasoupClient.initialize(MediasoupClient.LogLevel.LOG_WARN)

// 2. 创建 PeerConnectionFactory 并加载 Device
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

### 从源码编译 AAR

#### 1. 前置准备
- JDK 17
- Android SDK（`compileSdk 34`）
- Android NDK **`28.1.13356709`** 与 CMake **`3.22.1`**
- 已交叉编译好的 Android 版 WebRTC M140（需开启 `use_custom_libcxx=false` 并包含 `sdk/android` JNI 目标文件）与 `libmediasoupclient 3.5.0`（开启 `-std=c++20`）

#### 2. 放置预编译库与头文件
```text
mediasoup-client/
├── libs/
│   └── libwebrtc.jar
└── src/main/jni/
    ├── include/
    │   ├── mediasoupclient/    # libmediasoupclient 3.5.0 头文件及 nlohmann/json.hpp
    │   ├── sdptransform/       # libsdptransform 头文件
    │   └── webrtc/             # WebRTC M140 头文件（含 third_party/abseil-cpp 及 out/.../gen/*.h）
    └── libs/
        └── arm64-v8a/
            ├── libwebrtc.a
            ├── libmediasoupclient.a
            └── libsdptransform.a
```

#### 3. 执行编译与本地发布
```bash
./gradlew :mediasoup-client:assembleRelease :mediasoup-client:publishReleasePublicationToMavenLocal
```
编译产物路径：
`mediasoup-client/build/outputs/aar/mediasoup-client-release.aar`

### 混淆配置（ProGuard / R8）
`consumer-rules.pro` 已随 AAR 自动打包，外部工程无需额外配置即可保留 `org.webrtc.**` 与 `org.mediasoup.droid.**`。

---

## License

MIT / Apache-2.0 (Subject to upstream WebRTC and libmediasoupclient licenses)
EOF

git add README.md
git commit -m "fix README encoding and update docs for v1.0.0"
git push
