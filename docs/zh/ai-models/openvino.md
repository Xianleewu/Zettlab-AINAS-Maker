# 参考 OpenVINO 在 AINAS 上运行自己的模型

OpenVINO 适合 x86_64 AINAS 上的 Intel CPU、Intel GPU、Intel NPU 等硬件，也可以作为通用 CPU 推理路线。典型流程是转换模型、选择设备、运行推理，再封装成 HTTP/MQTT 服务或 ZPK。

## 基本路线

```text
ONNX / TensorFlow / TFLite / Paddle / 其它模型
  -> OpenVINO 转换或直接读取
  -> 选择 CPU / GPU / NPU / AUTO
  -> Python/C++ 推理
  -> Docker 服务 / ZPK / Frigate / Home Assistant
```

## 安装

Python 环境：

```bash
python3 -m venv .venv
. .venv/bin/activate
pip install --upgrade pip
pip install openvino
```

检查设备：

```bash
python - <<'PY'
import openvino as ov
core = ov.Core()
print(core.available_devices)
PY
```

如果要在容器中使用 Intel GPU，需要透传 `/dev/dri`：

```yaml
services:
  openvino-service:
    image: your-openvino-service:latest
    devices:
      - /dev/dri:/dev/dri
    group_add:
      - render
      - video
```

## 转换模型

OpenVINO 2026 文档中，`ovc` 是命令行模型转换器，可把支持的格式转换成 OpenVINO IR。

ONNX 示例：

```bash
ovc model.onnx --output_model model.xml
```

输出通常包括：

```text
model.xml
model.bin
```

也可以直接在 Python 中加载 ONNX：

```python
import openvino as ov

core = ov.Core()
compiled_model = core.compile_model("model.onnx", "AUTO")
```

## 最小推理骨架

```python
import numpy as np
import openvino as ov

core = ov.Core()
compiled_model = core.compile_model("model.xml", "AUTO")
input_layer = compiled_model.input(0)

dummy = np.random.rand(1, 3, 224, 224).astype(np.float32)
result = compiled_model(dummy)

print(result)
```

常见设备选择：

```python
compiled_model = core.compile_model("model.xml", "CPU")
compiled_model = core.compile_model("model.xml", "GPU")
compiled_model = core.compile_model("model.xml", "NPU")
compiled_model = core.compile_model("model.xml", "AUTO")
```

## 接入 Frigate

Frigate 内置 OpenVINO detector。x86_64 AINAS 可先用默认 OpenVINO 模型跑通：

```yaml
detectors:
  ov:
    type: openvino
    device: GPU

model:
  width: 300
  height: 300
  input_tensor: nhwc
  input_pixel_format: bgr
  path: /openvino-model/ssdlite_mobilenet_v2.xml
  labelmap_path: /openvino-model/coco_91cl_bkgr.txt
```

如果 GPU 不可用，改成：

```yaml
detectors:
  ov:
    type: openvino
    device: CPU
```

## 封装成服务

建议对外提供：

```text
GET  /health
GET  /metrics
POST /v1/infer
```

响应中带上后端和耗时：

```json
{
  "backend": "openvino",
  "device": "GPU",
  "model": "model.xml",
  "latency_ms": 12.4,
  "result": {}
}
```

## 实测记录

本仓库 2026-06-17 读取到一台实验 AINAS：

| 项目 | 信息 |
| --- | --- |
| 型号 | Zettlab-D6-Ultra-3370 |
| 系统 | Debian GNU/Linux 12 bookworm |
| 内核 | 6.12.48-zettos |
| 架构 | x86_64 |
| Docker | 28.0.4 |
| 图形设备 | `/dev/dri/card0`、`/dev/dri/renderD128` |

该设备适合优先验证 OpenVINO、VAAPI/QSV、Frigate OpenVINO detector、Immich OpenVINO ML、Jellyfin `/dev/dri` 转码。

## 参考资料

- OpenVINO 安装: https://docs.openvino.ai/2026/get-started/install-openvino.html
- OpenVINO 模型准备与 `ovc`: https://docs.openvino.ai/2026/openvino-workflow/model-preparation.html
- OpenVINO 运行推理: https://docs.openvino.ai/2026/openvino-workflow/running-inference.html

