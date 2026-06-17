# Ultra 系列 Core Ultra 5 125H 玩法

D6 Ultra 等 Ultra 系列使用 Intel Core Ultra 5 125H，适合玩 OpenVINO、Intel GPU/NPU、VAAPI/QSV 硬件转码、机身 LCD 和本地 AI 服务。

## 能力地图

| 能力 | 用途 | 相关教程 |
| --- | --- | --- |
| Intel CPU/GPU/NPU | OpenVINO 推理、Embedding、视觉模型、Frigate detector | [OpenVINO](../ai-models/openvino.md) |
| VAAPI/QSV | Jellyfin/Immich 视频硬件转码 | [Jellyfin](../apps/jellyfin.md)、[Immich](../apps/immich.md) |
| DRM/KMS | 机身 LCD、外接显示、无桌面渲染 | [LCD/DRM](lcd-drm.md) |
| Docker/ZPK | 服务封装和第三方源分享 | [ZPK](../zpk/README.md) |

## 实测设备记录

2026-06-17 通过只读 SSH 在一台实验设备上读取到：

| 项目 | 信息 |
| --- | --- |
| 主机名 | `Zettlab-D6-Ultra-3370` |
| CPU | Intel Core Ultra 5 125H |
| 架构 | x86_64 |
| CPU 线程 | 18 |
| 系统 | Debian GNU/Linux 12 bookworm |
| 内核 | `6.12.48-zettos` |
| Docker | `28.0.4` |
| DRM 设备 | `/dev/dri/card0`、`/dev/dri/renderD128` |
| 机身 LCD connector | `eDP-1` |
| 机身 LCD mode | `172x640@60`，对应物理横向 640x172 |

`modetest -M i915 -c` 关键输出：

```text
Connectors:
id  encoder status     name
241 240     connected  eDP-1
  modes:
  #0 172x640 60.00 ... type: preferred, driver
```

## 设备侧检查

```bash
lscpu | sed -n '1,25p'
ls -l /dev/dri
modetest -M i915 -c | sed -n '1,180p'
python3 - <<'PY'
import openvino as ov
core = ov.Core()
print(core.available_devices)
PY
```

## 推荐项目方向

### 1. OpenVINO 推理服务

```text
ONNX/OpenVINO IR
  -> OpenVINO AUTO/GPU/NPU
  -> FastAPI/HTTP
  -> Home Assistant / 自定义 Web UI / ZPK
```

### 2. Jellyfin/Immich 硬件转码

给容器透传 `/dev/dri`：

```yaml
devices:
  - /dev/dri:/dev/dri
group_add:
  - render
  - video
```

### 3. 机身 LCD 状态屏

Ultra 设备的机身 LCD 在实测系统上暴露为 `eDP-1`，首选 mode 为 `172x640@60`。如果你用横向 UI 设计，应按 640x172 画布设计，再根据 connector orientation 或渲染库旋转输出。

相关页：

- [机身 640x172 LCD 与 DRM/KMS](lcd-drm.md)
- [OpenVINO](../ai-models/openvino.md)

## 注意事项

- Intel NPU 在不同内核、驱动和 OpenVINO 版本下可见性不同。教程里不要只写“有 NPU 就一定能用”，应实际打印 `core.available_devices`。
- 机身 LCD 可能被系统 UI 占用。直接 KMS 绘制前需要确认不会影响当前产品 UI。
- 如果要做常驻状态屏，建议通过系统支持的显示服务或受控 ZPK 接口实现，避免抢占主 UI 的 DRM master。

