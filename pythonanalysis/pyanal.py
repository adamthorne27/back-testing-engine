import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
import yfinance as yf

# === CONFIG ===
STRATEGY_FILE = "output/backtest_results.csv"  # your backtest CSV
DATE_COL = "Date"
EQUITY_COL = "TotalValue"
BENCHMARK_TICKER = "SPY"
RISK_FREE_RATE = 0.0  # as decimal
TRADING_DAYS = 252    # bars/year

# === METRICS FUNCTION ===
def compute_metrics(equity, freq_per_year=252, rf=0.0):
    equity = equity.dropna()
    returns = equity.pct_change().dropna()

    start_val, end_val = equity.iloc[0], equity.iloc[-1]
    years = (equity.index[-1] - equity.index[0]).days / 365.25
    cagr = (end_val / start_val) ** (1 / years) - 1

    vol = returns.std() * np.sqrt(freq_per_year)
    sharpe = (returns.mean() * freq_per_year - rf) / vol if vol != 0 else np.nan

    downside = returns[returns < 0].std() * np.sqrt(freq_per_year)
    sortino = (returns.mean() * freq_per_year - rf) / downside if downside != 0 else np.nan

    cummax = equity.cummax()
    max_dd = (equity / cummax - 1).min()
    calmar = (cagr - rf) / abs(max_dd) if max_dd < 0 else np.nan

    return {
        "Start Date": equity.index[0].date(),
        "End Date": equity.index[-1].date(),
        "Total Return": end_val / start_val - 1,
        "CAGR": cagr,
        "Volatility": vol,
        "Sharpe": sharpe,
        "Sortino": sortino,
        "Max Drawdown": max_dd,
        "Calmar": calmar
    }

# === PLOTTING FUNCTION ===
def plot_equity_and_drawdown(strategy_eq, bench_eq):
    plt.figure(figsize=(10,5))
    strategy_eq.plot(label="Strategy")
    bench_eq.plot(label="SPY")
    plt.title("Equity Curve (Dollar-for-Dollar)")
    plt.legend()
    plt.grid(True)
    plt.tight_layout()
    plt.savefig("equity_vs_spy.png", dpi=150)
    plt.show()

    # Drawdown plots
    def drawdown(eq):
        return eq / eq.cummax() - 1

    plt.figure(figsize=(10,5))
    drawdown(strategy_eq).plot(label="Strategy DD")
    drawdown(bench_eq).plot(label="SPY DD")
    plt.title("Drawdown")
    plt.legend()
    plt.grid(True)
    plt.tight_layout()
    plt.savefig("drawdown_vs_spy.png", dpi=150)
    plt.show()

# === MAIN ===
if __name__ == "__main__":
    # Load strategy
    strat_df = pd.read_csv(STRATEGY_FILE)
    strat_df[DATE_COL] = pd.to_datetime(strat_df[DATE_COL])
    strat_df = strat_df.sort_values(DATE_COL).set_index(DATE_COL)
    strategy_eq = strat_df[EQUITY_COL].astype(float)

    # Download benchmark
    start_date, end_date = strategy_eq.index[0], strategy_eq.index[-1]
    bench_data = yf.download(BENCHMARK_TICKER, start=start_date, end=end_date, auto_adjust=False)

    # Pick a single column as Series
    if "Adj Close" in bench_data.columns:
        bench_eq = bench_data["Adj Close"].squeeze()
    else:
        bench_eq = bench_data["Close"].squeeze()

    bench_eq = pd.Series(bench_eq, index=bench_data.index)

    # Align dates and scale benchmark to start with same $ as strategy
    both = pd.concat([
        strategy_eq.rename("Strategy"),
        bench_eq.rename("SPY")
    ], axis=1).dropna()

    strategy_eq = both["Strategy"]
    bench_eq = both["SPY"] * (strategy_eq.iloc[0] / both["SPY"].iloc[0])

    # Compute metrics
    strat_metrics = compute_metrics(strategy_eq, TRADING_DAYS, RISK_FREE_RATE)
    bench_metrics = compute_metrics(bench_eq, TRADING_DAYS, RISK_FREE_RATE)

    # Print metrics
    print("\n=== Performance Metrics ===")
    for name, m in [("Strategy", strat_metrics), ("SPY", bench_metrics)]:
        print(f"\n{name}: {m['Start Date']} → {m['End Date']}")
        print(f"  Total Return: {m['Total Return']*100:.2f}%")
        print(f"  CAGR: {m['CAGR']*100:.2f}%")
        print(f"  Volatility: {m['Volatility']*100:.2f}%")
        print(f"  Sharpe: {m['Sharpe']:.2f}")
        print(f"  Sortino: {m['Sortino']:.2f}")
        print(f"  Max Drawdown: {m['Max Drawdown']*100:.2f}%")
        print(f"  Calmar: {m['Calmar']:.2f}")

    # Plot equity & drawdown
    plot_equity_and_drawdown(strategy_eq, bench_eq)
