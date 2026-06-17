# Zettlab AINAS Maker Documentation

This is the English documentation entry for Zettlab AINAS Maker. English pages are prepared for multilingual navigation and can be expanded progressively.

## Topic Index

| Topic | Description |
| --- | --- |
| [AI models](ai-models/README.md) | Model formats, inference backends, runtime layout, and validation |
| [Hardware](hardware/README.md) | D4/D6 RK3588, Ultra Core Ultra 5 125H, built-in LCD, DRM/KMS |
| [Apps](apps/README.md) | Immich, Jellyfin, Frigate, and other maker apps |
| [Containers](containers/README.md) | Docker access to NPU, GPU, MPP, RGA, devices, and permissions |
| [Display](display/README.md) | HDMI, SPI/I2C screens, dashboards, and autostart |
| [ZPK](zpk/README.md) | ZPK project structure, packaging, installation, sharing, and import |
| [Integrations](integrations/README.md) | Home Assistant, Frigate, MQTT, and REST APIs |
| [Device notes](device-notes/README.md) | Real device observations and suitable validation routes |
| [Cases](cases/README.md) | Reproducible maker projects with hardware and software details |
| [References](../references.md) | Official docs and upstream repositories |

## Featured Tutorials

| Tutorial | Description |
| --- | --- |
| [Third-party ZPK sources](zpk/third-party-sources.md) | Import a single ZPK or add a GitHub/HTTP app source similar to a community app store |
| [Immich](apps/immich.md) | Photo backup, smart search, ML hardware acceleration, and video transcoding |
| [Jellyfin](apps/jellyfin.md) | Media server setup with hardware transcoding notes |
| [Frigate](apps/frigate.md) | NVR and object detection with RKNN/OpenVINO |
| [RKNN model zoo](ai-models/rknn-model-zoo.md) | Convert and run custom models on Rockchip NPU |
| [OpenVINO](ai-models/openvino.md) | Run custom models on Intel CPU/GPU/NPU |
| [Home Assistant](integrations/homeassistant.md) | Expose AINAS AI metrics and events via MQTT or REST |
| [Built-in LCD and DRM/KMS](hardware/lcd-drm.md) | Probe and render to the built-in 640x172 LCD |

## Shared Cases

| Case | Type | Status | Link |
| --- | --- | --- | --- |
| Local image recognition service | AI model + NPU/GPU | Planned | [Planned](cases/README.md) |
| Home photo AI search | AI model + storage | Planned | [Planned](cases/README.md) |
| Local voice assistant | AI model + audio | Planned | [Planned](cases/README.md) |
| AINAS status screen | Display + system metrics | Planned | [Planned](cases/README.md) |
| Hardware video transcoding workflow | MPP + Docker | Planned | [Planned](cases/README.md) |
| Custom ZPK sharing workflow | ZPK | Planned | [Planned](cases/README.md) |

## Language Maintenance

- Use `docs/zh/` as the primary source until the English version is translated.
- Keep the same relative path across languages whenever possible.
- Mark unfinished translated pages as `Planned` instead of linking to missing content.
- Keep the root [README](../../README.md) as the global index.
