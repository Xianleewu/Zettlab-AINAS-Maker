# 将 AINAS AI 能力提供给 Frigate

Frigate 可以直接使用 OpenVINO、RKNN 等 detector，也可以通过外部 AI 服务做扩展。AINAS 常见集成方式有三种。

## 方式一：Frigate 直接使用 AINAS 本机硬件

这是延迟最低、维护成本最低的方式。

| AINAS 硬件 | Frigate 路线 |
| --- | --- |
| Rockchip RK356x/RK3576/RK3588 | `stable-rk` 镜像 + RKNN detector |
| Intel x86_64 | 默认镜像 + OpenVINO detector |
| 仅 CPU | CPU detector 或 OpenVINO CPU |

具体安装见 [Frigate 应用教程](../apps/frigate.md)。

## 方式二：AINAS 提供外部检测 HTTP 服务

如果你已经有一个自定义 RKNN/OpenVINO 服务，可以把它设计成接近 DeepStack/CodeProject.AI 的检测接口：

```text
POST /v1/vision/detection
Content-Type: multipart/form-data 或 application/json
```

响应：

```json
{
  "success": true,
  "predictions": [
    {
      "label": "person",
      "confidence": 0.91,
      "x_min": 120,
      "y_min": 80,
      "x_max": 220,
      "y_max": 360
    }
  ],
  "latency_ms": 18.6
}
```

Frigate 官方支持 DeepStack/CodeProject.AI Server detector，这类外部服务会有网络延迟，不适合高 FPS 多摄像头主检测，但适合补充分类、二次识别或特定事件确认。

## 方式三：AINAS 发布事件，Home Assistant 编排

AINAS 独立完成识别，把事件发到 MQTT：

```text
ainas/ai/event
```

Home Assistant 订阅后触发自动化。这个方式不要求 Frigate 使用 AINAS detector，适合把 AINAS 作为“旁路 AI 分析器”。

## Frigate + Home Assistant 关系

Frigate 官方说明：Frigate 可以作为独立 Docker 容器运行，也可以作为 Home Assistant App；但无论哪种方式，要把 Frigate 实体集成到 Home Assistant，都需要安装 Frigate integration。该 integration 依赖 MQTT，且 Frigate 和 Home Assistant 需要连接到同一个 MQTT broker。

## 推荐架构

```text
Camera RTSP
  -> Frigate on AINAS
    -> RKNN/OpenVINO detector
    -> MQTT events
    -> Home Assistant integration
    -> notifications / dashboard / automations
```

旁路架构：

```text
Camera snapshot / Frigate event
  -> AINAS AI HTTP service
  -> MQTT event
  -> Home Assistant automation
```

## 参考资料

- Frigate Object Detectors: https://docs.frigate.video/configuration/object_detectors/
- Frigate Installation: https://docs.frigate.video/frigate/installation/
- Frigate Home Assistant Integration: https://docs.frigate.video/integrations/home-assistant/

