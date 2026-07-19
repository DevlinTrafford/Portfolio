import requests
import matplotlib.pyplot as plt
import os
import uuid
from datetime import datetime

# Define network constants
CHAIN_ID = "solana"
NETWORK = "solana"

# API Endpoints
# Dexscreener uses /tokens/ to search by contract address
DEXSCREENER_TOKEN_URL = "https://api.dexscreener.com/latest/dex/tokens/{token_address}"
COINGECKO_SIMPLE = "https://api.coingecko.com/api/v3/simple/price"
# GeckoTerminal requires a pool address, not a token address
GECKO_TERMINAL_CHART = "https://api.geckoterminal.com/api/v2/networks/{network}/pools/{pool_address}/ohlcv/{timeframe}"

def get_sol_price():
    """
    Fetches the current price of Solana (SOL) and its 24h change from CoinGecko.
    """
    try:
        params = {
            "ids": "solana",
            "vs_currencies": "usd",
            "include_24hr_change": "true"
        }
        r = requests.get(COINGECKO_SIMPLE, params=params, timeout=10)
        data = r.json()
        
        return {
            "price": data["solana"]["usd"],
            "change_24h": data["solana"]["usd_24h_change"]
        }
    except Exception as e:
        print(f"Error fetching SOL price: {e}")
        return None

def get_token_info(token_address):
    """
    Fetches token metrics from Dexscreener using the token's contract address.
    """
    try:
        r = requests.get(DEXSCREENER_TOKEN_URL.format(token_address=token_address), timeout=10)
        data = r.json()

        pairs = data.get("pairs")
        if not pairs:
            return None

        # Dexscreener returns multiple pools; we grab the most liquid one (index 0)
        pair = pairs[0]

        return {
            "name": pair.get("baseToken", {}).get("name"),
            "symbol": pair.get("baseToken", {}).get("symbol"),
            "price": float(pair.get("priceUsd", 0)),
            "market_cap": pair.get("marketCap", "N/A"),
            "liquidity": pair.get("liquidity", {}).get("usd", "N/A"),
            "volume_24h": pair.get("volume", {}).get("h24", "N/A"),
            "pool_address": pair.get("pairAddress") # Saved to help us generate the chart!
        }
    except Exception as e:
        print(f"Error fetching token info: {e}")
        return None

def generate_chart(token_address, timestep="day"):
    """
    Generates a line chart of closing prices. 
    Because GeckoTerminal needs a pool address, we find the pool via Dexscreener first.
    """
    try:
        # 1. Get the pool address associated with this token
        token_info = get_token_info(token_address)
        if not token_info or not token_info.get("pool_address"):
            return None
            
        pool_address = token_info["pool_address"]

        # 2. Fetch OHLCV data from GeckoTerminal using the pool address
        r = requests.get(
            GECKO_TERMINAL_CHART.format(network=NETWORK, pool_address=pool_address, timeframe=timestep),
            params={"aggregate": 1},
            timeout=10
        )
        data = r.json()
        ohlcv_list = data.get("data", {}).get("attributes", {}).get("ohlcv_list", [])

        if not ohlcv_list:
            return None

        # GeckoTerminal returns data newest to oldest. Reverse it so time flows left to right.
        ohlcv_list.reverse()

        # Extract timestamps (index 0) and closing prices (index 4)
        time = [datetime.fromtimestamp(p[0]) for p in ohlcv_list]
        closing_price = [p[4] for p in ohlcv_list] 

        # 3. Generate the chart using matplotlib
        plt.figure(figsize=(10, 5)) 
        plt.plot(time, closing_price, color='blue', linewidth=2)
        plt.title(f"Price Chart - {token_info['symbol']}")
        plt.xlabel("Time")
        plt.ylabel("Price (USD)")
        plt.grid(True, linestyle='--', alpha=0.7)
        plt.xticks(rotation=45) # Angle timestamps to prevent overlap
        plt.tight_layout()

        # Save to a uniquely named file to prevent bot users from overwriting each other's charts
        filename = f"chart_{uuid.uuid4().hex}.png"
        plt.savefig(filename)
        plt.close()

        return filename

    except Exception as e:
        print(f"Chart Error: {e}")
        return None