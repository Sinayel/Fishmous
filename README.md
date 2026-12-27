<!-- 🌊 Header -->
<p align="center">
  <img src="https://capsule-render.vercel.app/api?type=waving&color=0:0f2027,50:203a43,100:2c5364&height=220&section=header&text=🎣%20Fishmous&fontSize=70&fontColor=e0f7fa&animation=fadeIn&fontAlignY=38&desc=The%20pond%20where%20the%20fish%20are%20famous&descAlignY=58&descSize=20" alt="Fishmous" />
</p>

<p align="center">
  <img src="https://readme-typing-svg.demolab.com?font=Fira+Code&weight=600&size=20&duration=3000&pause=800&color=4FC3F7&center=true&vCenter=true&width=520&lines=Cast+your+line...;Wait+for+a+bite...;Hook+a+celebrity+%F0%9F%90%9F;Don't+let+it+get+avway!" alt="Typing animation" />
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Language-C-00599C?style=for-the-badge&logo=c&logoColor=white" alt="C" />
  <img src="https://img.shields.io/badge/Engine-raylib-1e88e5?style=for-the-badge&logo=raylib&logoColor=white" alt="raylib" />
  <img src="https://img.shields.io/badge/Build-Makefile-0277bd?style=for-the-badge&logo=gnu&logoColor=white" alt="Makefile" />
  <img src="https://img.shields.io/badge/Platform-Linux-01579b?style=for-the-badge&logo=linux&logoColor=white" alt="Linux" />
</p>

<p align="center">
  <img src="https://img.shields.io/badge/status-🐟%20work%20in%20progress-26c6da?style=flat-square" alt="Status" />
  <img src="https://img.shields.io/badge/roadmap-12%20%2F%2028%20caught-4dd0e1?style=flat-square" alt="Roadmap progress" />
  <img src="https://img.shields.io/github/last-commit/Sinayel/Fishmous?style=flat-square&color=0097a7&label=last%20cast" alt="Last commit" />
  <img src="https://img.shields.io/github/repo-size/Sinayel/Fishmous?style=flat-square&color=00838f&label=net%20weight" alt="Repo size" />
  <img src="https://img.shields.io/github/stars/Sinayel/Fishmous?style=flat-square&color=006064&label=⭐%20stars" alt="Stars" />
</p>

<p align="center">
  <b>Fishmous</b> is a 2D fishing game where the fish are <i>famous people</i>.<br/>
  Grab your rod, cast into the pond, and see which celebrity takes the bait.
</p>

<p align="center">
  <a href="#-how-to-play">How to play</a> •
  <a href="#-gameplay">Gameplay</a> •
  <a href="#-getting-started">Getting started</a> •
  <a href="#-progress">Progress</a> •
  <a href="#%EF%B8%8F-roadmap">Roadmap</a>
</p>

<p align="center">〰️〰️〰️〰️〰️ 🐟 〰️〰️〰️〰️〰️ 🐠 〰️〰️〰️〰️〰️ 🐡 〰️〰️〰️〰️〰️</p>

## 🎣 How to play

| Step | Action | What happens |
|:---:|---|---|
| 🚣 **0. Move** | **W A S D**, hold **Shift** to row faster | Paddle your little boat around the lake |
| 🪝 **1. Cast** | Hold **left click**, then release | A green → yellow → red bar fills up: the higher it goes, the further you throw. Only a long cast (red) can hook a fish |
| ⏳ **2. Wait** | Be patient… | The bobber floats for 5 seconds before a fish bites. Click again to reel in and cancel |
| 🐟 **3. Catch** | Hold / release **left click** | A bar appears with a hook inside: hold to move it up, release to let it drop. Keep it on the fish for 3 seconds before the fish's life runs out |
| 😌 **4. Rest** | — | After a catch (or an escape) you wait 3 seconds before the next cast |

## 🌊 Gameplay

<p align="center">
  <img src="img/screenshot.png" alt="Fishmous screenshot" width="90%" />
</p>

<table>
  <tr>
    <td align="center" width="50%">
      <img src="img/throwing_level.gif" alt="Level of throwing" /><br/>
      <sub><b>🪝 Casting</b> — walk to the dock, charge the bar and throw at one of 3 ranges</sub>
    </td>
    <td align="center" width="50%">
      <img src="img/catch.gif" alt="Catching fish" /><br/>
      <sub><b>🐟 Catching</b> — keep the box on the golden fish before it gets away</sub>
    </td>
  </tr>
</table>

## 🚀 Getting started

