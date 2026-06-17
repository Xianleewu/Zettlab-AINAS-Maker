# Zettlab AINAS Maker 中文文档

这里是 Zettlab AINAS Maker 的中文文档入口。中文文档暂作为主源，英文和日文可以逐步同步。

## 主题索引

| 主题 | 说明 |
| --- | --- |
| [运行自己的 AI 模型](ai-models/README.md) | 模型格式、推理后端、目录组织、性能验证 |
| [硬件与机身可玩性](hardware/README.md) | D4/D6 RK3588、Ultra Core Ultra 5 125H、640x172 LCD、DRM/KMS |
| [应用安装与玩法](apps/README.md) | Immich、Jellyfin、Frigate 等常见玩家应用 |
| [Docker 访问硬件加速](containers/README.md) | NPU/GPU/MPP/RGA 设备透传、权限、compose 示例 |
| [DIY 屏幕显示](display/README.md) | 小屏、HDMI、SPI/I2C、状态面板和自启动 |
| [ZPK 开发与分享](zpk/README.md) | ZPK 项目结构、打包、安装、分享和导入 |
| [对外集成](integrations/README.md) | Home Assistant、Frigate、MQTT、REST API |
| [实测设备记录](device-notes/README.md) | 真实设备的系统版本、硬件节点和适用路线 |
| [玩家案例](cases/README.md) | 完整项目记录、设备清单、效果和复现步骤 |
| [参考资料](../references.md) | 官方文档和上游仓库链接 |

## 重点教程

| 教程 | 说明 |
| --- | --- |
| [第三方 ZPK 源与应用市场](zpk/third-party-sources.md) | 像 Home Assistant 社区商店一样，导入单个 ZPK 或添加 GitHub/HTTP 第三方应用源 |
| [在 AINAS 上安装 Immich](apps/immich.md) | 相册备份、智能搜索、机器学习硬件加速和视频转码 |
| [在 AINAS 上安装 Jellyfin](apps/jellyfin.md) | 媒体库和 Intel/Rockchip 硬件转码 |
| [在 AINAS 上安装 Frigate](apps/frigate.md) | 摄像头 NVR、RKNN/OpenVINO 检测和 Home Assistant 联动 |
| [参考 rknn_model_zoo 运行自己的 RKNN 模型](ai-models/rknn-model-zoo.md) | 把自己的模型转换成 RKNN 并在设备上运行 |
| [参考 OpenVINO 在 AINAS 上运行自己的模型](ai-models/openvino.md) | 在 Intel CPU/GPU/NPU 上运行自有模型 |
| [将 AINAS AI 能力接入 Home Assistant](integrations/homeassistant.md) | 通过 MQTT 或 REST 暴露状态、事件和 AI 结果 |
| [将 AINAS AI 能力提供给 Frigate](integrations/frigate.md) | AINAS 作为检测主机或外部 AI 服务 |
| [机身 640x172 LCD 与 DRM/KMS](hardware/lcd-drm.md) | 探测和渲染机身 LCD，包含 C 语言 KMS 示例 |
| [D4/D6 RK3588 玩法](hardware/d4-d6-rk3588.md) | RKNPU、MPP、RGA、DRM/KMS 硬件玩法 |
| [Ultra 系列 Core Ultra 5 125H 玩法](hardware/ultra-core-ultra.md) | OpenVINO、VAAPI/QSV、Intel GPU/NPU、DRM/KMS 玩法 |

## 分享案例索引

| 案例 | 类型 | 状态 | 链接 |
| --- | --- | --- | --- |
| 本地图片识别服务 | AI 模型 + NPU/GPU | 计划中 | [本地图片识别服务](cases/local-image-recognition.md) |
| 家庭相册 AI 检索 | AI 模型 + 存储 | 计划中 | [家庭相册 AI 检索](cases/home-photo-ai-search.md) |
| 本地语音助手 | AI 模型 + 音频 | 计划中 | [本地语音助手](cases/local-voice-assistant.md) |
| AINAS 状态小屏 | 屏幕 + 系统监控 | 计划中 | [AINAS 状态小屏](cases/ainas-status-screen.md) |
| 视频转码工作流 | MPP + Docker | 计划中 | [视频转码工作流](cases/hardware-video-transcoding.md) |
| 自定义 ZPK 分享流程 | ZPK | 计划中 | [自定义 ZPK 分享流程](cases/custom-zpk-sharing.md) |

## 多语言维护

- 新中文文档先放到 `docs/zh/` 对应目录。
- 需要英文或日文时，在 `docs/en/` 或 `docs/ja/` 建同名文件。
- 翻译未完成时，在对应索引中标注 `Planned` 或 `準備中`。
- 根目录 [README](../../README.md) 只放总索引和重要案例链接。
