# LCD DRM Examples

Examples for the built-in 640x172 AINAS LCD exposed through Linux DRM/KMS.

## Probe Connectors

```bash
python3 probe_lcd.py
```

## Build KMS Demo

```bash
sudo apt-get update
sudo apt-get install -y build-essential libdrm-dev pkg-config
make
```

## Run

This writes directly to a DRM connector and may overwrite the current display content.

```bash
sudo ./kms-panel-demo --connector eDP-1 --seconds 5
```

Use `probe_lcd.py` or `modetest -c` first to confirm the connector name and mode.

