# 在 AINAS 上安装 Frigate

Frigate 适合把 AINAS 作为摄像头 NVR、目标检测和 Home Assistant 联动中心。AINAS 上常见路线有：

- Rockchip 设备：`stable-rk` 镜像 + RKNN detector + MPP/RGA 视频处理
- x86_64/Intel 设备：OpenVINO detector + `/dev/dri`
- 通用路线：CPU detector 先跑通，再切硬件加速

## 准备目录

```bash
mkdir -p /srv/frigate/config /srv/frigate/media
cd /srv/frigate
```

## Rockchip RKNN Compose 示例

适合 RK3562、RK3566、RK3568、RK3576、RK3588 等带 NPU 的设备。

先检查宿主机：

```bash
uname -r
ls -l /dev/dri /dev/dma_heap /dev/rga /dev/mpp_service 2>/dev/null || true
cat /sys/kernel/debug/rknpu/version 2>/dev/null || true
```

`docker-compose.yml`：

```yaml
services:
  frigate:
    container_name: frigate
    image: ghcr.io/blakeblackshear/frigate:stable-rk
    restart: unless-stopped
    shm_size: "512mb"
    security_opt:
      - apparmor=unconfined
      - systempaths=unconfined
    devices:
      - /dev/dri:/dev/dri
      - /dev/dma_heap:/dev/dma_heap
      - /dev/rga:/dev/rga
      - /dev/mpp_service:/dev/mpp_service
    volumes:
      - /etc/localtime:/etc/localtime:ro
      - ./config:/config
      - ./media:/media/frigate
      - /sys:/sys:ro
      - type: tmpfs
        target: /tmp/cache
        tmpfs:
          size: 1000000000
    ports:
      - "8971:8971"
      - "5000:5000"
      - "8554:8554"
      - "8555:8555/tcp"
      - "8555:8555/udp"
```

如果首次调试遇到权限问题，可临时加 `privileged: true` 观察是否是权限导致；稳定后应改回最小设备权限。

`config/config.yml` 最小 RKNN detector 示例：

```yaml
mqtt:
  enabled: false

detectors:
  rknn:
    type: rknn
    num_cores: 0

model:
  path: rock-i8-yolox_nano
  model_type: yolox
  width: 416
  height: 416
  input_tensor: nhwc
  labelmap_path: /labelmap/coco-80.txt

cameras:
  test_camera:
    enabled: false
    ffmpeg:
      inputs:
        - path: rtsp://user:password@camera-ip/stream
          roles:
            - detect
```

RK3588 可尝试把 `num_cores` 设置为 `3`，但要根据摄像头数量、模型和温度做实测。

## x86_64 / OpenVINO Compose 示例

适合 Intel 核显或 Intel NPU 设备。先检查：

```bash
ls -l /dev/dri
```

Compose 中透传：

```yaml
services:
  frigate:
    image: ghcr.io/blakeblackshear/frigate:stable
    devices:
      - /dev/dri:/dev/dri
```

`config/config.yml`：

```yaml
mqtt:
  enabled: false

detectors:
  ov:
    type: openvino
    device: GPU

model:
  width: 300
  height: 300
  input_tensor: nhwc
  input_pixel_format: bgr
  path: /openvino-model/ssdlite_mobilenet_v2.xml
  labelmap_path: /openvino-model/coco_91cl_bkgr.txt
```

如果设备不支持 GPU/NPU，可先用：

```yaml
detectors:
  ov:
    type: openvino
    device: CPU
```

## Home Assistant 集成

Frigate 官方 Home Assistant 集成要求先配置 MQTT，并且 Frigate 与 Home Assistant 连接到同一个 MQTT broker。

Frigate 配置：

```yaml
mqtt:
  enabled: true
  host: 192.168.1.10
  user: frigate
  password: changeThisPassword
```

Home Assistant 中：

1. 安装并配置 MQTT integration。
2. 使用 HACS 安装 Frigate integration。
3. 重启 Home Assistant。
4. `Settings -> Devices & Services -> Add Integration -> Frigate`。
5. 填写 Frigate 地址，例如 `http://<AINAS-IP>:5000` 或反代地址。

## 验证

```bash
docker compose up -d
docker logs --tail=200 frigate
```

Rockchip NPU 负载：

```bash
cat /sys/kernel/debug/rknpu/load 2>/dev/null || true
```

访问：

```text
http://<AINAS-IP>:8971
```

## 常见问题

### Frigate 报 Bus error 或频繁重启

通常是共享内存不足。增大 `shm_size`，并根据摄像头 detect 分辨率计算需求。

### RKNN 模型未下载或不可用

检查 `config/model_cache/rknn_cache`，升级 Frigate 后可清理旧模型缓存再重启。

### Home Assistant 没有实体

检查：

- Home Assistant 是否已经安装 MQTT integration
- Frigate 是否启用 MQTT
- 两者是否连接同一个 broker
- Frigate integration 是否安装并重新添加

## 参考资料

- Frigate 安装: https://docs.frigate.video/frigate/installation/
- Frigate Object Detectors: https://docs.frigate.video/configuration/object_detectors/
- Frigate Home Assistant Integration: https://docs.frigate.video/integrations/home-assistant/

