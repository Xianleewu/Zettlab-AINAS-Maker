# 在 AINAS 上安装 Immich

Immich 适合把 AINAS 作为家庭相册备份和本地 AI 检索中心。官方推荐生产部署使用 Docker Compose；硬件相关能力包括视频硬件转码和机器学习硬件加速。

## 适用范围

| 场景 | 推荐路线 |
| --- | --- |
| x86_64 AINAS / Intel 核显 | Docker Compose + OpenVINO 机器学习 + QSV/VAAPI 转码 |
| Rockchip AINAS / RK3588 类设备 | Docker Compose + RKNN 机器学习 + RKMPP 转码 |
| 只想先跑通相册 | 官方 Docker Compose，不开启硬件加速 |

## 准备目录

```bash
mkdir -p /srv/immich
cd /srv/immich
wget -O docker-compose.yml https://github.com/immich-app/immich/releases/latest/download/docker-compose.yml
wget -O .env https://github.com/immich-app/immich/releases/latest/download/example.env
```

编辑 `.env`：

```bash
UPLOAD_LOCATION=/data/immich/library
DB_DATA_LOCATION=/data/immich/postgres
TZ=Asia/Shanghai
IMMICH_VERSION=release
DB_PASSWORD=changeThisPassword
```

启动：

```bash
docker compose up -d
docker compose ps
docker compose logs -f immich-server
```

默认 Web 入口通常是：

```text
http://<AINAS-IP>:2283
```

## 开启机器学习硬件加速

Immich 的机器学习服务用于 Smart Search、人脸识别等任务。官方支持 ARM NN、CUDA、ROCm、OpenVINO、RKNN 等后端。

### Intel/OpenVINO 路线

适合 x86_64 + Intel iGPU/NPU 设备。先确认宿主机有渲染设备：

```bash
ls -l /dev/dri
getent group render
getent group video
```

编辑 `docker-compose.yml` 中的 `immich-machine-learning`：

```yaml
immich-machine-learning:
  image: ghcr.io/immich-app/immich-machine-learning:${IMMICH_VERSION:-release}-openvino
  devices:
    - /dev/dri:/dev/dri
  group_add:
    - render
    - video
```

如果系统使用数字 GID 更稳定，可以用下面命令查出：

```bash
getent group render
getent group video
```

### Rockchip/RKNN 路线

适合 RK3566、RK3568、RK3576、RK3588 等支持 RKNPU 的设备。先确认驱动和版本：

```bash
cat /sys/kernel/debug/rknpu/version
ls -l /dev/dri /dev/dma_heap /dev/rga /dev/mpp_service 2>/dev/null || true
```

编辑 `immich-machine-learning` 镜像 tag，追加 `-rknn`：

```yaml
immich-machine-learning:
  image: ghcr.io/immich-app/immich-machine-learning:${IMMICH_VERSION:-release}-rknn
```

如果是 RK3576/RK3588，可以按内存情况测试：

```env
MACHINE_LEARNING_RKNN_THREADS=2
```

线程数越高，吞吐可能更好，但每个模型占用的 RAM 也会增加。

## 开启视频硬件转码

### Intel/QSV 或 VAAPI

给 `immich-server` 透传 `/dev/dri`：

```yaml
immich-server:
  devices:
    - /dev/dri:/dev/dri
```

然后在 Immich 管理后台的 Video transcoding settings 中选择合适的硬件加速方式。

### Rockchip/RKMPP

Rockchip 转码通常需要 RKMPP、RGA、dma_heap 等设备。先检查：

```bash
ls -l /dev/dri /dev/dma_heap /dev/rga /dev/mpp_service 2>/dev/null || true
```

Compose 中按实际存在的设备透传：

```yaml
immich-server:
  devices:
    - /dev/dri:/dev/dri
    - /dev/dma_heap:/dev/dma_heap
    - /dev/rga:/dev/rga
    - /dev/mpp_service:/dev/mpp_service
```

## 验证

```bash
docker compose ps
docker compose logs --tail=200 immich-machine-learning
docker compose logs --tail=200 immich-server
docker exec -it immich_machine_learning ls -l /dev/dri 2>/dev/null || true
```

在 Immich 中触发：

- 上传一批照片，等待 Smart Search 和人脸识别任务
- 上传视频，降低播放码率触发转码

观察日志中是否出现对应后端加载成功信息，或硬件设备是否有负载。

## 常见问题

### 模型服务启动但硬件不可见

检查：

```bash
docker exec -it immich_machine_learning ls -l /dev/dri /sys/kernel/debug/rknpu 2>/dev/null || true
docker compose logs --tail=200 immich-machine-learning
```

### 数据库放在网络盘导致异常

Immich 官方示例强调数据库目录应使用本地稳定存储。建议只把媒体库放到大容量数据盘，数据库放本机 SSD 或可靠本地卷。

### 硬件转码质量不如软件转码

硬件转码的质量、码率和编码效率取决于设备，通常要通过 preset、目标编码格式和码率策略调优。

## 参考资料

- Immich Docker Compose 安装: https://docs.immich.app/install/docker-compose/
- Immich 硬件转码: https://docs.immich.app/features/hardware-transcoding/
- Immich 机器学习硬件加速: https://docs.immich.app/features/ml-hardware-acceleration/
- Immich 远程机器学习: https://docs.immich.app/guides/remote-machine-learning/
