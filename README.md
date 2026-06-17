# Zettlab AINAS Maker

Zettlab AINAS Maker is a community knowledge base for Zettlab AINAS makers: tutorials, hardware notes, ZPK packaging guides, and reproducible project cases.

## Languages

| Language | Entry |
| --- | --- |
| 简体中文 | [docs/zh](docs/zh/README.md) |
| English | [docs/en](docs/en/README.md) |
| 日本語 | [docs/ja](docs/ja/README.md) |

> The Chinese documentation is the primary source for now. English and Japanese pages are prepared as synchronized entry points and can be expanded progressively.

## Main Index

| Topic | 中文 | English | 日本語 |
| --- | --- | --- | --- |
| Run your own AI models | [运行自己的 AI 模型](docs/zh/ai-models/README.md) | [AI models](docs/en/ai-models/README.md) | [AI モデル](docs/ja/ai-models/README.md) |
| Hardware and built-in LCD | [硬件与机身可玩性](docs/zh/hardware/README.md) | [Hardware](docs/en/hardware/README.md) | [ハードウェア](docs/ja/hardware/README.md) |
| Apps and services | [应用安装与玩法](docs/zh/apps/README.md) | [Apps](docs/en/apps/README.md) | [アプリ](docs/ja/apps/README.md) |
| Docker hardware access | [Docker 访问硬件加速](docs/zh/containers/README.md) | [Containers](docs/en/containers/README.md) | [コンテナ](docs/ja/containers/README.md) |
| DIY display and dashboard | [DIY 屏幕显示](docs/zh/display/README.md) | [Display](docs/en/display/README.md) | [ディスプレイ](docs/ja/display/README.md) |
| ZPK development and sharing | [ZPK 开发与分享](docs/zh/zpk/README.md) | [ZPK](docs/en/zpk/README.md) | [ZPK](docs/ja/zpk/README.md) |
| External integrations | [对外集成](docs/zh/integrations/README.md) | [Integrations](docs/en/integrations/README.md) | [外部連携](docs/ja/integrations/README.md) |
| Device notes | [实测设备记录](docs/zh/device-notes/README.md) | [Device notes](docs/en/device-notes/README.md) | [実機メモ](docs/ja/device-notes/README.md) |
| Maker cases | [玩家案例](docs/zh/cases/README.md) | [Cases](docs/en/cases/README.md) | [事例](docs/ja/cases/README.md) |

## Featured Tutorials

| Tutorial | Description | Language |
| --- | --- | --- |
| [第三方 ZPK 源与应用市场](docs/zh/zpk/third-party-sources.md) | Import a single third-party ZPK or add a GitHub/HTTP app source, similar to a community app store. | 中文 |
| [在 AINAS 上安装 Immich](docs/zh/apps/immich.md) | Photo backup, smart search, ML hardware acceleration, and video transcoding. | 中文 |
| [在 AINAS 上安装 Jellyfin](docs/zh/apps/jellyfin.md) | Media server setup with Intel `/dev/dri` or Rockchip RKMPP/RGA hardware transcoding notes. | 中文 |
| [在 AINAS 上安装 Frigate](docs/zh/apps/frigate.md) | NVR and object detection with RKNN/OpenVINO and Home Assistant integration. | 中文 |
| [参考 rknn_model_zoo 运行自己的 RKNN 模型](docs/zh/ai-models/rknn-model-zoo.md) | Convert and run custom models on Rockchip NPU, then package them as services or ZPK apps. | 中文 |
| [参考 OpenVINO 在 AINAS 上运行自己的模型](docs/zh/ai-models/openvino.md) | Run custom models on Intel CPU/GPU/NPU and expose them as services. | 中文 |
| [将 AINAS AI 能力接入 Home Assistant](docs/zh/integrations/homeassistant.md) | Expose AINAS metrics, AI results, and events via MQTT or REST. | 中文 |
| [将 AINAS AI 能力提供给 Frigate](docs/zh/integrations/frigate.md) | Use AINAS as the detector host or as an external AI service for camera workflows. | 中文 |
| [机身 640x172 LCD 与 DRM/KMS](docs/zh/hardware/lcd-drm.md) | Probe and render to the built-in LCD through Linux DRM/KMS. | 中文 |
| [D4/D6 RK3588 玩法](docs/zh/hardware/d4-d6-rk3588.md) | Hardware playbook for RKNPU, MPP, RGA, and DRM/KMS. | 中文 |
| [Ultra 系列 Core Ultra 5 125H 玩法](docs/zh/hardware/ultra-core-ultra.md) | Hardware playbook for OpenVINO, VAAPI/QSV, Intel GPU/NPU, and DRM/KMS. | 中文 |

