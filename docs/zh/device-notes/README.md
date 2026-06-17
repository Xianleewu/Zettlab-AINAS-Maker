# 实测设备记录

本目录用于记录仓库维护者或社区玩家真实设备的只读观察结果，便于教程区分 x86_64、Rockchip、不同内核和不同硬件节点。

## 2026-06-17 实验设备记录

| 设备 | 读取结果 | 适合优先验证 |
| --- | --- | --- |
| Zettlab-D6-Ultra-3370 | Debian 12 bookworm、Linux `6.12.48-zettos`、x86_64、Intel Core Ultra 5 125H、Docker `28.0.4`、`/dev/dri/card0`、`/dev/dri/renderD128`、LCD connector `eDP-1`、mode `172x640@60` | OpenVINO、VAAPI/QSV、Immich OpenVINO、Jellyfin `/dev/dri`、Frigate OpenVINO、LCD/DRM |
| 实验设备 B | 网络在线，Web UI 可访问，SSH 未取得系统信息 | 待补充 |

## 建议记录命令

```bash
hostname
uname -a
cat /etc/os-release
docker version
ls -l /dev/dri /dev/rga /dev/mpp* /dev/dma_heap /dev/video* 2>/dev/null || true
cat /sys/kernel/debug/rknpu/version 2>/dev/null || true
modetest -c 2>/dev/null | sed -n '1,180p'
```

公开提交前请删除公网不可见的内网 IP、token、设备序列号和个人路径。
