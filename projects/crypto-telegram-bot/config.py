# config.py
import os

# Hardcode it for local testing
BOT_TOKEN = "8813805944:AAE6rsrUg5jMLnIvKXISrHBXg8eFiZk_8Cw"

if not BOT_TOKEN:
    raise ValueError("Missing TELEGRAM_BOT_TOKEN environment variable")