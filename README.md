<div align="center">

# cpp-runwick
### An endless platformer game created using C++20 and SDL3 🎮

<img src="assets/RunWick-1.0.0.webp" alt="RunWick-1.0.0 preview" width="800">

</div>

---

What is **RunWick**?🤔 : <br>
**RunWick** or **Run While I Can** is a pixel-art endless platformer where a knight just runs. Yes, exactly! He just runs… well, he also jumps!
A tired knight who runs to avoid enemies in his path, to reach somewhere! While flying eyes and goblins try to stop him. See [features](#features) to see what's been implemented!


<div align="center">
  <table>
    <tr>
      <th colspan="2">Quick access</th>
    </tr>
    <tr>
      <td><a href="#features">Features</a></td>
      <td><a href="#dependencies">Dependencies</a></td>
    </tr>
    <tr>
      <td><a href="#prerequisites">Prerequisites</a></td>
      <td><a href="#roadmap">Roadmap</a></td>
    </tr>
    <tr>
      <td><a href="#build">How to Build?</a></td>
      <td><a href="#limitations">Limitations</a></td>
    </tr>
    <tr>
      <td><a href="#play">How to Play?</a></td>
      <td><a href="#download">Download</a></td>
    </tr>
    <tr>
      <td colspan="2"><a href="#credits">Credits</a></td>
    </tr>
    <tr>
      <td colspan="2"><a href="#donation">Donation</a></td>
    </tr>
  </table>
</div>




---

<a id="features"></a>
## 🔸 Features

- Independent frame time (delta time), can be played on 60 or 500FPS+ with the same movement
- Randomized enemy type and location placement (flying enemies) with modern C++ randomizor(std::mt19937)
- Randomized enemy speed
- Different types of animation for player(jump, fall, run, idle)
- proper collision between player and enemies
- Lightweight and efficient, to run on low-end PCs (even without a dedicated GPU)
- Custom UI
- Configurable audio settings
- Game pause in UI
- Button animations (normal, hover, press)
> [!NOTE]
> See [Roadmap](#roadmap) that what are planned to be added in future!


<a id="prerequisites"></a>
## ⚙️ Prerequisites

<details>

  <summary> Click to expand
  
  Running ([Pre-built release](https://github.com/SalaxDev/cpp-runwick/releases/latest)) :
  > **Only Windows x64 release are available right now, for other(Linux, MacOS) it needs to be build from source, check out [build](#build)**
  
  </summary>

  <p>
  
  - **Windows**:
  
    - **Minimum**:
      + *OS: Windows 7 SP1 64 bit or higher*
      + *CPU: Intel Core i3 2100 2 core 4 thread or higher*
      + *GPU: GeForce 210/Intel HD Graphics 2000 or higher (optional, but recommended)*
      + *RAM: 2GB*
      + *Storage = 64MB free space*
      + *VRAM: 128MB or higher*
      + *Target: 720p@60FPS*

    - **Recommended**:
      + *OS: Windows 10 64 bit or higher*
      + *CPU: Intel Core i3 3210 2 core 4 thread or higher*
      + *GPU: GeForce 510/Intel HD Graphics 2500 or higher*
      + *RAM: 4GB*
      + *Storage = 64MB free space HDD*
      + *VRAM: 1GB or higher*
      + *Target: 1080p@120FPS*
  
  </p>
</details>

### Build Prerequisites :
### Libraries :
- [SDL3](https://github.com/libsdl-org/SDL) <br>
- [SDL3_ttf](https://github.com/libsdl-org/SDL_ttf) <br>
- [SDL3_image](https://github.com/libsdl-org/SDL_image) <br>
- [SDL3_mixer](https://github.com/libsdl-org/SDL_mixer) <br>
### Compiler :
- MSVC (VC 2019 or later) <br>
- GNU G++ (15 or later) <br>
- Clang++ (17 or later) <br>
### Others :
- C++20 or later <br>
- Cmake (3.19 or higher) <br>

<a id="build"></a>
## 🔨 Build

- **Instruction of how to build RunWick** :
  + Get the source :
    - `git clone https://github.com/SalaxDev/cpp-runwick.git`
    - `cd cpp-runwick`
  + Building :
    - `cmake -B build -S . -DCMAKE_BUILD_TYPE=Release`
    - `cmake --build build`
> Built binaries are located in `bin` directory after the build. <br>
> Let me know if you encounter any [issues](https://github.com/SalaxDev/cpp-runwick/issues/new/choose) about building it.

<a id="play"></a>
## 🎮 Play

- Installation :
  + Download the [pre-built game](#download) or [build it manually](#build)
  + Extract the Zip
  + Inside the folder, look for RUNWICK.exe and run it
  + Enjoy the game!

- Key combination :
  + <kbd>Esc</kbd>: Open UI
  + <kbd>Space</kbd>: Jump
  + <kbd>Enter</kbd>: Start/restart game

<a id="dependencies"></a>
## ⭕ Dependencies

RunWick relies on SDL3 libraries and SDL3 related libraries :
- [SDL3](https://github.com/libsdl-org/SDL) <br>
- [SDL3_ttf](https://github.com/libsdl-org/SDL_ttf) <br>
- [SDL3_image](https://github.com/libsdl-org/SDL_image) <br>
- [SDL3_mixer](https://github.com/libsdl-org/SDL_mixer) <br>

<a id="roadmap"></a>
## 🗺️ Roadmap

- What's planned to be added:
  + [x] Add music background with SDL3_mixer (done)
  + [x] Add jump & walk sound effects
  + [x] Add UI
  + [x] Add Credits & Settings section
  + [ ] Change background image to better images
  + [ ] Add FPS limit option & VSync in settings menu
  + [ ] Add score count of high score and previous score
  + [ ] Ability to attack enemies
  + [ ] Ability of falling faster when jumping for player
  + [ ] Death animation

Don't see the feature you want in the list? Check out [discussion](https://github.com/SalaxDev/cpp-runwick/discussions)!

<a id="limitations"></a>
## ♦️ Limitations

### Pre-built releases for other OS(Linux, MacOS) :
Unfortunately, there's no available release for **Linux** and **MacOS** yet.
Other users may consider [building](#build) it by themselves.

### Unsigned pre-built releases :
Releases are not **signed** and might be flagged by Anti-virus. If that happens, consider excluding the RunWick folder, or [build](#build) the program

### Some of the features may be experimental :
Features such :
- Audio fallback mode (if audio initialization fails) is experimental and untested.
- Software rendering (without GPU)
Might not work as expected. If that happens, let me know in [issues](https://github.com/SalaxDev/cpp-runwick/issues) and I'll fix it.

<a id="donation"></a>
## 💲 Donation

The game remains free and open-source. However, building it from scratch in a low-level language is complex and time-consuming, and donations help me continue developing it.

If you enjoy the game or would like to support the project, please consider making a donation. Thank you for your support! ❤️

USDT (TRC-20 / TRON Network): `TEmLa811z3k2jsjpPuxr3MnFoQsGg8kkbX`

<a id="credits"></a>
## ✨ Credits

- Fonts :
  + [KaushanScript-Regular](./data/fonts/KaushanScript-Regular.otf) - [License](./data/fonts/OFL_KaushanScript-Regular.txt)

- Sprites :
  + Player :
    - [Knight sprite](./data/character/knight) by [aamatniekss (itch.io)](https://aamatniekss.itch.io/fantasy-knight-free-pixelart-animated-character/devlog/301312/free-pack-fantasy-knight)
  + Enemy :
    - [Flying eye](./data/enemy/flying_eye/fly.png) by [LuizMelo (itch.io)](https://luizmelo.itch.io)
    - [Goblin](./data/enemy/goblin/Run.png) by [LuizMelo (itch.io)](https://luizmelo.itch.io/)

- Audio :
  + SFX :
    - [Player jump](data/audio/effects/jump/jump1.ogg) by [Kenney](https://kenney.nl)
  + Music :
    - [Pineapple Under The Sea](./data/audio/music/Pineapple%20Under%20The%20Sea.ogg) by [Cozy tunes](https://pizzadoggy.itch.io/cozy-tunes)
  

<a id="download"></a>
## 🌐 Download

You can access the latest version of game in [Releases](https://github.com/SalaxDev/cpp-runwick/releases/latest)
Consider [Support](#donation) me if you like the game!
> [!NOTE]
> Pre-built program might be flagged by anti-virus, check out [Limitations](#limitations)
