# Proposal: Game Sales Detective, data analysis in Python

**Status:** proposed · **Part 9 of [metal-to-markup](../README.md)**

## Why Python?
Python is the most popular language in the world for data analysis, science, machine learning and quick automation. Its strength is less the language itself than its libraries: pandas for tables, matplotlib for charts, Jupyter for notebooks. Ideas go from question to answer fast.

## The project
Load a dataset of decades of video game sales and answer fun questions with charts:

- Which console generation sold the most games?
- Which genres rose and fell over time? (The rise of shooters, the fall of platformers?)
- Does a game's critic score actually predict its sales?
- Who are the most successful publishers, and in which regions?

Each question becomes a chapter in a Jupyter notebook: code, chart and a short written conclusion.

## The fun twist: "case files"
Each question is framed as a detective case ("The Case of the Vanishing Platformer"). The finished notebook also exports as a nice HTML report for the portfolio.

## What it shows off
- pandas: loading, cleaning, grouping and joining data
- matplotlib/seaborn charts
- Jupyter notebooks for telling a story with data
- Virtual environments and `requirements.txt`

## Tools needed
- python3 (installed), plus `pip install pandas matplotlib seaborn jupyter` in a venv
- A public game sales dataset (e.g. the widely used VGChartz-based CSV on Kaggle); check its license before publishing

## Later ideas
- A simple model predicting sales from genre, platform and score
- An interactive dashboard with Streamlit
- Add the THAW / Tony Hawk series as a special case file

## Open questions before going public
- **Dataset license:** the project depends on a public game-sales dataset (e.g. the VGChartz-based CSV on Kaggle). Before this repo goes public, check the dataset's license and terms. If redistribution isn't allowed, don't commit the CSV: add a download script and link to the source instead, and credit the source in the README either way.
