# ZPK 开发与分享

本目录用于沉淀 Zettlab AINAS ZPK 应用包的开发、打包、安装、分享和导入教程。

## 建议记录的信息

| 项目 | 说明 |
| --- | --- |
| 应用目标 | 这个 ZPK 解决什么问题 |
| 项目结构 | 源码、配置、资源、脚本如何组织 |
| 运行方式 | 服务、容器、前端页面、后台任务 |
| 权限需求 | 端口、目录、设备节点、网络、硬件访问 |
| 数据目录 | 用户数据、缓存、模型文件、日志位置 |
| 打包方式 | 使用的工具、命令、产物文件 |
| 安装方式 | 本地安装、导入、升级、卸载 |

## ZPK 项目骨架建议

具体字段以当前 Zettlab AINAS 平台规范为准。一个易维护的项目通常至少区分源码、配置和发布产物：

```text
my-zpk/
  README.md
  manifest.json
  src/
  assets/
  config/
  scripts/
  dist/
```

## 分享前检查

- 是否包含 README 和截图
- 是否写清楚支持的 AINAS 系统版本
- 是否明确端口、数据目录和硬件权限
- 是否提供升级和卸载说明
- 是否移除个人账号、token、内网地址和调试日志
- 是否在干净环境中完成安装验证

## 导入/安装教程应包含

1. 下载 ZPK 文件的位置
2. 校验版本和来源
3. 导入或安装入口
4. 首次启动配置
5. 日志查看方法
6. 升级和卸载步骤

## 可新增的教程方向

- `hello-zpk.md`：第一个最小 ZPK
- `package-web-app.md`：把 Web 应用打包成 ZPK
- `package-docker-service.md`：把 Docker 服务打包成 ZPK
- [third-party-sources.md](third-party-sources.md)：第三方 ZPK 源、应用市场和导入流程
- `share-and-import.md`：分享单个 ZPK 并让其他用户导入
- `zpk-permissions.md`：ZPK 权限和数据目录约定
