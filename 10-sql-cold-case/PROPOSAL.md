# Proposal: Cold Case, a SQL detective game

**Status:** proposed · **Part 10 of [metal-to-markup](../README.md)**

## Why SQL?
SQL is the language of data. Nearly every app you use, from banking to Instagram, keeps its information in a database you question with SQL. It's over 50 years old and still one of the most in-demand skills, because you describe *what* you want and the database works out *how* to get it.

## The project
An original whodunit set in a small fictional town. Something has been stolen from the town museum, and the only way to solve it is by querying the town's records in a SQLite database:

- `residents`, `vehicles`, `phone_calls`, `bank_transactions`, `cctv_sightings`, `interviews`, `museum_access_log`
- A `CASE_FILE.md` with the starting clue
- A `check_answer.sh` script that tells you if your suspect is right, without giving it away

## The fun twist: the clues teach SQL
The case is designed so each clue needs the next SQL skill: start with `SELECT` and `WHERE`, then `JOIN` two tables, then `GROUP BY` / `HAVING`, then a subquery, and finally a window function to crack the alibi. Solving the mystery *is* the SQL course.

## What it shows off
- Designing tables, keys and relationships (schema + diagram)
- Generating realistic fake data with a seed script
- Everything from basic queries to joins, aggregates, subqueries and window functions

## Tools needed
- SQLite (`sudo apt install sqlite3`)
- python3 (installed) for the data-generation script

## Later ideas
- Several difficulty levels or a sequel case
- A web version where you type queries in the browser (via sql.js, linking to project 11)

## Open questions before going public
- **Originality:** a well-known game, "SQL Murder Mystery" by Northwestern's Knight Lab, uses a similar idea. Cold Case is deliberately original: its own town, crime, characters, tables and clues, with no data, text or story copied from that game. Keep it that way so it's safe to showcase publicly. A short "inspired by the genre" credit in the README is a nice touch.
