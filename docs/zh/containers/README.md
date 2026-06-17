# Docker 访问硬件加速

本目录用于记录容器访问 Zettlab AINAS 硬件能力的方法，包括 NPU、GPU、MPP、RGA、摄像头、音频、串口和显示设备。

不同系统版本和内核驱动暴露的设备节点可能不同。教程中请写清楚实际验证过的设备节点，不要假设所有设备都一致。

## 设备节点排查

先在宿主机检查可见设备：

```bash
ls -l /dev/dri || true
ls -l /dev/rga || true
ls -l /dev/mpp* || true
ls -l /dev/dma_heap || true
ls -l /dev/video* || true
```

查看当前用户和设备权限：

```bash
id
stat -c '%n %a %U %G' /dev/dri/* 2>/dev/null || true
stat -c '%n %a %U %G' /dev/rga /dev/mpp* 2>/dev/null || true
```

## Docker Compose 示例

以下示例只作为模板。请按实际设备节点增删 `devices`，并避免无必要地使用 `privileged: true`。

```yaml
services:
  ai-service:
    image: your-image:latest
    container_name: ai-service
    restart: unless-stopped
    devices:
      - /dev/dri:/dev/dri
      - /dev/rga:/dev/rga
    volumes:
      - ./models:/models:ro
      - ./data:/data
    environment:
      - TZ=UTC
    group_add:
      - video
    ports:
      - "8080:8080"
```

如果设备节点权限复杂，可先用临时容器验证：

```bash
docker run --rm -it \
  --device /dev/dri:/dev/dri \
  --device /dev/rga:/dev/rga \
  -v "$PWD/models:/models:ro" \
  your-image:latest \
  sh
```

## 常见硬件方向

| 能力 | 常见用途 | 可能涉及 |
| --- | --- | --- |
| NPU | 视觉/语音/部分 AI 推理 | RKNN Runtime、驱动设备节点、模型转换 |
| GPU | 图形渲染、部分计算后端 | `/dev/dri`、Mesa、OpenCL/Vulkan |
| MPP | 视频编解码 | FFmpeg、GStreamer、mpp service |
| RGA | 图像缩放、颜色转换、拷贝 | `/dev/rga`、图像预处理 |
| 摄像头 | 视频采集、检测识别 | `/dev/video*`、V4L2 |
| 音频 | 语音识别、TTS、播放 | ALSA/PulseAudio/PipeWire |

## 可新增的教程方向

- `npu-in-docker.md`：容器访问 NPU 并运行 RKNN 模型
- `gpu-in-docker.md`：容器访问 GPU/DRI
- `mpp-ffmpeg.md`：容器中使用硬件视频编解码
- `rga-preprocess.md`：容器中使用 RGA 做图像预处理
- `camera-passthrough.md`：容器访问 USB/CSI 摄像头

