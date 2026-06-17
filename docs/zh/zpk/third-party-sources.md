# 第三方 ZPK 源与应用市场

本教程说明一种类似 Home Assistant Community Store 的第三方应用分发模式：用户可以导入单个第三方 ZPK，也可以配置 GitHub、HTTP 或其它来源，让应用市场展示这些源里提供的第三方 App。

> 说明：本文是社区源机制的建议结构。实际字段、导入入口和权限模型应以当前 Zettlab AINAS 应用商店/ZPK 平台能力为准。

## 目标

- 用户可以手动导入一个 `.zpk` 文件安装第三方应用。
- 用户可以添加一个第三方源 URL，让应用市场读取第三方 App 列表。
- 开发者可以维护自己的源仓库，发布多个 ZPK 应用。
- 第三方源可被审计、回滚、镜像和社区协作维护。

## 用户安装方式

### 方式一：导入单个 ZPK

适合测试版、小范围分享或离线安装。

1. 从开发者发布页下载 `.zpk` 文件。
2. 校验文件来源、版本和校验值。
3. 在 AINAS 应用商店中选择“导入本地 ZPK”。
4. 确认应用名称、版本、权限、端口、数据目录。
5. 安装并启动应用。
6. 查看运行日志并完成首次配置。

安装前建议检查：

| 项目 | 说明 |
| --- | --- |
| 来源 | 是否来自可信开发者或可信仓库 |
| 版本 | 是否适配当前 AINAS 系统版本 |
| 权限 | 是否需要访问硬盘、网络、NPU/GPU/MPP/RGA、摄像头、麦克风 |
| 数据目录 | 是否会读写用户数据 |
| 端口 | 是否暴露局域网服务 |
| 签名/校验 | 是否提供 sha256、签名或发布说明 |

### 方式二：添加第三方源

适合长期订阅某个开发者或社区维护的应用集合。

1. 打开 AINAS 应用商店。
2. 进入“第三方源”或“社区源”配置页。
3. 添加源 URL，例如：

```text
https://raw.githubusercontent.com/example/ainas-zpk-store/main/store.json
```

4. 刷新源索引。
5. 在第三方应用列表中选择应用。
6. 查看权限和发布说明后安装。

源 URL 可以来自：

- GitHub raw 文件
- GitHub Pages
- 自建 HTTPS 静态站点
- 局域网 HTTP 服务
- 对象存储公开链接

## 第三方源推荐结构

一个最小源仓库可以这样组织：

```text
ainas-zpk-store/
  README.md
  store.json
  apps/
    hello-world/
      app.json
      README.md
      screenshots/
      releases/
        hello-world-1.0.0.zpk
```

如果应用数量很多，可以按分类拆分：

```text
ainas-zpk-store/
  store.json
  categories/
    ai.json
    media.json
    tools.json
  apps/
    ai/
    media/
    tools/
```

## 源索引示例

`store.json` 示例：

```json
{
  "schema_version": "0.1",
  "name": "Example AINAS Community Store",
  "id": "example-community-store",
  "description": "Third-party ZPK apps for Zettlab AINAS.",
  "homepage": "https://github.com/example/ainas-zpk-store",
  "maintainers": [
    {
      "name": "Example Maintainer",
      "url": "https://github.com/example"
    }
  ],
  "updated_at": "2026-06-17T00:00:00Z",
  "apps": [
    {
      "id": "hello-world",
      "name": "Hello World",
      "summary": "A minimal ZPK app for testing third-party import.",
      "category": "tools",
      "manifest_url": "https://raw.githubusercontent.com/example/ainas-zpk-store/main/apps/hello-world/app.json"
    }
  ]
}
```

单个应用 `app.json` 示例：

```json
{
  "schema_version": "0.1",
  "id": "hello-world",
  "name": "Hello World",
  "version": "1.0.0",
  "summary": "A minimal ZPK app for testing third-party import.",
  "description": "This app demonstrates how a third-party ZPK can be listed in a community source.",
  "developer": {
    "name": "Example Maintainer",
    "url": "https://github.com/example"
  },
  "homepage": "https://github.com/example/ainas-zpk-store/tree/main/apps/hello-world",
  "source": "https://github.com/example/hello-world-zpk",
  "license": "MIT",
  "ainas": {
    "min_version": "待填写",
    "tested_versions": ["待填写"]
  },
  "permissions": {
    "network": true,
    "ports": [8080],
    "storage": ["app_data"],
    "devices": []
  },
  "release": {
    "zpk_url": "https://github.com/example/ainas-zpk-store/releases/download/hello-world-1.0.0/hello-world-1.0.0.zpk",
    "sha256": "待填写",
    "size": 0,
    "changelog": "Initial release."
  },
  "screenshots": [
    "https://raw.githubusercontent.com/example/ainas-zpk-store/main/apps/hello-world/screenshots/home.png"
  ]
}
```

## 开发者发布流程

1. 开发并本地验证 ZPK。
2. 写清楚 README、截图、权限说明和卸载方法。
3. 生成 `.zpk` 产物。
4. 计算校验值：

```bash
sha256sum hello-world-1.0.0.zpk
```

5. 更新 `apps/<app-id>/app.json`。
6. 更新 `store.json` 的应用列表或更新时间。
7. 创建 GitHub Release 或上传到稳定的 HTTPS 地址。
8. 在干净设备上通过第三方源安装验证。

## 用户安全建议

- 优先选择 HTTPS 源。
- 优先选择公开仓库、可查看源码和发布记录的应用。
- 安装前阅读权限列表，尤其是磁盘、网络、摄像头、麦克风和硬件设备访问。
- 不要安装来源不明、无校验值、无说明文档的 ZPK。
- 对需要管理员权限或 `privileged` 容器的应用保持谨慎。
- 如果应用处理照片、视频、文档或模型数据，应确认数据是否离开本机。

## 平台侧建议

如果 AINAS 应用商店支持第三方源，建议提供：

- 源 URL 添加、删除、启用、禁用
- 源刷新和失败原因展示
- 应用权限预览
- ZPK sha256 校验
- 签名校验或可信开发者机制
- 安装前风险提示
- 第三方源与官方源的视觉区分
- 源级别的更新日志
- 应用回滚和卸载入口

## 常见问题

### 添加源后没有应用

可能原因：

- 源 URL 无法访问
- JSON 格式错误
- `apps` 列表为空
- `manifest_url` 指向的应用清单不可访问
- 应用的系统版本要求不匹配

### 下载 ZPK 失败

可能原因：

- Release 文件被删除
- 链接需要登录
- 网络无法访问 GitHub 或对象存储
- 文件大小或校验值不匹配

### 安装后无法启动

排查方向：

- 查看应用日志
- 检查端口是否冲突
- 检查数据目录权限
- 检查设备节点是否存在
- 检查系统版本和依赖是否满足

