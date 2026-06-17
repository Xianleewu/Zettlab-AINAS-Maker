# Zettlab AINAS Maker ドキュメント

これは Zettlab AINAS Maker の日本語ドキュメント入口です。日本語ページは多言語ナビゲーション用に用意されており、順次拡充できます。

## トピック索引

| トピック | 説明 |
| --- | --- |
| [AI モデル](ai-models/README.md) | モデル形式、推論バックエンド、実行構成、検証 |
| [ハードウェア](hardware/README.md) | D4/D6 RK3588、Ultra Core Ultra 5 125H、内蔵 LCD、DRM/KMS |
| [アプリ](apps/README.md) | Immich、Jellyfin、Frigate など |
| [コンテナ](containers/README.md) | Docker から NPU、GPU、MPP、RGA などへアクセスする方法 |
| [ディスプレイ](display/README.md) | HDMI、SPI/I2C 画面、ダッシュボード、自動起動 |
| [ZPK](zpk/README.md) | ZPK の構成、パッケージ化、インストール、共有、インポート |
| [外部連携](integrations/README.md) | Home Assistant、Frigate、MQTT、REST API |
| [実機メモ](device-notes/README.md) | 実機の観測結果と検証ルート |
| [事例](cases/README.md) | 再現可能な Maker プロジェクト |
| [参考資料](../references.md) | 公式ドキュメントと上流リポジトリ |

## 注目チュートリアル

| チュートリアル | 説明 |
| --- | --- |
| [サードパーティ ZPK ソース](zpk/third-party-sources.md) | 単体 ZPK のインポート、またはコミュニティアプリストアのような GitHub/HTTP アプリソースの追加 |
| [Immich](apps/immich.md) | 写真バックアップ、スマート検索、ML ハードウェアアクセラレーション、動画変換 |
| [Jellyfin](apps/jellyfin.md) | ハードウェアトランスコード付きメディアサーバー |
| [Frigate](apps/frigate.md) | RKNN/OpenVINO による NVR と物体検出 |
| [RKNN model zoo](ai-models/rknn-model-zoo.md) | Rockchip NPU でカスタムモデルを実行 |
| [OpenVINO](ai-models/openvino.md) | Intel CPU/GPU/NPU でカスタムモデルを実行 |
| [Home Assistant](integrations/homeassistant.md) | MQTT または REST で AINAS AI の状態とイベントを公開 |
| [内蔵 LCD と DRM/KMS](hardware/lcd-drm.md) | 内蔵 640x172 LCD の探測と描画 |

## 共有事例

| 事例 | 種類 | 状態 | リンク |
| --- | --- | --- | --- |
| ローカル画像認識サービス | AI モデル + NPU/GPU | 準備中 | [準備中](cases/README.md) |
| 家庭写真 AI 検索 | AI モデル + ストレージ | 準備中 | [準備中](cases/README.md) |
| ローカル音声アシスタント | AI モデル + 音声 | 準備中 | [準備中](cases/README.md) |
| AINAS ステータス画面 | ディスプレイ + システム監視 | 準備中 | [準備中](cases/README.md) |
| ハードウェア動画変換ワークフロー | MPP + Docker | 準備中 | [準備中](cases/README.md) |
| カスタム ZPK 共有フロー | ZPK | 準備中 | [準備中](cases/README.md) |

## 言語メンテナンス

- 日本語翻訳が完了するまでは `docs/zh/` を主な情報源として扱います。
- 可能な限り各言語で同じ相対パスを使います。
- 未翻訳ページは `準備中` として扱い、存在しないファイルへリンクしないようにします。
- ルートの [README](../../README.md) は全体索引として維持します。
