# Proposal: Couch Trivia, a Fire TV app in Kotlin

**Status:** proposed · **Part 7 of [metal-to-markup](../README.md)**

## Why Kotlin?
Kotlin is Google's preferred language for Android, and Android runs phones, tablets, cars and TVs, including Amazon Fire TV. It runs on the Java Virtual Machine, so it works with all existing Java code, but it's shorter and safer (no more NullPointerExceptions). It's also big on servers.

## The project
A party trivia game for the living room TV, played with the Fire TV remote.

- Big, readable TV interface built with Jetpack Compose for TV
- D-pad to pick answers, Select to lock in
- Categories, a countdown timer, streak bonuses
- Pass-the-remote multiplayer for 2 to 4 players with a scoreboard

## The fun twist: it really runs on your TV
We build an APK and install it on the Fire TV over ADB (Android's debugging tool), so it shows up next to Netflix. Make a change on the laptop, run one command, and see it on the big screen seconds later.

## What it shows off
- Kotlin: data classes, null safety, coroutines
- Android app structure: activities, view models, resources
- Designing for a 10-foot screen and a remote instead of touch
- Sideloading with adb

## Tools needed
- JDK 17 and Android SDK command-line tools (or Android Studio)
- Gradle (comes with the project)
- adb (installed) and the Fire TV on the same network

## Later ideas
- Phones join as buzzers over Wi-Fi
- Question packs downloaded from a small server (maybe the Go one)
- Custom question packs about your friends