> [!NOTE]
> You need [raylib](https://www.raylib.com/) installed on your system (`-lraylib`).

```bash
git clone git@github.com:Sinayel/Fishmous.git
cd Fishmous
make
./Fishmous
```

| Command | Description |
|---|---|
| `make` | 🛠️ Build the game |
| `make clean` | 🧹 Remove object files |
| `make fclean` | 🗑️ Remove object files and the binary |
| `make re` | 🔁 Rebuild from scratch |

## 📊 Progress

<p align="center">
  <img src="https://img.shields.io/badge/progress-~35%25-26c6da?style=for-the-badge" alt="Progress" />
  <img src="https://img.shields.io/badge/remaining-~65%25-00838f?style=for-the-badge" alt="Remaining" />
  <img src="https://img.shields.io/badge/ETA-7--11%20days-01579b?style=for-the-badge" alt="ETA" />
</p>

<p align="center"><code>🎣 ███████░░░░░░░░░░░░░ ~35%</code></p>

> [!TIP]
> The roadmap says **12 / 28**: casting, the bite and the catching mini-game now work from start to finish, and the lake has its art and an animated water shader. What's left is the content: famous fish, water collision, more lakes and progression.

| Area | What's left | Progress | Estimate |
|---|---|:---:|:---:|
| 🪝 **Catching** | Done ✅ (balancing only) | `▓▓▓▓▓▓▓▓▓▓` | — |
| 🐠 **Fish** | Random bite delay, fish data, rarity-based picking | `▓▓░░░░░░░░` | 1–2 days |
| 🏞️ **Lakes** | Water collision, bait-in-water check, new lakes & unlocks | `▓░░░░░░░░░` | 2–3 days |
| 🎒 **Progression** | Inventory, shop & better rods, save / load | `░░░░░░░░░░` | ~3 days |
| ✨ **Polish** | Main menu, pause, sounds & music | `░░░░░░░░░░` | 1–2 days |
| 🎨 **Art** | Famous fish sprites, menus | `▓▓▓▓▓▓░░░░` | 1–2 days |

<sub>⏱️ Estimate based on ~4–6 h of work per day. Art and save/load are the biggest unknowns: keep them simple and the pond gets finished sooner.</sub>

## 🗺️ Roadmap

<details open>
<summary><b>🧍 Player</b> — 4 / 6</summary>

- [x] Move around the map (same speed in every direction, Shift to go faster)
- [x] Charge the throw with a progress bar
- [x] Throw the bait on release (more charge = further throw)
- [x] Player sprite: a fisherman in a little boat that gently rocks on the water
- [ ] Reel the bait back in (with an animation)
- [ ] Can't leave the water / walk on the shore

</details>

<details open>
<summary><b>🏞️ Lakes</b> — 0 / 4</summary>

- [ ] First lake, with water the player can't walk on
- [ ] Detect whether the bait lands in the water
- [ ] More lakes, each with its own fish
- [ ] Unlock new lakes by catching fish

</details>

<details open>
<summary><b>🐠 Fish</b> — 1 / 5</summary>

- [x] Wait before a bite (5 s after a long cast)
- [ ] Make the bite delay random
- [ ] Fish data: name, sprite, rarity, difficulty, price
- [ ] Pick a random fish based on lake and rarity
- [ ] Draw the famous fish

</details>

<details open>
<summary><b>🪝 Catching</b> — 5 / 5</summary>

- [x] Box that goes up on left click and drops on release
- [x] Fish that moves up and down the bar
- [x] Catch timer: goes down only while the fish is in the box
- [x] Win or lose the fish (the fish's life runs out = it gets away)
- [x] 3 second rest after each catch

</details>

<details open>
<summary><b>🎨 Art</b> — 2 / 3</summary>

- [x] Pixel-art lake background with an animated water shader
- [x] Textures for the fishing UI (throw bar, catch bar, fish, hook, bobber)
- [ ] Menus and HUD

</details>

<details open>
<summary><b>🎒 Progression</b> — 0 / 3</summary>

- [ ] Inventory and collection of caught fish
- [ ] Sell fish and buy better rods
- [ ] Save and load

</details>

<details open>
<summary><b>✨ Polish</b> — 0 / 2</summary>

- [ ] Main menu and pause
- [ ] Sounds and music

</details>

<p align="center">
  <br/>
  <b>Made in C with <a href="https://www.raylib.com/">raylib</a></b> 🐟
</p>

<!-- 🌊 Footer -->
<p align="center">
  <img src="https://capsule-render.vercel.app/api?type=waving&color=0:2c5364,50:203a43,100:0f2027&height=120&section=footer" alt="" />
</p>
