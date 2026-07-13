# FoxClip-sample-plugin


想定出力プラグインディレクトリ構成
com.example.myplugin/
    plugin.json          # マニフェスト（必須）
    bin/
        MyPlugin.dll       # (Windows) 共有ライブラリ
        MyPlugin.pdb       # 任意: デバッグ
    locales/
        ja-JP.json
        en-US.json
    assets/
        icon.png
    config.default.toml  # 既定設定（読み取り専用）
