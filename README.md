# Fever Dream Dungeon

*A little horror dungeon that starts in 2D, until it suddenly doesn't.*

**[▶ Watch the gameplay showcase](https://youtu.be/kzQSdwzQxbw)**

**Fever Dream Dungeon** is a small game I made in **C++ with OpenGL** to get more comfortable with computer graphics and put what I learned in my university course into practice. I've wanted to make an endless dungeon game for a long time, where you explore rooms, collect keys, fight monsters, and keep finding your way through new doors.

The twist is that the game doesn't stay in one perspective. It starts as a simple **2D top-down dungeon**, but after a while the world can shift into a **3D first-person shooter**, and back again. It's still the same room, with the same enemies, doors, and key. Only the way you experience it changes.

## One dungeon, two perspectives

| 2D top-down | 3D first-person |
| :---: | :---: |
| <img src="docs/images/Screenshot%202026-12-24%20221539.png" alt="Finding the key in the 2D dungeon" width="440"> | <img src="docs/images/Screenshot%202026-12-24%20221354.png" alt="The same key and location in 3D" width="440"> |

Each room is generated with a different arrangement of doors and a randomly selected visual palette. You need to find and collect the key before you can open the exits and move on. There's no final room or ending to reach. The idea is simply to survive and see how far you can get.

The perspective changes automatically at unpredictable intervals once you've made it through the first few rooms. You don't get to choose when it happens, which makes even a familiar room feel a little different.

## Shooting, enemies, and getting hurt

There are enemies to avoid or fight in both dimensions. In 2D you move and shoot from above, while in 3D you can look around freely, aim down the sights of a pistol, and shoot from a first-person view. The same enemies are represented by animated sprites in 2D and camera-facing sprites in 3D.

| Fighting in 2D | Fighting in 3D |
| :---: | :---: |
| <img src="docs/images/Screenshot%202026-12-24%20223453.png" alt="An enemy encounter in the top-down view" width="440"> | <img src="docs/images/Screenshot%202026-12-24%20224027.png" alt="Shooting an enemy in first person" width="440"> |

Enemies can chase you and attack at close range. They have different attack animations, and getting hit briefly tints the screen red so you can actually tell when you've taken damage, even if you don't recognize the sound yet.

<p align="center">
  <img src="docs/images/Screenshot%202026-12-24%20224153.png" alt="The red screen effect when the player takes damage in 3D" width="800">
</p>

## The part I had the most fun with: switching dimensions

I didn't want the change from 2D to 3D to feel like pressing a button in a settings menu. The scene starts to distort, everything goes dark, and a strange red eye opens on the screen. Through its pupil, you can already see the other dimension. The pupil then grows until it fills the screen, and you find yourself playing from the new perspective.

| The world starts to distort | The eye reveals the other dimension |
| :---: | :---: |
| <img src="docs/images/Screenshot%202026-12-24%20223552.png" alt="Distortion during the dimension transition" width="440"> | <img src="docs/images/Screenshot%202026-12-24%20223719.png" alt="The red eye transition revealing the other perspective" width="440"> |

The effect is made with OpenGL shaders and **rendering to a texture**. Instead of drawing the next scene directly to the screen, I render it to a framebuffer and use a fullscreen shader to reveal it through the expanding pupil. There's also some distortion, timing, and sound to make the switch feel more unsettling.

If you only want to see one thing from this project, I'd recommend the **[gameplay video](https://youtu.be/kzQSdwzQxbw)**. The transition makes a lot more sense in motion than in screenshots.

## Why I made it

Computer Graphics has probably been the university course closest to what I like doing in my free time: making games. For the course project, I chose procedural terrain generation because I wanted to try something more ambitious. But that also meant I had to move past some of the basic rendering concepts pretty quickly just to get the larger project working.

I wanted another, smaller project where I could spend more time actually understanding those fundamentals. An endless dungeon felt like a good fit. I've liked that idea for years, and the basic gameplay loop was simple enough that I could focus on rendering rather than inventing a huge game.

We'd worked with 2D and 3D graphics separately in class, and I kept thinking it would be fun to put both into the same game. I'm sure other games have played with similar ideas, but I hadn't really come across one that did it this way. So I decided to try it.

The first version was just a little top-down dungeon. When I showed it to a few people, they thought it was a nice, simple game. Then I let them keep playing until the first dimension switch, and their reactions were easily my favorite part of the whole project.

This wasn't meant to be a big, polished commercial game. I made it fairly quickly, mainly to learn, experiment, and see how far I could take one mechanic I found interesting.

## A few technical details

This is a **C++20 / OpenGL 3.3 Core** project, without a game engine. Some of the things I worked with include:

- **GLFW** for the window and input, **GLEW** for OpenGL functions, and **GLM** for the 3D math.
- **Custom GLSL shaders** for 2D rendering, 3D lighting, darkness, damage feedback, and the dimension transition.
- **Procedural room generation**, including door placement, wall segments, keys, and different dungeon textures.
- **Sprite animations and simple enemy AI**, used in both perspectives.
- **First-person camera and shooting**, with aiming, recoil, muzzle flash, and bullet impacts.
- **Framebuffer-based post-processing** to draw the next dimension inside the eye during a transition.
- **miniaudio** for sound playback and **stb_image** for loading image assets.

It's a learning project, so the implementation is deliberately fairly straightforward in places.

## Building and running

The repository contains the Visual Studio project and the game resources. There is no separate downloadable release for this project.

1. Clone the repository and open **`Game.slnx`** in Visual Studio with C++ desktop development tools installed.
2. Restore the NuGet packages referenced by the project: **GLFW**, **GLEW**, and **GLM**.
3. Select **x64**, build the project, and run it.
4. Make sure the working directory is **`Game/`**, since the game loads its shaders and assets using relative paths such as `resources/tiles/`. In Visual Studio, the project's Debugging > Working Directory can be set to `$(ProjectDir)` if needed.

### Controls

| Action | Controls |
| --- | --- |
| Move | `W` `A` `S` `D` |
| Sprint | `Left Shift` |
| Shoot | `Left Mouse Button` |
| Collect the key | `E` |
| Look around (3D) | Mouse |
| Aim (3D) | `Right Mouse Button` |
| Exit the game | `Esc` |

Once you have the key, walk through one of the opened exit doors to enter the next room. The dimension switching happens automatically as you progress.

## Credits and third-party assets

I used and adapted a number of freely available graphics and sound effects while making the game. Thanks to their creators:

- **Player sprites:** [Top Down Shooter Character](https://chrisjulch.itch.io/top-down-shooter-pixel-art) by **ChrisJulch**.
- **Monster sprites:** [Dark Top Down Monster (Free)](https://zakdevv.itch.io/dark-top-down-monster) by **zak**.
- **Dungeon floor, wall, and door tiles:** [Tiny Top Down Pack](https://screamingbrainstudios.itch.io/tiny-top-down-pack) by **Screaming Brain Studios** (CC0).
- **Animated key:** [Free Rotating Key](https://frakassets.itch.io/free-rotating-key) by **Frakassets**, licensed under [Creative Commons Attribution 4.0 International (CC BY 4.0)](https://creativecommons.org/licenses/by/4.0/). Its animation frames were prepared and adapted for use in the game.
- **Pistol model:** [Low-Poly Glock Model](https://mextie.itch.io/low-poly-glock) by **mextie** (CC0).
- **Muzzle flash:** [Particle Pack](https://kenney.nl/assets/particle-pack) by **Kenney** (CC0).
- **Sound effects:** [Retro Horror SFX Pack](https://ognomo.itch.io/retro-horror-sfx-pack) by **ognomo** (CC0), [Stone Door](https://opengameart.org/content/stone-door) by **bonebrah** (CC0), and additional effects from [OpenGameArt](https://opengameart.org/).

Thanks for taking a look!
