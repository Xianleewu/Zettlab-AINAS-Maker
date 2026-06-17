# 将 AINAS AI 能力接入 Home Assistant

Home Assistant 适合做家庭自动化入口。AINAS 可以把本机状态、AI 推理结果、媒体事件、相册事件或摄像头识别结果以 MQTT 或 REST API 的方式提供给 Home Assistant。

## 推荐路线

| 需求 | 推荐方案 |
| --- | --- |
| 展示温度、磁盘、NPU/GPU 负载 | MQTT sensor 或 RESTful sensor |
| 推送识别事件 | MQTT retained/discovery + event topic |
| 调用图片识别、LLM、TTS | REST command、Webhook 或自定义 integration |
| 接入 Frigate 摄像头实体 | Frigate integration + MQTT |

## 路线一：MQTT Discovery

Home Assistant 的 MQTT discovery 默认前缀是 `homeassistant`。AINAS 服务只需要发布 discovery 配置和状态 topic，就能让实体自动出现。

安装客户端：

```bash
sudo apt-get update
sudo apt-get install -y mosquitto-clients
```

发布一个 AINAS AI 延迟传感器：

```bash
BROKER=192.168.1.10
DEVICE_ID=ainas_ai

mosquitto_pub -h "$BROKER" -r \
  -t "homeassistant/sensor/${DEVICE_ID}/ai_latency/config" \
  -m '{
    "name": "AINAS AI Latency",
    "unique_id": "ainas_ai_latency_ms",
    "state_topic": "ainas/ai/state",
    "value_template": "{{ value_json.latency_ms }}",
    "unit_of_measurement": "ms",
    "device": {
      "identifiers": ["ainas_ai"],
      "name": "AINAS AI",
      "manufacturer": "Zettlab"
    },
    "origin": {
      "name": "ainas-ai-bridge",
      "sw_version": "0.1"
    }
  }'
```

发布状态：

```bash
mosquitto_pub -h "$BROKER" \
  -t "ainas/ai/state" \
  -m '{"latency_ms": 18.6, "backend": "rknn", "model": "yolov8n"}'
```

## 路线二：RESTful Sensor

如果 AINAS 服务已经提供 HTTP 状态接口：

```text
GET http://<AINAS-IP>:8080/metrics
```

返回：

```json
{
  "backend": "openvino",
  "device": "GPU",
  "latency_ms": 12.4,
  "queue": 0
}
```

Home Assistant `configuration.yaml`：

```yaml
rest:
  - resource: "http://192.168.1.20:8080/metrics"
    scan_interval: 30
    sensor:
      - name: "AINAS AI Latency"
        value_template: "{{ value_json.latency_ms }}"
        unit_of_measurement: "ms"
        json_attributes:
          - backend
          - device
          - queue
```

## 路线三：AI 事件自动化

AINAS 识别到事件后发布：

```bash
mosquitto_pub -h "$BROKER" \
  -t "ainas/ai/event" \
  -m '{"type":"person_detected","camera":"front_door","score":0.92}'
```

Home Assistant 自动化示例：

```yaml
automation:
  - alias: "AINAS person detected"
    triggers:
      - trigger: mqtt
        topic: "ainas/ai/event"
    conditions:
      - condition: template
        value_template: "{{ trigger.payload_json.type == 'person_detected' }}"
    actions:
      - action: notify.mobile_app_phone
        data:
          message: "AINAS detected a person at {{ trigger.payload_json.camera }}"
```

## 服务端接口建议

AINAS AI 服务建议至少提供：

```text
GET  /health
GET  /metrics
POST /v1/vision/detect
POST /v1/speech/transcribe
POST /v1/tts
POST /v1/chat/completions
```

这样 Home Assistant 可以用 REST、Webhook、自定义组件或 Node-RED 调用。

## 安全建议

- 不要把无鉴权 AI 服务暴露到公网。
- MQTT 用户只给必要 topic 权限。
- 识别结果涉及家庭隐私时，默认只保留摘要，不上传原图。
- 对 LLM/TTS 等接口设置速率限制，避免自动化误触发。

## 参考资料

- Home Assistant RESTful integration: https://www.home-assistant.io/integrations/rest/
- Home Assistant MQTT sensor: https://www.home-assistant.io/integrations/sensor.mqtt/
- Home Assistant MQTT discovery: https://www.home-assistant.io/integrations/mqtt/#mqtt-discovery

