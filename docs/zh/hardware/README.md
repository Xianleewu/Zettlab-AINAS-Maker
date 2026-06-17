# 硬件与机身可玩性

本目录记录 Zettlab AINAS 不同产品线的硬件能力、设备节点、机身 LCD、DRM/KMS 显示、NPU/GPU/MPP/RGA 等玩法。

## 产品线矩阵

| 产品线 | SoC/CPU | 主要 AI/媒体能力 | 机身 LCD | 适合优先阅读 |
| --- | --- | --- | --- | --- |
| D4 | Rockchip RK3588 | RKNPU、MPP、RGA、DRM/KMS | 640x172 LCD，DRM 框架 | [D4/D6 RK3588 玩法](d4-d6-rk3588.md)、[LCD/DRM](lcd-drm.md) |
| D6 | Rockchip RK3588 | RKNPU、MPP、RGA、DRM/KMS | 640x172 LCD，DRM 框架 | [D4/D6 RK3588 玩法](d4-d6-rk3588.md)、[LCD/DRM](lcd-drm.md) |
| D6 Ultra | Intel Core Ultra 5 125H | Intel CPU/GPU/NPU、OpenVINO、VAAPI/QSV、DRM/KMS | 640x172 LCD，DRM 框架 | [Ultra 玩法](ultra-core-ultra.md)、[LCD/DRM](lcd-drm.md) |

说明：

- 公开产品页可确认 D4/D6 使用 Rockchip RK3588，D6/D8 Ultra 使用 Intel Core Ultra 5 125H，并带 3.49-inch LCD。
- 640x172 分辨率来自产品已知信息和实测设备 DRM mode。部分 Linux 工具按面板物理方向显示为 `172x640`。
- 不同固件版本的设备节点、connector 名称、权限组可能不同，请以本机 `modetest` 和 `/sys/class/drm` 输出为准。

## 设备节点速查

| 能力 | D4/D6 RK3588 常见节点 | Ultra / Intel 常见节点 |
| --- | --- | --- |
| DRM/KMS 显示 | `/dev/dri/card*`、`/dev/dri/renderD*` | `/dev/dri/card0`、`/dev/dri/renderD128` |
| NPU | RKNPU debugfs、DRM/render 节点 | Intel NPU 以系统驱动和 OpenVINO 可见设备为准 |
| GPU | DRM/render 节点 | `/dev/dri/renderD128` |
| 视频编解码 | `/dev/mpp_service`、`/dev/dma_heap` | VAAPI/QSV via `/dev/dri` |
| 图像处理 | `/dev/rga`、`/dev/dma_heap` | GPU/CPU/OpenVINO 预处理 |

## 快速探测

```bash
uname -a
cat /etc/os-release
ls -l /dev/dri /dev/rga /dev/mpp* /dev/dma_heap 2>/dev/null || true
find /sys/class/drm -maxdepth 2 -type f \( -name status -o -name modes -o -name enabled \) -print -exec cat {} \; 2>/dev/null
modetest -c 2>/dev/null | sed -n '1,160p'
```

如果只想确认机身 LCD：

```bash
for c in /sys/class/drm/card*-*/status; do
  echo "== $c =="
  cat "$c"
  modes="${c%/status}/modes"
  [ -f "$modes" ] && cat "$modes"
done
```

## 相关教程

- [D4/D6 RK3588 玩法](d4-d6-rk3588.md)
- [Ultra Core Ultra 5 125H 玩法](ultra-core-ultra.md)
- [机身 640x172 LCD 与 DRM/KMS](lcd-drm.md)
- [参考 rknn_model_zoo 运行 RKNN 模型](../ai-models/rknn-model-zoo.md)
- [参考 OpenVINO 运行模型](../ai-models/openvino.md)

