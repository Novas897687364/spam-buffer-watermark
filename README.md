# Spam Buffer Watermark Toggle

Add-on for the Geode mod **Spam Buffer** by C5least. It adds a WATERMARK button to the
Spam Buffer menu that turns the "Spam Buffer by C5least" text off and on.

Made for Geometry Dash 2.2091 and Geode 6.1.0, on Windows and Android.

## If you have the Spam Buffer source code

You don't need this add-on. Add a setting to Spam Buffer's `mod.json`:

```json
"settings": {
    "show-watermark": {
        "name": "Show Watermark",
        "type": "bool",
        "default": true
    }
}
```

Then find the place (after `setupHasCompleted`, on every update) where the watermark label
gets `setVisible(...)`, and add the setting to the condition:

```cpp
watermark->setVisible(anyAssistEnabled && Mod::get()->getSettingValue<bool>("show-watermark"));
```

`watermark` and `anyAssistEnabled` stand for whatever they are called in your code.
