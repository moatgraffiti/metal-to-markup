# Proposal: Gopher Chat, a LAN chat server in Go

**Status:** proposed · **Part 4 of [metal-to-markup](../README.md)**

## Why Go?
Google built Go to write network servers that juggle thousands of connections at once. It makes concurrency easy with **goroutines** (very cheap threads) and **channels** (safe pipes between them). Docker, Kubernetes and much of the cloud are written in Go.

## The project
A chat server you run on your computer. Friends on the same Wi-Fi join from their own terminal (`nc your-ip 9000`) or a browser page the server hosts.

- Pick a nickname, chat in a shared room
- Commands: `/nick`, `/who`, `/me`, `/msg <user>` for private messages
- Join/leave announcements, coloured names

## The fun twist: the bot swarm
`go run . swarm 5000` launches 5,000 fake chatters that all talk at once. A `/stats` command shows the live goroutine count, messages per second and memory use. Watching one laptop handle thousands of simultaneous users is the clearest demo of what Go is for.

## What it shows off
- One goroutine per client
- Channels to broadcast messages without locks
- Go's standard library: `net`, `net/http`, WebSockets
- A single static binary that runs anywhere

## Tools needed
- Go (`sudo apt install golang` or go.dev/dl)

## Later ideas
- Multiple rooms
- Chat history saved to disk
- Deploy it to a cheap cloud server so friends can join from anywhere
