# Proposal: Markup Arcade, the tour's home page in TypeScript

**Status:** proposed · **Part 11 of [metal-to-markup](../README.md)**, the finale

## Why JavaScript / TypeScript?
JavaScript is the only language every web browser runs, so anything interactive on the web uses it. TypeScript is JavaScript with types added, which catches mistakes before they reach users. Most professional web apps are now written in it. It's the "markup" end of the tour: the layer people actually see and touch.

## The project
The public showcase website for all of metal-to-markup:

- A landing page that walks down the stack, metal to markup, with a card for each of the 11 projects: what it is, a screenshot or GIF, and links to its repo
- A built-in, original **arcade mini-game** on an HTML canvas: a little character that runs "up the stack" from a circuit board to a web page, collecting language icons along the way
- Responsive, so it works on phone, laptop and TV

## The fun twist
Where possible, the site embeds *live* pieces of the other projects running in the browser: the Rust fractal compiled to WebAssembly, the SQL mystery playable through sql.js. The finale literally connects the whole tour.

## What it shows off
- TypeScript types and modules
- The DOM, canvas drawing and a game loop with `requestAnimationFrame`
- A modern build tool (Vite)
- Free hosting (GitHub Pages) once the repos go public

## Tools needed
- Node.js and npm (`sudo apt install nodejs npm` or nvm)

## Later ideas
- Global high-score table
- Dark/light theme
- A blog section for write-ups about each project

## Open questions before going public
- **Scope decision:** as proposed, this project doubles as the public portfolio site for the whole tour, plus a game. That makes a strong finale but it's a bigger build. The alternative is to keep it as just the arcade game and make a separate portfolio site later. Decide before starting.
