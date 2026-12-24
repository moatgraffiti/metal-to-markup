# Proposal: Desktop Butler, system automation in Bash

**Status:** proposed · **Part 8 of [metal-to-markup](../README.md)**

## Why Bash?
Bash is the glue of Linux and macOS. It's rarely the language you build an app in, but it's what holds systems together: install scripts, servers that set themselves up, cron jobs, CI pipelines. It's the language of "run these five programs in this order, every night."

## The project
`butler`, one script with a handful of helpful commands:

- `butler report`: a colourful system health card (CPU, memory, disk, battery, uptime, top processes)
- `butler tidy`: sorts `~/Downloads` into folders by file type, with a dry-run preview first
- `butler watch <process>`: warns with a desktop notification if a process uses too much CPU
- `butler morning`: a greeting with the date, weather and what changed overnight

## The fun twist: a personality
The butler speaks in a polite, slightly dramatic voice ("Your Downloads folder, sir, was a disgrace. I have filed 47 items."). It can also schedule itself with a systemd timer to tidy and report on its own.

## What it shows off
- Pipes and the classic text tools: `grep`, `awk`, `sed`, `sort`, `find`
- Functions, arguments, exit codes, `set -euo pipefail` safety
- Scheduling with systemd timers/cron
- Desktop notifications with `notify-send`

## Tools needed
- Nothing new: bash and the standard tools come with Linux
- `shellcheck` for linting (optional, `sudo apt install shellcheck`)

## Later ideas
- Tab completion for butler commands
- Weekly report emailed to yourself
- A Mac-compatible mode
