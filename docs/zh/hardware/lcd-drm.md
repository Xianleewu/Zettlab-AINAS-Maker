# 机身 640x172 LCD 与 DRM/KMS

D4、D6 和 Ultra 系列机身都有一块 640x172 的 LCD。系统使用 Linux DRM/KMS 框架管理显示，因此玩家可以用标准 Linux 图形栈或低层 KMS 工具做状态屏、任务面板、播放器封面、AI 识别结果提示等玩法。

## 方向与分辨率

实测 Ultra 设备上，`modetest` 看到的 mode 是：

```text
172x640 60.00
```

这通常表示面板在 DRM 中按竖向扫描方向暴露，而机身物理使用时更像横向 `640x172`。开发 UI 时建议：

- 设计稿按 `640x172` 横向画布做。
- 实际输出时根据 connector mode 旋转 90 度或 270 度。
- 不要把 UI 写死为唯一方向，先读 `modetest` 或 `/sys/class/drm`。

## 查找 LCD connector

```bash
for c in /sys/class/drm/card*-*/status; do
  dir="${c%/status}"
  echo "== ${dir##*/} =="
  cat "$c"
  [ -f "$dir/modes" ] && cat "$dir/modes"
done
```

在实测 D6 Ultra 上：

```text
card0-eDP-1
connected
172x640
```

更完整的 DRM 查询：

```bash
modetest -M i915 -c | sed -n '1,180p'
```

Rockchip 设备可以先尝试：

```bash
modetest -M rockchip -c | sed -n '1,180p'
```

如果不知道驱动名：

```bash
ls /sys/class/drm
modetest -c | sed -n '1,180p'
```

## 玩法方向

| 玩法 | 技术路线 |
| --- | --- |
| 系统状态屏 | Python/Go/C 读取指标，DRM/KMS 或 framebuffer 输出 |
| Docker/ZPK 应用状态 | Docker API/CLI + 小屏 UI |
| AI 任务进度 | 模型服务 `/metrics` + LCD Dashboard |
| Frigate 告警 | MQTT 订阅事件 + LCD 提示 |
| Immich/Jellyfin 状态 | 服务 API + 小屏展示 |
| Home Assistant 面板 | MQTT/REST + 本地渲染 |

## 方案一：只读探测脚本

仓库提供了一个只读探测脚本：

```bash
python3 examples/lcd-drm/probe_lcd.py
```

它会扫描 `/sys/class/drm`，找出 connected connector 和 modes，适合贴到 issue 或案例里。

## 方案二：KMS 测试图

仓库提供一个最小 C 示例：`examples/lcd-drm/kms_panel_demo.c`。

安装依赖：

```bash
sudo apt-get update
sudo apt-get install -y build-essential libdrm-dev pkg-config
```

编译：

```bash
cd examples/lcd-drm
make
```

运行前先确认当前 LCD 是否可以被你的程序接管。KMS 程序可能会覆盖当前屏幕内容。

```bash
sudo ./kms-panel-demo --connector eDP-1 --seconds 5
```

如果是 Rockchip：

```bash
sudo ./kms-panel-demo --card /dev/dri/card0 --connector eDP-1 --seconds 5
```

说明：

- 示例会选择 connector 的 preferred mode，创建 dumb buffer，并显示彩条。
- 如果 mode 是 `172x640`，示例会按实际 mode 画；横向 UI 需要自己旋转像素。
- 不建议在生产系统里长期用测试程序抢占 DRM master。

## 方案三：用 Web 技术做状态屏

如果系统有浏览器/Wayland/X11 环境，可以用 Web 页面做 UI，然后全屏显示到 LCD。这对玩家最容易迭代：

```text
Metrics API / MQTT
  -> local web dashboard
  -> fullscreen browser
  -> LCD
```

适合展示：

- 存储池容量
- 磁盘温度
- 网络速率
- AI 推理延迟
- 当前转码任务
- Home Assistant 告警

## 方案四：ZPK 化

把 LCD 面板做成 ZPK 应用时建议：

- 单独声明需要访问 DRM 或显示服务。
- 提供“启用/停用 LCD 面板”的开关。
- 保留官方 UI 恢复路径。
- 不要默认抢占外接 HDMI。
- 提供只读预览模式，先确认 connector 和 mode。

## 常见问题

### 为什么是 172x640，不是 640x172

这是 DRM/KMS 中的面板扫描方向和物理装配方向差异。UI 层可以旋转处理。

### 找不到 connected connector

检查：

```bash
ls -l /dev/dri
ls /sys/class/drm
dmesg | grep -Ei "drm|edp|panel|display" | tail -100
```

### 程序提示 Permission denied

普通用户可能没有 `/dev/dri/card0` 权限。调试时可用 `sudo`，长期运行应使用合适的用户组或系统服务权限。

### 程序提示 Device or resource busy

可能已有系统 UI、Wayland、Xorg 或其它服务持有 DRM master。优先使用系统提供的显示接口；不要在生产环境强行 kill 图形服务。

## 参考资料

- Linux kernel DRM/KMS documentation: https://docs.kernel.org/gpu/drm-kms.html
- libdrm repository: https://gitlab.freedesktop.org/mesa/drm
- modetest source: https://gitlab.freedesktop.org/mesa/drm/-/tree/main/tests/modetest

