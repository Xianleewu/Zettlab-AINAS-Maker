# 参考 rknn_model_zoo 运行自己的 RKNN 模型

Rockchip 的 `rknn_model_zoo` 提供了从模型导出、RKNN 转换、Python API/C API 推理到 demo 运行的示例。AINAS 玩家可以按这个模式把自己的 ONNX/PyTorch/TensorFlow 模型落到 Rockchip NPU 上。

## 基本路线

```text
训练框架模型
  -> 导出 ONNX / TFLite / TensorFlow / Caffe 等中间格式
  -> 在 x86_64 PC 或开发环境用 RKNN-Toolkit2 转成 .rknn
  -> 在 AINAS/Rockchip 设备上用 RKNN Runtime 或 RKNN-Toolkit-Lite2 推理
  -> 封装成 Docker 服务或 ZPK
```

## 为什么要分转换机和运行机

RKNN-Toolkit2 主要用于模型转换、量化、精度分析和性能评估。官方说明中，用户先在电脑上把训练模型转换成 RKNN 格式，再在开发板上用 C API 或 Python API 推理。

运行侧一般只需要：

- `.rknn` 模型文件
- 预处理代码
- 后处理代码
- RKNN Runtime / RKNN-Toolkit-Lite2
- NPU 驱动和设备节点

## 设备侧检查

```bash
uname -a
cat /proc/device-tree/model 2>/dev/null || true
cat /sys/kernel/debug/rknpu/version 2>/dev/null || true
cat /sys/kernel/debug/rknpu/load 2>/dev/null || true
ls -l /dev/dri /dev/dma_heap /dev/rga /dev/mpp_service 2>/dev/null || true
```

## 选择示例模型

`rknn_model_zoo` 覆盖的方向包括：

- 分类：MobileNet、ResNet
- 目标检测：YOLOv5、YOLOv6、YOLOv7、YOLOv8、YOLOv10、YOLO11、YOLOX、PP-YOLOE
- 分割：DeepLabV3、YOLOv5-seg、YOLOv8-seg、PPSeg、MobileSAM
- OCR：PPOCR 检测和识别
- 语音：wav2vec2、Whisper、Zipformer
- TTS 和音频分类等

建议先选一个与自己模型结构接近的示例，复用它的预处理和后处理，再替换模型。

## 转换配置要点

常见需要确认：

| 项目 | 说明 |
| --- | --- |
| `target_platform` | 例如 `rk3588`、`rk3576`、`rk3568` |
| 输入尺寸 | 必须和模型导出、预处理、部署配置一致 |
| 颜色格式 | RGB/BGR、NHWC/NCHW |
| 均值/方差 | `mean_values`、`std_values` |
| 量化 | FP16 或 INT8 |
| 量化数据集 | INT8 量化需要代表性图片或样本 |
| 后处理 | YOLO、OCR、分割等通常需要自定义后处理 |

## Docker 化建议

如果要把模型服务放进容器，先从最小设备透传开始：

```yaml
services:
  rknn-service:
    image: your-rknn-service:latest
    restart: unless-stopped
    devices:
      - /dev/dri:/dev/dri
    volumes:
      - ./models:/models:ro
      - ./data:/data
    ports:
      - "8080:8080"
```

如果推理前处理需要 RGA 或视频解码，再按实际情况加入：

```yaml
devices:
  - /dev/dri:/dev/dri
  - /dev/dma_heap:/dev/dma_heap
  - /dev/rga:/dev/rga
  - /dev/mpp_service:/dev/mpp_service
```

## 最小 HTTP 服务接口建议

为了后续接入 Home Assistant、Frigate 或其它自动化系统，建议提供统一 API：

```text
GET  /health
GET  /metrics
POST /v1/vision/detect
POST /v1/vision/classify
POST /v1/embedding
```

检测响应示例：

```json
{
  "model": "yolov8n-rk3588",
  "backend": "rknn",
  "latency_ms": 18.6,
  "objects": [
    {
      "label": "person",
      "score": 0.91,
      "box": [120, 80, 220, 360]
    }
  ]
}
```

## 验证记录模板

| 模型 | SoC | 精度 | 输入尺寸 | 单次耗时 | NPU 负载 | 内存 | 备注 |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 待填写 | 待填写 | FP16/INT8 | 待填写 | 待填写 | 待填写 | 待填写 | 待填写 |

## 参考资料

- Rockchip rknn_model_zoo: https://github.com/airockchip/rknn_model_zoo
- Rockchip rknn-toolkit2: https://github.com/airockchip/rknn-toolkit2

