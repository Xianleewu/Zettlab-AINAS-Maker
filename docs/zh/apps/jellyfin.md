# 在 AINAS 上安装 Jellyfin

Jellyfin 适合把 AINAS 作为家庭媒体库和在线播放服务器。AINAS 上最值得关注的是硬件转码：x86_64 设备通常走 `/dev/dri` + VAAPI/QSV，Rockchip RK3588/RK3588S 设备可走 RKMPP + RGA。

## 最小 Docker Compose

```yaml
services:
  jellyfin:
    image: jellyfin/jellyfin:latest
    container_name: jellyfin
    restart: unless-stopped
    ports:
      - "8096:8096/tcp"
      - "7359:7359/udp"
    volumes:
      - /data/jellyfin/config:/config
      - /data/jellyfin/cache:/cache
      - /data/media:/media:ro
```

启动：

```bash
docker compose up -d
docker compose logs -f jellyfin
```

Web 入口：

```text
http://<AINAS-IP>:8096
```

## x86_64 / Intel 核显硬件转码

先确认设备：

```bash
ls -l /dev/dri
getent group render
getent group video
```

Compose 增加：

```yaml
services:
  jellyfin:
    devices:
      - /dev/dri:/dev/dri
    group_add:
      - render
      - video
```

Jellyfin 管理后台中进入：

```text
Dashboard -> Playback -> Transcoding
```

选择 VAAPI 或 Intel Quick Sync，按设备能力启用 H.264、HEVC、AV1 等编码/解码项。

## Rockchip RKMPP/RGA 硬件转码

Jellyfin 官方 Rockchip 文档说明，RKMPP 在 Jellyfin 中包含 MPP 和 RGA，用于零拷贝转码管线。该路线主要面向 RK3588/RK3588S，Linux 是支持平台。

宿主机检查：

```bash
ls -l /dev | grep -E "mpp|rga|dri|dma_heap" || true
ls -l /dev/dri /dev/dma_heap /dev/rga /dev/mpp_service 2>/dev/null || true
```

Docker Compose 建议先用完整设备透传验证：

```yaml
services:
  jellyfin:
    image: jellyfin/jellyfin:latest
    container_name: jellyfin
    restart: unless-stopped
    network_mode: host
    security_opt:
      - systempaths=unconfined
      - apparmor=unconfined
    devices:
      - /dev/dri:/dev/dri
      - /dev/dma_heap:/dev/dma_heap
      - /dev/rga:/dev/rga
      - /dev/mpp_service:/dev/mpp_service
    volumes:
      - /data/jellyfin/config:/config
      - /data/jellyfin/cache:/cache
      - /data/media:/media:ro
```

如果部分设备节点不存在，请按宿主机实际情况删掉对应条目。

启用路径：

1. 打开 Jellyfin 管理后台。
2. 进入 `Dashboard -> Playback -> Transcoding`。
3. Hardware acceleration 选择 `Video4Linux2`/`RKMPP` 相关选项，具体名称以当前 Jellyfin 版本为准。
4. 不要勾选设备不支持的 codec。
5. 用低码率播放触发转码。

## 验证

触发转码后查看日志：

```bash
docker logs --tail=200 jellyfin
```

Rockchip 设备可观察：

```bash
sudo sh -c 'echo 1000 > /proc/mpp_service/load_interval' 2>/dev/null || true
watch -n 1 cat /proc/mpp_service/load
watch -n 1 cat /sys/kernel/debug/rkrga/load
```

x86_64 设备可观察：

```bash
sudo intel_gpu_top
```

## 常见问题

### Web 播放正常但没有硬件转码

检查：

- 是否真的触发转码，而不是 direct play
- 容器内是否能看到 `/dev/dri` 或 Rockchip 设备节点
- Jellyfin 后台是否启用硬件加速
- 选择的 codec 是否被设备支持

### Rockchip 设备缺少 `/dev/mpp_service`

这通常意味着内核、驱动或系统镜像不满足 RKMPP 要求。先确认当前 AINAS 固件是否面向该硬件提供 MPP/RGA 设备节点。

## 参考资料

- Jellyfin 容器安装: https://jellyfin.org/docs/general/installation/container/
- Jellyfin Rockchip VPU/RKMPP: https://jellyfin.org/docs/general/post-install/transcoding/hardware-acceleration/rockchip/

