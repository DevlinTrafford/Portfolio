import sqlite3
from datetime import datetime

DB_NAME = "bot.db"


def get_connection():
    return sqlite3.connect(DB_NAME)


def init_db():
    conn = get_connection()
    cur = conn.cursor()

    cur.execute("""
    CREATE TABLE IF NOT EXISTS users (
        telegram_id INTEGER PRIMARY KEY
    )
    """)

    cur.execute("""
    CREATE TABLE IF NOT EXISTS watchlists (
        id INTEGER PRIMARY KEY AUTOINCREMENT,
        telegram_id INTEGER,
        contract_address TEXT,
        date_added TEXT
    )
    """)

    conn.commit()
    conn.close()


def add_user(user_id: int):
    conn = get_connection()
    cur = conn.cursor()
    cur.execute("INSERT OR IGNORE INTO users (telegram_id) VALUES (?)", (user_id,))
    conn.commit()
    conn.close()


def add_watchlist(user_id: int, contract: str):
    conn = get_connection()
    cur = conn.cursor()

    cur.execute("""
        INSERT INTO watchlists (telegram_id, contract_address, date_added)
        VALUES (?, ?, ?)
    """, (user_id, contract, datetime.utcnow().isoformat()))

    conn.commit()
    conn.close()


def remove_watchlist(user_id: int, contract: str):
    conn = get_connection()
    cur = conn.cursor()

    cur.execute("""
        DELETE FROM watchlists
        WHERE telegram_id = ? AND contract_address = ?
    """, (user_id, contract))

    conn.commit()
    conn.close()


def get_watchlist(user_id: int):
    conn = get_connection()
    cur = conn.cursor()

    cur.execute("""
        SELECT contract_address FROM watchlists
        WHERE telegram_id = ?
    """, (user_id,))

    rows = cur.fetchall()
    conn.close()
    return [r[0] for r in rows]
    