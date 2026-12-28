# JAEnhanced

### [Visit the JKHub Page to download](https://jkhub.org/files/file/2550-jedi-academy-enhanced)

NOTE: If you don't already have it and you're on Windows, you'll need the [Visual C++ 2015 redistributable](https://www.microsoft.com/en-gb/download/details.aspx?id=48145).

**Jedi Academy: Enhanced** is a mod for Jedi Academy Single Player which adds RGB sabers, saber customization, holstering, new force powers, some extra character customization options using "head swapping" and optionally allows you to use AJL's SFX Sabers, and many more. Full feature list below.

It's based on OpenJK (so the code is released under the GPL and available at <https://github.com/redsaurus/OpenJK/tree/custom>) and a slightly modified version (for SP) of AJL's SFX Saber code. It also uses Open Jedi Project code for TrueView.

**Features and Commands**

-   **All OpenJK features and fixes**.
-   **RGB Sabers -** These can be set in the menus or by setting the sabercolor to a hex code in the console - for example "**sabercolor 1 xff0000**" will set the first lightsaber blade to be red. It is possible to set the sabercolors of NPCs by setting their sabercolor to a hex code in the .npc file. If you want to set one sabercolor for base and one for this mod, you can set the sabercolor of the NPC or lightsaber to the base value, and sabercolorRGB to the RGB value for this mod. Higher blade numbers are set with saberColorRGB2, saber2ColorRGB3, etc.
-   **SFX Sabers -** SFX Sabers can be enabled in the console by setting cg_SFXSabers to 1. This is on by default, allows for more vibrant and high quality saber blades.
-   **Ignition Flare -** A lightsaber ignition flare can be enabled in the console by setting **cg_ignitionFlare** to 1. A custom ignition flare can be specified for a lightsaber with "ignitionFlare <shader>" in the .sab file.
-   **Ignition twirl animation disable -** If that little twirl of the saber that you do in SP when activating it bothered you, you can now disable it to be more like MP with **g_noIgniteTwirl 1**. This also skips the twirl when switching to the saber from another weapon.
-   **Disable idle animations** - Use the command **g_UseIdleAnims 0** to disable them. Very helpful when taking screenshots.
-   **Saber Holsters -** Lightsabers are now holstered on the belt when not in use. Hilts go on the left hip by default (dual sabers go one on each hip), and hang from the belt by their top end based on the hilt's size. A *holsterorigin tag can be added to a hilt for exact placement on the hips. Adding "holsterPlace <none/lhip/rhip/back/lback/rback>" in the .sab file specifies where a hilt will be holstered ("hips" still works as the old name for rhip; lback and rback hang the hilt diagonally across the back, over the left or right shoulder). The Holster Position option (g_saberHolster) overrides this for everyone: 0 = saber default, 1 = off, 2 = left hip, 3 = right hip, 4 = back over the left shoulder, 5 = back over the right shoulder.
-   **Headswapping -** Several new heads are available for the human male and human female species. You can add your own heads - see the .headswap files in the sp_custom.pk3 for examples. NPCs can have heads set using the playerHeadModel and customHeadSkin commands in their .npc file.
-   **RGB Character Colors -** Adds an RGB slider option to all player species.
-   **Better Entity Spawning -** The /spawn command now supports entity keys, e.g. "**spawn fx_runner fxFile the/file**".
-   **.eent files -** Maps now load entities from mapentities/mapname.eent in addition to loading them from the .bsp file.
-   **MP Movement** - Not identical to MP but close. Allows for bunny hopping and less "slide" effect when moving. **g_bunnyhopping 1**. Also in the menu.
-   **Extra Player Tints -** (Unused) Playermodels are able to have multiple tints. If you enter "newPlayerTint 0 R G B", any shader stages for the player with "rgbGen lightingDiffuseEntity 0" will be tinted to this color rather than the usual.
-   **Ghoul2 view models** First person view weapon models are now allowed to use .glm models using eezstreet's code.
-   **Detachable E-Web** The player can detach an E-Web from its mount by pressing the Use Force button whilst using it. While the E-Web is equipped, the player moves more slowly.
-   **More usable weapons** The tusken rifle and noghri stick are fully usable by the player. The DC-15A clone rifle (made by Pahricida), DC-15S clone blaster (Made by AshuraDX) and E-5 droid blaster (made by KhorneSyrup) have also been added. Only given via cheats right now.
    -   give weapon_tusken_rifle
    -   give weapon_noghri_stick
    -   give weapon_e5
    -   give weapon_dc15s
    -   give weapon_dc15a