## Shared Cases Index

| Case | Type | Status | 中文 | English | 日本語 |
| --- | --- | --- | --- | --- | --- |
| Local image recognition service | AI model + NPU/GPU | Planned | [本地图片识别服务](docs/zh/cases/local-image-recognition.md) | [Planned](docs/en/cases/README.md) | [準備中](docs/ja/cases/README.md) |
| Home photo AI search | AI model + storage | Planned | [家庭相册 AI 检索](docs/zh/cases/home-photo-ai-search.md) | [Planned](docs/en/cases/README.md) | [準備中](docs/ja/cases/README.md) |
| Local voice assistant | AI model + audio | Planned | [本地语音助手](docs/zh/cases/local-voice-assistant.md) | [Planned](docs/en/cases/README.md) | [準備中](docs/ja/cases/README.md) |
| AINAS status screen | Display + system metrics | Planned | [AINAS 状态小屏](docs/zh/cases/ainas-status-screen.md) | [Planned](docs/en/cases/README.md) | [準備中](docs/ja/cases/README.md) |
| Hardware video transcoding workflow | MPP + Docker | Planned | [视频转码工作流](docs/zh/cases/hardware-video-transcoding.md) | [Planned](docs/en/cases/README.md) | [準備中](docs/ja/cases/README.md) |
| Custom ZPK sharing workflow | ZPK | Planned | [自定义 ZPK 分享流程](docs/zh/cases/custom-zpk-sharing.md) | [Planned](docs/en/cases/README.md) | [準備中](docs/ja/cases/README.md) |

When a real case is completed, update its status and keep the direct link, for example:

```markdown
[AINAS 状态小屏](docs/zh/cases/ainas-status-screen.md)
```

## Repository + Markdown + Wiki

This project keeps Markdown files in the repository as the source of truth:

- `docs/zh/`, `docs/en/`, `docs/ja/`: multilingual documentation source
- `docs/*/hardware/`: product-line hardware notes and built-in LCD/DRM guides
- `docs/*/apps/`: application deployment tutorials
- `docs/*/cases/`: reproducible maker cases
- `docs/*/integrations/`: integration guides for Home Assistant, Frigate, and other systems
- `examples/third-party-store/`: example third-party ZPK source index
- `examples/lcd-drm/`: DRM/KMS probing and test-pattern examples for the built-in LCD
- `wiki/`: lightweight GitHub Wiki pages that point back to the repository docs
- `docs/references.md`: official references used by tutorials
- `CONTRIBUTING.md`: contribution rules and documentation quality checklist

Recommended workflow:

1. Write or update Markdown files in `docs/<language>/`.
2. Add the page to the language index and the root `README.md` if it is a public tutorial or case.
3. Keep Wiki pages short and link to repository docs instead of duplicating full content.
4. Review whether translations need to be added, updated, or marked as pending.

## Quick Contribution

Use the Chinese tutorial template as the starting point:

```bash
cp docs/zh/tutorial-template.md docs/zh/cases/my-project.md
```

Before submitting, check:

- Device model, system version, and verification date are listed.
- Installation, configuration, run, validation, and rollback steps are included.
- Commands are copyable and risky operations are clearly marked.
- No secrets, tokens, private image credentials, or personal data are committed.
