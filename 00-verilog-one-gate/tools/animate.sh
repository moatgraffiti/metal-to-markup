#!/usr/bin/env bash
# Replays the light show slowly: pauses after each "t=" frame line.
delay=${DELAY:-0.35}
while IFS= read -r line; do
    printf '%s\n' "$line"
    if [[ $line == *"t="* ]]; then sleep "$delay"; fi
done
