# DIY 屏幕显示

本目录用于记录 Zettlab AINAS 外接屏幕、状态面板、信息看板和交互界面的制作方法。

## 常见方案

| 方案 | 适合场景 | 关注点 |
| --- | --- | --- |
| HDMI 屏 | 桌面看板、Web UI、调试界面 | 分辨率、窗口管理、自启动 |
| USB 小屏 | 状态显示、传感器数据 | 驱动、供电、刷新率 |
| SPI/I2C 屏 | 低功耗状态屏 | GPIO、内核驱动、Python/Node 库 |
| Web Dashboard | 跨设备访问、远程控制 | 服务端口、鉴权、反向代理 |
| Framebuffer/DRM | 无桌面环境显示 | 字体、渲染库、设备权限 |

## 教程建议包含

- 屏幕型号、接口和分辨率
- 接线或连接方式
- 系统识别结果
- 显示程序运行方式
- 开机自启动方式
- 异常恢复方法

## 检查命令

```bash
ls -l /dev/fb* /dev/dri 2>/dev/null || true
xrandr 2>/dev/null || true
modetest 2>/dev/null || true
dmesg | tail -100
```

## systemd 自启动模板

```ini
[Unit]
Description=AINAS Display Dashboard
After=network-online.target
Wants=network-online.target

[Service]
WorkingDirectory=/opt/ainas-display
ExecStart=/usr/bin/python3 /opt/ainas-display/main.py
Restart=always
RestartSec=3

[Install]
WantedBy=multi-user.target
```

启用：

```bash
sudo cp ainas-display.service /etc/systemd/system/
sudo systemctl daemon-reload
sudo systemctl enable --now ainas-display.service
sudo systemctl status ainas-display.service
```

## 可新增的教程方向

- `hdmi-dashboard.md`：HDMI 屏显示设备状态 Web Dashboard
- `spi-oled-status.md`：SPI/I2C OLED 显示 CPU、温度、磁盘状态
- `touch-panel.md`：触摸屏做本地控制面板
- `display-autostart.md`：显示程序开机自启动和日志排查

