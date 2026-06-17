# 应用安装与玩法

本目录收集在 Zettlab AINAS 上部署常见第三方应用的教程，重点关注存储目录、硬件加速、容器权限、ZPK 化和与 AI 能力的结合。

## 应用索引

| 应用 | 典型用途 | 教程 |
| --- | --- | --- |
| Immich | 相册备份、智能搜索、人脸识别、视频转码 | [Immich](immich.md) |
| Jellyfin | 媒体库、在线播放、硬件转码 | [Jellyfin](jellyfin.md) |
| Frigate | 摄像头 NVR、目标检测、Home Assistant 联动 | [Frigate](frigate.md) |

## 写应用教程时请记录

- 应用版本和镜像 tag
- 数据目录和媒体目录
- 是否需要访问 `/dev/dri`、`/dev/dma_heap`、`/dev/rga`、`/dev/mpp_service`、NPU 等设备
- 是否需要 `privileged`，以及稳定后如何收敛权限
- 端口、反向代理、局域网访问方式
- 备份、升级、回滚和卸载方法

