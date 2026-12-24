# Proposal: Coin Dash, a Godot game in C#

**Status:** proposed · **Part 6 of [metal-to-markup](../README.md)**

## Why C#?
C# is Microsoft's all-purpose language. It powers Windows apps and lots of business back ends (ASP.NET), and it's the scripting language of the two most popular indie game engines, **Unity** and **Godot**. If you want to make games without writing an engine yourself, C# is the usual answer.

## The project
A short 2D arcade game made in Godot with C# scripts. You're a little character dashing around an arena, grabbing coins before the timer runs out while dodging enemies that get faster each level.

- Keyboard or controller movement with a dash move
- Score, timer, levels, high score saved to disk
- Simple sound effects and screen shake for game feel

## The fun twist: game feel
The README includes "juice toggles": screen shake, particles, hit-pause and squash-and-stretch, each switchable on and off. Turn them all off and the game feels lifeless. Turn them on and it feels great. It's a lesson in how C# scripts give an engine its personality.

## What it shows off
- C# classes, properties, events/signals and async
- How a game engine and scripting language divide the work
- .NET, the same platform used for Windows and web apps

## Tools needed
- .NET SDK (`sudo apt install dotnet-sdk-8.0`)
- Godot 4, .NET edition (godotengine.org)

## Later ideas
- Export to Windows and web so friends can play
- Online leaderboard
- Level editor
