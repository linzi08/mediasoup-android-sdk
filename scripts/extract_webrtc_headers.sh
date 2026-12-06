[ -d "src/api" ] && cd src
OUT="$(pwd)/../webrtc_headers"
GEN_DIR="out/android_arm64/gen"   # ← 改成你实际编译出的 out/<配置名>/gen 路径
mkdir -p "$OUT"

# 1. 提取源码树中的头文件
for d in api rtc_base system_wrappers common_video common_audio modules call media pc sdk/android third_party/abseil-cpp/absl; do
  [ -d "$d" ] && echo "$d"
done | xargs -I{} find {} -type f \( -name "*.h" -o -name "*.hpp" -o -name "*.inc" \) ! -path "*/test/*" ! -path "*/*test*" \
  | tar -cf - -T - | tar -xf - -C "$OUT"

# 2. 合并提取 out/.../gen 中生成的头文件
if [ -d "$GEN_DIR" ]; then
  (cd "$GEN_DIR" && find . -type f \( -name "*.h" -o -name "*.hpp" -o -name "*.inc" \) | tar -cf - -T - | tar -xf - -C "$OUT")
else
  echo "警告: 未找到 $GEN_DIR，请检查 GEN_DIR 路径"
fi

echo "完成，总大小: $(du -sh "$OUT" | cut -f1)，路径: $OUT"