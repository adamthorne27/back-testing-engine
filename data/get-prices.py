import yfinance as yf
import pandas as pd
import numpy as np

# --- helper -------------------------------------------------------------
def calc_rsi(close: pd.Series, window: int = 14) -> pd.Series:
    """Wilder‑style RSI implemented only with pandas (no TA‑Lib)."""
    delta = close.diff()
    gain = delta.clip(lower=0)
    loss = -delta.clip(upper=0)

    avg_gain = gain.ewm(alpha=1/window, min_periods=window).mean()
    avg_loss = loss.ewm(alpha=1/window, min_periods=window).mean()

    rs = avg_gain / avg_loss
    rsi = 100 - (100 / (1 + rs))
    return rsi

# -----------------------------------------------------------------------
def fetch_and_save_data(ticker: str = "ANF",
                        start_date: str = "2017-01-01",
                        end_date:   str = "2023-01-01",
                        rv_window_30: int = 30,
                        rv_window_20: int = 20) -> None:
    """Download price data and add realized‑vol, IV‑rank‑proxy, RSI."""
    # 1. Pull daily OHLCV
    df = yf.download(ticker, start=start_date, end=end_date)
    if df.empty:
        raise ValueError(f"No data returned for {ticker}")

    df.reset_index(inplace=True)              # 'Date' becomes a column

    # 2. Log returns
    df["LogReturn"] = np.log(df["Close"] / df["Close"].shift(1))

    # 3. Annualised realized volatilities
    scale = np.sqrt(252)
    df["HistVol20"] = df["LogReturn"].rolling(rv_window_20).std() * scale
    df["HistVol30"] = df["LogReturn"].rolling(rv_window_30).std() * scale  # rename

    # 4. IV‑Rank proxy on the 30‑day series (look‑back = 252 trading days)
    rolling_min = df["HistVol30"].rolling(252).min()
    rolling_max = df["HistVol30"].rolling(252).max()
    df["IVRankProxy"] = (df["HistVol30"] - rolling_min) / (rolling_max - rolling_min)

    # 5. 14‑day RSI
    df["RSI14"] = calc_rsi(df["Close"], window=14)

    # 6. Tidy up and save
    final_cols = ["Date", "Close",
                  "LogReturn", "HistVol20", "HistVol30",
                  "IVRankProxy", "RSI14"]
    final_df = df[final_cols].dropna()

    out_file = f"{ticker}_enriched_prices.csv"
    final_df.to_csv(out_file, index=False)
    print(f"Saved {out_file} with columns: {', '.join(final_cols)}")

# -----------------------------------------------------------------------
if __name__ == "__main__":
    fetch_and_save_data("NKE", "1990-01-01", "2024-12-31")
