# Big Little Bot 🤖

<img width="800" height="500" alt="BigLittleBotGIF" src="https://github.com/user-attachments/assets/b751e2fa-c6ae-4324-a99f-903a25b4cccc" />

## **ℹ️ Overview**

* **Big Little Bot** is a 3D puzzle-platformer *prototype* developed with Unreal Engine 5.8.4.
  
* Players control a robot who can switch between three sizes. To finish the prototype, they have to complete different puzzles and platforming sections using their size-changing ability and a special action unique to each size.

## ❗ **Development Objectives**

* **Big Little Bot** was developed over a *two-week period* as part of my application to the *Florida Interactive Entertainment Academy (FIEA)*.
  
* My main intention was to build various systems around the core mechanic of *changing size* and keep the design expandable. Throughout the development window, I prioritized system design, stability and game feel over visual polish. 

## 🚩 **How to Play?**

1. Download the latest build from "*Releases*" section and extract the ZIP.

2. Double-click "*FIEA_GamePrototype.exe*" to run the game. 

3. Use "*Escape*" or "*P*" keys to toggle Pause Menu, where the controls and buttons to quit and restart are located.

## 🔌 **Technical Details**

* The core systems are fully written in *C++* with tuning variables and visual details being editable from editor.

* Most visual and auditory details are implemented via Blueprints (such as Animation Blueprints, Niagara Systems, Sound Cues etc.) for being non-programmer friendly.

* Source code follows Unreal Engine 5's standard "*Component-Based Architecture (CBA)*" practice with responsibilities shared as the following:

    * **GP_SizeComponent**: Size states and transitions between sizes.
    * **GP_SpecialActionComponent**: Double jumping, gliding and ground slamming.
    * **GP_PickupComponent**: Picking up, carrying and dropping the Resizable Cube.  

* Currently, it is playable on *64-bit Windows* systems and requires *DirectX 12*.

## ⚠️ **AI Disclosure**

* *Claude Code (Opus 5.5)* and *Unreal Engine 5's MCP (Model Context Protocol)* was used in this project.

### AI-Assisted Visual Development

* As a tech-heavy developer, I used *Claude Code* to handle certain visual aspects of the project. Considering the task's time limit, this allowed me to dedicate more time to spend on my area of expertise: coding and technical implementation.

* Through Unreal Engine's MCP, Claude Code accessed the editor and worked on the following visual details:

    * VFX → Niagara Systems
    * Animation Sequences (excluding Animation Blueprints and Anim Notifies)
    * Pause Menu UI → Styling, Visual Polish
    * Environment Design → Initial Dressing

 ### Coding & Technical Implementation
 
* All code in the project, including Blueprints, are hand-written to demonstrate my technical level accurately.
  
* *Claude Code* was exclusively used for code review to spot potential silent bugs but did not generate/modify any project code.

### Game Design

* All game design decisions, level design, tuning and playtesting were entirely done by me. 

## 🔑 **Credits (Third-Party Assets)**

* The assets below are used in this project to enhance the quality of the final product.
  
* *Many thanks to all names listed for sharing their work for free and helping out the community!*

### 🎨 ART

* **Animated Mech Pack** by *Quaternius* - CC0 → Player Character Assets
* **Ultimate Stylized Nature** by *Quaternius* - CC0 → Environment Props
* **KHMenu** font by *Televo* - DaFont, 100% Free → Pause Menu Font

### 🎼 MUSIC (SOUNDTRACK)

* **Forest Walk** by *Alexander Nakarada* → Game Soundtrack
    * https://creatorchords.com
    * Music promoted by https://www.chosic.com/free-music/all/
    * Attribution 4.0 International (CC BY 4.0): https://creativecommons.org/licenses/by/4.0/

### 🎶 SOUNDS (SFX)

All SFX under this title are from *Pixabay* and under "*Pixabay Content License*". 

* **St3 - Footstep sfx** by *Yarzur_ofc* → Footsteps
* **Simple Whoosh** by *DRAGON-STUDIO* → Jump
* **Whoosh Effect** by *DRAGON-STUDIO* → Double Jump
* **Door Slam** by *DRAGON-STUDIO* → Ground Slam 
* **big robot footstep 014** by *AudioPapkin* → Shrink
* **big robot footstep 016** by *AudioPapkin* → Grow
* **rubble crash** by *FreeEverythingxx* → Breaking Surface (with Ground Slam)
* **Wind Blowing** by *SoundReality* → Air Whirl
* **Metallic creak** by *freesound_community* → Glide
* **UI Error Pop** by *SoundShelfStudio* → Failure Feedback
