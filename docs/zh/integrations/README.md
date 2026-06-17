# 对外集成

本目录收集如何把 AINAS 上的 AI、媒体和自动化能力提供给其它系统。

## 集成索引

| 系统 | 适合场景 | 教程 |
| --- | --- | --- |
| Home Assistant | 状态传感器、事件、自动化、AI 服务调用 | [Home Assistant](homeassistant.md) |
| Frigate | 摄像头目标检测、NVR、Home Assistant 摄像头实体 | [Frigate](frigate.md) |

## 推荐接口风格

- 状态数据：MQTT discovery 或 RESTful sensor
- 事件数据：MQTT event topic
- 图片/视频推理：HTTP API
- 实时视频：RTSP/WebRTC
- 应用安装：ZPK 或第三方源

