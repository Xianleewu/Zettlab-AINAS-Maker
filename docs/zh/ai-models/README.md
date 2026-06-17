# 运行自己的 AI 模型

本目录用于收集在 Zettlab AINAS 上运行自有 AI 模型的教程，包括 LLM、视觉模型、语音模型、Embedding/Rerank 模型和多模态模型。

## 推荐教程结构

1. 确认模型类型和目标后端
2. 准备模型文件和配置
3. 选择运行方式：裸机、Docker、ZPK 或现有服务插件
4. 跑通最小推理
5. 记录性能、资源占用和常见问题

## 模型运行清单

| 项目 | 检查点 |
| --- | --- |
| 模型格式 | ONNX、RKNN、GGUF、PyTorch、TensorRT、OpenVINO 等 |
| 推理后端 | CPU、NPU、GPU、RKNN Runtime、llama.cpp、ONNX Runtime 等 |
| 量化方式 | FP16、INT8、Q4、Q5、Q8 等 |
| 输入输出 | 输入尺寸、tokenizer、预处理、后处理 |
| 资源占用 | 内存、显存/共享内存、NPU 使用率、温度 |
| 服务方式 | CLI、HTTP API、OpenAI-compatible API、WebUI |

## 最小验证命令建议

写教程时建议提供类似下面的最小验证步骤：

```bash
uname -a
free -h
lsblk
```

如果模型跑在容器中，也记录：

```bash
docker version
docker compose version
docker ps
```

## 可新增的教程方向

- [rknn-model-zoo.md](rknn-model-zoo.md)：参考 Rockchip rknn_model_zoo 运行自己的 RKNN 模型
- [openvino.md](openvino.md)：参考 Intel OpenVINO 在设备上运行自己的模型
- `run-gguf-llm.md`：用 llama.cpp 类后端运行 GGUF 模型
- `run-rknn-vision-model.md`：运行 RKNN 视觉模型
- `embedding-service.md`：部署本地 Embedding 服务
- `openai-compatible-api.md`：暴露兼容 OpenAI API 的本地推理服务
- `benchmark-template.md`：模型性能测试模板

## 性能记录模板

| 模型 | 后端 | 量化 | 输入 | 平均耗时 | 内存占用 | 温度 | 备注 |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 待填写 | 待填写 | 待填写 | 待填写 | 待填写 | 待填写 | 待填写 | 待填写 |
