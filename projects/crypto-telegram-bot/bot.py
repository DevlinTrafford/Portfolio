import os
import asyncio
from telegram import Update
from telegram.ext import Application, CommandHandler, ContextTypes

from config import BOT_TOKEN
import database as db
import market_data as md

# ---------------------------
# START COMMAND
# ---------------------------
async def start(update: Update, context: ContextTypes.DEFAULT_TYPE):
    user_id = update.effective_user.id
    db.add_user(user_id) # Registers user in SQLite

    msg = """
Welcome to Solana Tracker Bot 🚀

Commands:
/help - Show all commands
/sol - Get SOL price
/price <contract> - Token info
/chart <contract> - Price chart (Daily candles)
/add <contract> - Add to watchlist
/remove <contract> - Remove from watchlist
/watchlist - View your tokens
"""
    await update.message.reply_text(msg)

# ---------------------------
# HELP COMMAND
# ---------------------------
async def help_cmd(update: Update, context: ContextTypes.DEFAULT_TYPE):
    await update.message.reply_text("""
Commands:
/sol
/price <contract_address>
/chart <contract_address>
/add <contract_address>
/remove <contract_address>
/watchlist
""")

# ---------------------------
# SOL PRICE COMMAND
# ---------------------------
async def sol(update: Update, context: ContextTypes.DEFAULT_TYPE):
    data = md.get_sol_price()

    if not data:
        await update.message.reply_text("Failed to fetch SOL price.")
        return

    msg = f"SOL\n\nPrice: ${data['price']:.2f}\n24h Change: {data['change_24h']:.2f}%"
    await update.message.reply_text(msg)

# ---------------------------
# TOKEN PRICE COMMAND
# ---------------------------
async def price(update: Update, context: ContextTypes.DEFAULT_TYPE):
    if not context.args: # Ensures the user actually provided a contract address
        await update.message.reply_text("Usage: /price <contract_address>")
        return

    contract = context.args[0]
    data = md.get_token_info(contract)

    if not data:
        await update.message.reply_text("Token not found or invalid contract.")
        return

    # Evaluate and format the data before injecting it into the message string
    market_cap_str = f"${data['market_cap']:,.2f}" if isinstance(data['market_cap'], (int, float)) else data['market_cap']
    liquidity_str = f"${data['liquidity']:,.2f}" if isinstance(data['liquidity'], (int, float)) else data['liquidity']
    volume_str = f"${data['volume_24h']:,.2f}" if isinstance(data['volume_24h'], (int, float)) else data['volume_24h']

    msg = f"""{data['name']} ({data['symbol']})

Price: ${data['price']}
Market Cap: {market_cap_str}
Liquidity: {liquidity_str}
24h Volume: {volume_str}
"""
    await update.message.reply_text(msg)
# ---------------------------
# CHART COMMAND
# ---------------------------
async def chart(update: Update, context: ContextTypes.DEFAULT_TYPE):
    if not context.args:
        await update.message.reply_text("Usage: /chart <contract_address>")
        return

    contract = context.args[0]
    await update.message.reply_text("Generating chart... this might take a second. ⏳")
    
    file = md.generate_chart(contract)

    if not file:
        await update.message.reply_text("Failed to generate chart. Ensure the token exists and has trading history.")
        return

    # Send the generated photo, then securely delete it from your local storage to save space
    try:
        await update.message.reply_photo(photo=open(file, "rb"))
    finally:
        if os.path.exists(file):
            os.remove(file)

# ---------------------------
# WATCHLIST ROUTINES
# ---------------------------
async def add(update: Update, context: ContextTypes.DEFAULT_TYPE):
    if not context.args:
        await update.message.reply_text("Usage: /add <contract_address>")
        return
    contract = context.args[0]
    user_id = update.effective_user.id
    db.add_watchlist(user_id, contract)
    await update.message.reply_text("Added to watchlist. ✅")

async def remove(update: Update, context: ContextTypes.DEFAULT_TYPE):
    if not context.args:
        await update.message.reply_text("Usage: /remove <contract_address>")
        return
    contract = context.args[0]
    user_id = update.effective_user.id
    db.remove_watchlist(user_id, contract)
    await update.message.reply_text("Removed from watchlist. ❌")

async def watchlist(update: Update, context: ContextTypes.DEFAULT_TYPE):
    user_id = update.effective_user.id
    tokens = db.get_watchlist(user_id)

    if not tokens:
        await update.message.reply_text("Your watchlist is empty.")
        return

    msg = "Your Watchlist:\n\n" + "\n".join([f"`{t}`" for t in tokens])
    await update.message.reply_text(msg, parse_mode='Markdown')

# ---------------------------
# MAIN LIFECYCLE
# ---------------------------
def main():
    db.init_db() # Ensure the SQLite database is created on startup

    app = Application.builder().token(BOT_TOKEN).build()

    # Register all commands with the application
    app.add_handler(CommandHandler("start", start))
    app.add_handler(CommandHandler("help", help_cmd))
    app.add_handler(CommandHandler("sol", sol))
    app.add_handler(CommandHandler("price", price))
    app.add_handler(CommandHandler("chart", chart))
    app.add_handler(CommandHandler("add", add))
    app.add_handler(CommandHandler("remove", remove))
    app.add_handler(CommandHandler("watchlist", watchlist))

    print("Bot running... Press Ctrl+C to stop.")
    app.run_polling()

if __name__ == "__main__":
    main()