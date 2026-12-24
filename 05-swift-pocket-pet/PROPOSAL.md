# Proposal: Pocket Pet, a virtual pet in Swift

**Status:** proposed · **Part 5 of [metal-to-markup](../README.md)**

## Why Swift?
Swift is Apple's language for iPhone, iPad, Mac, Apple Watch and Vision Pro apps. Macs and iPhones are a huge share of devices in the US, so Swift is the way into that world. It's modern and safe (optionals, strong types) and reads almost like a scripting language.

## The project
A digital pet you have to keep alive. Feed it, play with it, put it to bed. Its hunger, happiness and energy drop in real time, even while the app is closed.

The project has two layers, a pattern real Apple apps use:
1. **PetCore**: a Swift package with all the pet logic (stats, moods, aging, saving). It builds and runs on Linux.
2. **Faces**: a colourful terminal version that runs here, plus a **SwiftUI** app for Mac/iPhone using the same core, ready to build on a Mac.

## The fun twist
The pet keeps living while you're away. Come back after a day and it might be starving, asleep, or grumpy that you left. Its mood shows as animated ASCII art in the terminal and as a cute SwiftUI face on Apple devices.

## What it shows off
- Swift Package Manager
- Structs, enums with associated values, optionals, protocols
- Sharing one codebase between a command-line tool and a SwiftUI app
- Unit tests with XCTest

## Tools needed
- Swift toolchain for Linux (swift.org/install)
- Optional: a Mac with Xcode for the SwiftUI app

## Later ideas
- iPhone Home Screen widget showing your pet's mood
- Notifications when it's hungry
- Evolution stages
