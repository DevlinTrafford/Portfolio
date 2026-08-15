# Solana Market Data Telegram Bot (MVP)
This started out as a hands-on learning project to explore asynchronous Python and third-party API integrations and to learn about crypto, specifically the solana blockchain. It's a lightweight Telegram bot built to track Solana tokens. The goal was to build something genuinely useful that provides real-time pricing, manages watchlists, and generates charts on the fly, all while keeping it running locally to see exactly how these different components talk to each other.

<img src="./assets/images/landing-graphic_01.png" />

# Project Requirements Specification
I set a few core constraints for myself to make this a solid learning experience:

* **Asynchronous Handling:** I wanted to make sure the bot wouldn't freeze up if multiple people used it at once, so I leaned into the `python-telegram-bot` async features.
* **API Orchestration:** The main challenge was pulling together data from a few different places (CoinGecko, Dexscreener, and GeckoTerminal) to get both the broad network data and the specific token charts.
* **State Management:** I needed a way to save user watchlists without overcomplicating things, so I opted for a local SQLite database to keep state persistent across restarts.
* **On-the-Fly Visualization:** A fun requirement was figuring out how to dynamically generate time-series price charts using Matplotlib and securely handle the temporary file creation and deletion.
* **Local Execution:** I wanted to keep the whole thing self-contained on my local machine without needing to spin up cloud infrastructure right away.

# Tech Stack / Technologies Used
* **Core:** Python 3.11+ (Choosing a modern version to utilize recent async features)
* **Libraries & Tools:** 
  * `python-telegram-bot` (For wrapping the Telegram API asynchronously)
  * `requests` (For handling the HTTP calls to external APIs)
  * `matplotlib` & `pandas` (For crunching the OHLCV data and plotting the charts)
* **Database:** SQLite3 (Perfect for lightweight, local relational data)
* **External APIs:** CoinGecko (Network pricing), Dexscreener (DEX metrics), GeckoTerminal (Chart data)

# System Architecture
I tried to keep the codebase modular so it wouldn't turn into spaghetti code as I added features. It's broken down into three main pieces:

1. **The Interface (`bot.py`):** This is the main entry point. It listens for Telegram commands and routes them to the right handler functions (like `/price` or `/chart`).
2. **The Engine (`market_data.py`):** This is where the heavy lifting happens. It manages the network calls, translating token addresses into the pool parameters needed for historical data. It also takes that raw data, formats the timestamps, and plots it into a `.png` file with a unique ID.
3. **The Memory (`database.py`):** This handles the local SQLite database. It manages the raw SQL queries to create the schemas (`users` and `watchlists`) and runs the CRUD operations so users don't lose their saved tokens.

# Results & Performance
* **System Integration:** The integration between the Telegram UI and the external APIs is solid. You can pull formatted market cap, liquidity, and volume data in just a couple of seconds.
* **Visual Output:** It accurately parses the OHLCV data, flips the time-series array so it reads chronologically left-to-right, and renders a clean Matplotlib chart.
* **Resource Management:** Since this runs locally, I had to be careful about storage. The bot hashes the chart images, sends them to Telegram, and immediately deletes the local file using a `finally` block to avoid cluttering my hard drive.


# Future Improvements:
* **Asynchronous HTTP client server framework:** Right now, I'm using the synchronous `requests` library for data fetching. While the Telegram bot itself is async, heavy traffic could slow down the event loop. I am looking into shifting the data retrieval pipeline to `aiohttp` for the next iteration of this project.
* **Performance Tracking:** Add a `/flex` command that records the market price when a user first requests a token chart. The bot would later compare the current price against that initial snapshot, reporting percentage gains/losses and hypothetical profit or loss over the tracked period. This introduces historical state tracking and opens the door for simple portfolio-style analytics.

* **Price Alerts & Notifications:** Extend the watchlist system with configurable price alerts. Users could define target prices or percentage movements, and the bot would periodically check market data and automatically notify them when alert conditions are met. This would introduce scheduled background tasks and event-driven notifications while remaining lightweight enough for local execution.



# Local Repository Structure
If you want to poke around the code, here is how I organized the project folder:

* `/bot.py` - The main app loop and Telegram command handlers.
* `/config.py` - Where I keep the environment variables (like the `BOT_TOKEN`).
* `/database.py` - The SQLite setup and query functions.
* `/market_data.py` - The API logic and the Matplotlib charting functions.
* `/requirements.txt` - All the necessary Python packages.
* `/README.md` - The standard project overview and setup guide.
* `/bot.db` - *(Generated at runtime)* The SQLite file that stores the actual user data.




## Installation

## Installation


### Windows
```bash
git clone https://github.com/DevlinTrafford/Portfolio.git
cd Portfolio/projects/crypto-telegram-bot
python -m venv venv
.\venv\Scripts\activate
pip install -r requirements.txt
```
### macOS
```bash
git clone https://github.com/DevlinTrafford/Portfolio.git
cd Portfolio/projects/crypto-telegram-bot
python3 -m venv venv
source venv/bin/activate
pip install -r requirements.txt
```

### Linux
```bash
git clone https://github.com/DevlinTrafford/Portfolio.git
cd Portfolio/projects/crypto-telegram-bot
python3 -m venv venv
source venv/bin/activate
pip install -r requirements.txt
```