-   **Saber throw is now a force power -** This was to be compatible with the katarn saber style (listed below) - this was restored to alt attack to work with all styles like before.
-   **New force powers -** Force Insanity, Destruction, Repulse and Stasis have been added. Force Repulse is gained automatically during the SP campaign. Bind the keys in the Controls menu. NPCs can use Destruction and Stasis. For faster force regeneration, **g_forceRegenTime** has been brought over from MP.
-   **First person lightsaber with TrueView -** As seen in Open Jedi Project and all the other mods that used it, TrueView shows the player model in first person view. You can turn it on for guns with **cg_trueguns** and turn it on for sabers with **cg_fpls** or through the menu. Change FOV with **cg_trueFOV** (default 110). Recommend set to 120 if using first person lightsaber.
-   **Radar -** The radar system from Siege in MP now works in SP. Giving NPCs and misc_radar_icon entities the icon key will set a custom icon. A 2D minimap is also loaded from minimaps/mapname.mmap.
-   **AI workshop -** Created by eezstreet to give more control over NPC AI. [See full thread here](https://jkhub.org/forums/topic/10194-ai-workshop/).
-   **Switch pistols -** Toggle between DL-44 and Bryar if added to inventory with pistol bind (+weapon_2)
-   **Saber ignition speed** - cg_ignitionSpeed scales saber ignition speed
-   **Click-drag to rotate player model in customization screen - **To help with seeing your character more easily instead of waiting on it to rotate around again.
-   **MP-style saber hilt list -** Lists lightsabers in the menu without the need for adding menu listings
-   **rend2 renderer (optional) -** An alternative renderer with HDR, PBR materials, SMAA, sun shadows, volumetric fog and more. Select it in Setup > Video > Renderer, or with **cl_renderer rdcustomsp-rend2** and a restart (**cl_renderer rdcustomsp-vanilla** goes back to the default renderer). RGB sabers, custom saber skins, headswaps and **r_ratioFix** work with it.
-   **EAX on every platform -** OpenAL Soft with EAX is included on Windows, macOS and Linux, with a portable EAX Manager that reads the stock .eal environment files. Turn it on with the EAX option in the sound menu or **s_UseOpenAL 1**, then restart.
-   **External EAX Manager -** **s_externalEaxMan 1** and a sound restart uses a separate EAX Manager library from the game folder instead of the built-in one: EaxMan.dll (32-bit Windows), EaxMan64.dll (64-bit Windows), EaxMan.dylib (macOS) or EaxMan.so (Linux). It falls back to the built-in one if the library is missing.
-   **EAX diffraction -** In maps whose .eal file has diffraction boxes, sounds behind them bend around the nearest edge, which usually makes them less muffled. **s_eaxNearEdge 0** goes back to the far edge. Only works with the built-in EAX Manager.
-   **Mute when unfocused -** **snd_mute_losefocus** (on by default) mutes the game when you alt-tab or minimise.
-   **Realistic dismemberment -** **g_dismemberRealistic 1** makes saber kills cut where the saber hit, without the damage changes of g_saberMoreRealistic 2. **2** also cuts corpses where they're hit. With it on, **g_dismemberProbabilities** is the percent chance per kill (0 or 100 = always). The Dismemberment presets in the menu use it.
-   **Difficulty -** **g_spskill** is limited to 0-2, because 3 removed enemies and breakables from levels. Jedi Master is Jedi Knight with half health, as in the stock game, and has its own toggle in the setup menu.
-   **Widescreen FOV -** **cg_fovAspectAdjust** is on by default, so the field of view isn't cut off at the top and bottom on widescreen displays.
-   **Menu cursor speed -** The menu cursor moves at the same speed as the desktop cursor at any resolution. **cl_mouseAspectScaling 0** restores the old speed.
-   **English fallback for translations -** With the game in another language, text that hasn't been translated shows in English instead of being blank.
-   **Dynamic glow scale -** With **r_DynamicGlowWidth 0** or **r_DynamicGlowHeight 0**, the glow buffer is **r_DynamicGlowScale** (default 0.25) times the screen size, for sharper glow at high resolutions. Vanilla renderer only.
-   **r_mode -2 is now default -** sets the game to the monitor's native resolution at launch. Change back to r_mode -1 to use windowed mode.
-   **Widescreen HUD fix -** Fixes the HUD to support widescreen resolutions without stretching the HUD elements, default to on. **r_ratioFix**.
-   **Removed black bars in cutscenes -** this helps with widescreen resolutions not cutting off half of the scene.
-   **Multiple menu mods -** Menus listed in every copy of ui/ingame.txt and ui/menus.txt are loaded, so menu mods no longer overwrite each other's lists. Set **ui_mergeMenuLists 0** to only read the highest priority list like before; applies the next time menus load (next map, or restart for the main menu).

**Optional features (separate PK3's):**

-   **Improved jedi_hm -** DT's very nice improved Human Male jedi is included with Jedi Robe options with RGB tinting features.
-   **Build Your Own Lightsaber** - Now lightsabers can be customized like the player species. Example customizable hilts are included thanks to AshuraDX and Plasma.

**Unfinished features, only use if testing:**

-   **Katarn saber style -** A gun / saber stance. No animations yet, but you play around with it (with cheats enabled) by doing "**give weapon_bryar_pistol**" and then "**setsaberstyle katarn**" in the console.
-   **Z-6 rotary cannon -** Added slot for this weapon, but it has no model yet. **give weapon_z6**

**Known bugs:**

-   The ingame saber menu won't let you switch from dual sabers to single saber. Workaround is to use /saber kyle (or any single saber) and then use the menu to choose one.
-   g_forceRegenTime doesn't go less than the default value
-   Player RGB tints can't be removed in the menu

**Potential future features:**

-   Health regeneration
-   Add new weapons like sabers, fitting them to existing classes - like add a new model but it functions just like a blaster pistol with a unique sound and effect color, like sabers do. Instead of .sab files we could have .weap or files or something similar. As opposed to how it is now where you have to code in new weapons directly.
-   Adding to the above bullet point, SFX sabers translated into blaster effects with RGB and everything
-   Headswap, but for all parts, so you can use the pants of one model, the torso of another, and the head of another


## Based on OpenJK

OpenJK is a community effort to maintain and improve the game and engine powering Jedi Academy and Jedi Outcast, while maintaining _full backwards compatibility_ with the existing games and mods.  
This project does not intend to add major features, rebalance, or otherwise modify core gameplay.

Our aims are to:

- Improve the stability of the engine by fixing bugs and improving performance.
- Support more hardware (x86_64, Arm, Apple Silicon) and software platforms (Linux, macOS)
- Provide a clean base from which new code modifications can be made.

[![discord](https://img.shields.io/badge/discord-join-7289DA.svg?logo=discord&longCache=true&style=flat)](https://discord.gg/dPNCfeQ)
[![forum](https://img.shields.io/badge/forum-JKHub.org%20OpenJK-brightgreen.svg)](https://jkhub.org/forums/forum/49-openjk/)

[![build](https://github.com/JACoders/OpenJK/actions/workflows/build.yml/badge.svg?branch=master)](https://github.com/JACoders/OpenJK/actions/workflows/build.yml?query=branch%3Amaster)
[![coverity](https://scan.coverity.com/projects/1153/badge.svg)](https://scan.coverity.com/projects/1153)

## Supported Games

| Game | Single Player | Multi Player |
| - | - | - |
| Jedi Academy | ✅ Stable | ✅ Stable |
| Jedi Outcast | 😧 Works, needs attention | 🙅 Not supported - consider [JK2MV](https://jk2mv.org) |

Please direct support queries, discussions and feature requests to the JKHub sub-forum or Discord linked above.

## License

OpenJK is licensed under GPLv2 as free software. You are free to use, modify and redistribute OpenJK following the terms in [LICENSE.txt](https://github.com/JACoders/OpenJK/blob/master/LICENSE.txt)

## For players

To install OpenJK, you will first need Jedi Academy installed. If you don't already own the game you can buy it from online stores such as [Steam](https://store.steampowered.com/app/6020/), [Amazon](https://www.amazon.com/Star-Wars-Jedi-Knight-Academy-Pc/dp/B0000A2MCN) or [GOG](https://www.gog.com/game/star_wars_jedi_knight_jedi_academy).

Download the [latest build](https://github.com/JACoders/OpenJK/releases/tag/latest) ([alt link](https://builds.openjk.org)) for your operating system.

Installing and running OpenJK:

[Follow this guide for installing JAEnhanced, OpenJK, TaystJK, EternalJK, or other similar clients](https://jkhub.org/tutorials/errors-problems/installing-openjk-or-other-clients-on-windows-mac-or-linux-r83/)

## For Developers

### Building OpenJK

- [Compilation guide](https://github.com/JACoders/OpenJK/wiki/Compilation-guide)
- [Debugging guide](https://github.com/JACoders/OpenJK/wiki/Debugging)

### Contributing to OpenJK

- [Fork](https://github.com/JACoders/OpenJK/fork) the project on GitHub
- Create a new branch and make your changes
- Send a [pull request](https://help.github.com/articles/creating-a-pull-request) to upstream (JACoders/OpenJK)

### Using OpenJK as a base for a new mod

- [Fork](https://github.com/JACoders/OpenJK/fork) the project on GitHub
- Change the JK_VERSION define in codemp/qcommon/game_version.h from "OpenJK" to your project name
- If you make a nice change, please consider back-porting to upstream via pull request as described above. This is so everyone benefits without having to reinvent the wheel for every project.

## Maintainers (full list: [@JACoders](https://github.com/orgs/JACoders/people))

Leads:

- [Ensiform](https://github.com/ensiform)
- [razor](https://github.com/Razish)
- [Xycaleth](https://github.com/xycaleth)

## Significant contributors ([full list](https://github.com/JACoders/OpenJK/graphs/contributors))

- [bibendovsky](https://github.com/bibendovsky) (save games, platform support)
- [BobaFett](https://github.com/Lrns123)
- [BSzili](https://github.com/BSzili) (JK2, platform support)
- [Cat](https://github.com/deepy) (infra)
- [Didz](https://github.com/dionrhys)
- [eezstreet](https://github.com/eezstreet)
- exidl (SDL2, platform support)
- [ImperatorPrime](https://github.com/ImperatorPrime) (JK2)
- [mrwonko](https://github.com/mrwonko)
- [redsaurus](https://github.com/redsaurus)
- [Scooper](https://github.com/xScooper)
- [Sil](https://github.com/TheSil)
- [smcv](https://github.com/smcv) (debian packaging)
- [Tristamus](https://tristamus.com>) (icon)
