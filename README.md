# Fishmous (working branch)

Fishmous is a 2D fishing game where the fish are famous people.

## How to play

1. **Cast:** hold left click to charge your throw, then release to send your bait into the pond.
2. **Wait:** give the fish some time to bite.
3. **Catch:** once something bites, a progress bar appears with a box inside. Hold left click to move the box up, release to let it drop, and keep it on target to land your catch.

## Images

![Level of throwing](img/throwing_level.gif)
\
*(it throw on 3different type of random range)*

![Catching fish](img/catch.gif)
\
*(You have to stay 5sec in the yellow box)*

## Roadmap

### Player
- [x] Move around the map
- [x] Charge the throw with a progress bar
- [X] Throw the bait on release (more charge = further throw)
- [ ] Reel the bait back in
- [ ] Player sprite and animations

### Lakes
- [ ] First lake, with water the player can't walk on
- [ ] Detect whether the bait lands in the water
- [ ] More lakes, each with its own fish
- [ ] Unlock new lakes by catching fish

### Fish
- [ ] Random wait before a bite
- [ ] Fish data: name, sprite, rarity, difficulty, price
- [ ] Pick a random fish based on lake and rarity
- [ ] Draw the famous fish

### Catching
- [X] Box that goes up on left click and drops on release
- [X] Fish that moves up and down the bar
- [ ] Catch meter: fills when the fish is in the box, drains when it isn't
- [ ] Win or lose the fish

### Progression
- [ ] Inventory and collection of caught fish
- [ ] Sell fish and buy better rods
- [ ] Save and load

### Polish
- [ ] Main menu and pause
- [ ] Sounds and music

Made in C with raylib.