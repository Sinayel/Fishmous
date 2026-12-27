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
  <img src="https://img.shields.io/badge/roadmap-17%20%2F%2030%20caught-4dd0e1?style=flat-square" alt="Roadmap progress" />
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
| 🚣 **0. Move** | **W A S D**, hold **Shift** to row faster | Paddle your little boat around the lake. It turns toward where it goes, stays on the water, slides along the shore and can dock at the pier |
| 🪝 **1. Cast** | Hold **left click** or **Space**, then release | A green → yellow → red bar goes up and down while you hold: release at the right moment. The higher the bar, the further the bobber flies in front of the boat. A quick tap doesn't throw |
| ⏳ **2. Wait** | Be patient… | If the bobber lands in the fishing zone, a fish bites after a random delay: 1–3 s for a short cast, up to 3–8 s for a long one. Click again to reel in and cancel |
| 🐟 **3. Catch** | Hold / release **left click** or **Space** | A bar appears with a hook inside: hold to move it up, release to let it drop. Keep it on the fish for 3 seconds before the fish's life runs out. Far casts give faster, harder fish |
| 😌 **4. Rest** | — | After a catch (or an escape) you wait 1 second before the next cast |

## 🌊 Gameplay

<p align="center">
  <img src="img/screenshot.png" alt="Fishmous screenshot" width="90%" />
</p>

<table>
  <tr>
    <td align="center" width="50%">
      <img src="img/throwing_level.gif" alt="Level of throwing" /><br/>
      <sub><b>🪝 Casting</b> — row around (the boat turns with you), time the up-and-down bar and cast into the fishing zone</sub>
    </td>
    <td align="center" width="50%">
      <img src="img/catch.gif" alt="Catching fish" /><br/>
      <sub><b>🐟 Catching</b> — a fish bites: keep the hook on it for 3 seconds before it gets away</sub>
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
  <img src="https://img.shields.io/badge/progress-~45%25-26c6da?style=for-the-badge" alt="Progress" />
  <img src="https://img.shields.io/badge/remaining-~55%25-00838f?style=for-the-badge" alt="Remaining" />
  <img src="https://img.shields.io/badge/ETA-6--9%20days-01579b?style=for-the-badge" alt="ETA" />
</p>

<p align="center"><code>🎣 █████████░░░░░░░░░░░ ~45%</code></p>

> [!TIP]
> The roadmap says **17 / 30**: the boat now stays on the water, turns and throws in the direction it faces, the cast bar has a timing challenge and far casts give harder fish. What's left is the content: famous fish, a real "bait in the water" check, more lakes and progression.

| Area | What's left | Progress | Estimate |
|---|---|:---:|:---:|
| 🪝 **Catching** | Done ✅ (balancing only) | `▓▓▓▓▓▓▓▓▓▓` | — |
| 🐠 **Fish** | Fish data, rarity-based picking, famous fish sprites | `▓▓▓▓░░░░░░` | 1–2 days |
| 🏞️ **Lakes** | Real bait-in-water check, new lakes & unlocks | `▓▓▓░░░░░░░` | 2 days |
| 🎒 **Progression** | Inventory, shop & better rods, save / load | `░░░░░░░░░░` | ~3 days |
| ✨ **Polish** | Main menu, pause, sounds & music | `░░░░░░░░░░` | 1–2 days |
| 🎨 **Art** | Famous fish sprites, menus | `▓▓▓▓▓▓░░░░` | 1–2 days |

<sub>⏱️ Estimate based on ~4–6 h of work per day. Art and save/load are the biggest unknowns: keep them simple and the pond gets finished sooner.</sub>

## 🗺️ Roadmap

<details open>
<summary><b>🧍 Player</b> — 6 / 7</summary>

- [x] Move around the map (same speed in every direction, Shift to go faster)
- [x] Charge the throw with a bar that goes up and down (left click or Space)
- [x] Throw the bait on release in front of the boat (more charge = further throw)
- [x] Player sprite: a fisherman in a little boat that gently rocks on the water
- [x] The boat turns toward the direction it moves
- [x] Can't leave the water: the boat slides along the shore and can dock at the pier
- [ ] Reel the bait back in (with an animation)

</details>

<details open>
<summary><b>🏞️ Lakes</b> — 1 / 4</summary>

- [x] First lake, with a collision mask so the boat stays on the water
- [ ] Detect whether the bait lands in the water (only a test fishing zone for now)
- [ ] More lakes, each with its own fish
- [ ] Unlock new lakes by catching fish

</details>

<details open>
<summary><b>🐠 Fish</b> — 2 / 5</summary>

- [x] Wait before a bite, only if the bobber lands in the fishing zone
- [x] Random bite delay, longer for far casts
- [ ] Fish data: name, sprite, rarity, difficulty, price
- [ ] Pick a random fish based on lake and rarity
- [ ] Draw the famous fish

</details>

<details open>
<summary><b>🪝 Catching</b> — 6 / 6</summary>

- [x] Box that goes up on left click and drops on release
- [x] Fish that moves up and down the bar
- [x] Catch timer: goes down only while the fish is in the box
- [x] Win or lose the fish (the fish's life runs out = it gets away)
- [x] Fish difficulty depends on the cast range (far = faster fish)
- [x] Short rest after each catch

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
