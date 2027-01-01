# 1.0.0-beta.21
- Fixed breakable blocks not working sometimes after restarting from level complete screen (robtop bug, thanks alphalaneous :3)

# 1.0.0-beta.20
- Split difficulty faces from different sprites for better texture pack support in the future

# 1.0.0-beta.19
- Fixed particle opacity being incorrect sometimes for shiny levels

# 1.0.0-beta.18
- Change hue shift from 90°-270° to 45-315°
- Change bonus display from "Bonus roll at x%" to "Die at x%"
- Fixed particles not being hue shifted sometimes
- Minor bugfixes

# 1.0.0-beta.17
- Added Bonus indication on odds display
- Cleaned up easy-insane levels (credit to nadire)

# 1.0.0-beta.16
- Improved anticheat slightly

# 1.0.0-beta.15
- Revert Anticheat improvements

# 1.0.0-beta.14
- *Fix bug??*

# 1.0.0-beta.13
- *small changes*

# 1.0.0-beta.12
- *Fix bug*

# 1.0.0-beta.11
- Added option to fade odds label
- Added color indication for max odds
- Changed odds display to ceil instead of round, meaning that 1 in 16 displayed odds are always max
- Improved Anticheat slightly

# 1.0.0-beta.10
- Added button to leave autohunt on pause menu
- Added don't fix camera after level complete option
- Added option to disable autohunt button
- Added option to disable shiny count
- Added Kofi link

# 1.0.0-beta.9
- Added full support for The Challenge (replay and particles etc.)
- Added *something* to the shiny breakdown
- Added version number on the endscreen
- Fixed shiny search total level count being off-by-one if you beat the challenge

# 1.0.0-beta.8
- Added discord link

# 1.0.0-beta.7
- Added 10x chain penalty for dying on a shiny attempt
- Added 2x roll to level completions
- Added font options for odds label
- Added categories to mod settings
- Fixed shiny count on profile counting unrated levels
- Improved anticheat slightly

# 1.0.0-beta.6
- Added option for inline Bonus Roll indicator
- Added fading animation for bonus rolls
- Changed bonus roll label to disappear if you pass the percentage
- *minor changes*

# 1.0.0-beta.5
- Added option to disable bonus rolls entirely
- Changed Bonus Rolls to 50-95%
- Fixed Shiny Attempts getting bonus rolls (that is NOT the priority at that moment)

# 1.0.0-beta.4
- Added option for Leaderboard Safety (disables shinies if you havent completed the level)
- Added option for disabling shiny hunting entirely (if you hate fun)
- Added 1.5x chain boost to bonus rolls
- Changed Max Odds to 1 in 16
- Changed bonus rolls to not happen until chaining
- Changed bonus rolls to 1 in 5 once chaining
- Changed bonus rolls to always trigger once at max odds
- *small refactor*

# 1.0.0-beta.3
- Fixed shinies being disabled when dying to duals with "no death effect" enabled on some mod menus.

# 1.0.0-beta.2
- *small bugfix*

# 1.0.0-beta.1
- Added Particles to shiny sprites for main and online levels
- Added Shiny breakdown to profile
- Added position option for odds label
- Added bonus rolls, explained in mod description
- Updated Particles for shiny attempt to look a bit nicer
- Updated Level End Screen to be golden on shiny replays
- Fixed Particles for shiny attempts not covering whole screen
- Massive Refactor of the entire Codebase

# 1.0.0-alpha.13
- Fixed level end triggers breaking with autohunt enabled

# 1.0.0-alpha.12
- Fixed Crash when opening created levels

# 1.0.0-alpha.11
- Added autohunt
- Added Special Shiny Collected sound
- Added backup system to (hopefully) prevent data loss
- Changed odds in-game label option default to true
- Small Refactors

# 1.0.0-alpha.10
- Added Shiny Replays
- Added randomness to cooldown
- Added option for in-game odds label
- Changed Chaining to be more lenient: Dying to 30-50% divides odds by 10, instead of resetting
- Changed Hue Shift to a random value based on level ID between 90° and 270°
- Refactor random number generation
- Fixed some Z order issues

# 1.0.0-alpha.9
- Fixed shiny search button not showing in the correct spot

# 1.0.0-alpha.8
- Fixed shiny count on profile duplicating on refresh

# 1.0.0-alpha.7
- Fixed Crash when changing pulse triggers in the editor

# 1.0.0-alpha.6
- Added Button to search for collected Shinies
- Added stat to local profile with shiny count
- Some Refactors

# 1.0.0-alpha.5
- Basic Noclip Detection

# 1.0.0-alpha.4
- Fixed being able to get a free chain by exiting practice mode or switching a startpos after 50%

# 1.0.0-alpha.3
- Fixed shiny percent label scaling on level info not being relative to non-shiny percent label scale 

# 1.0.0-alpha.2
- Fixed Shiny Collected text not showing up on level completion
- Some Refactors

# 1.0.0-alpha.1
- Added shinies you can collect with a 1 in 8192 Chance!
- Added Gold Particles for shinies
- Added Gold Tint for shinies
- Added Hue shift by 180° for shinies
- Added Shiny Difficulty Sprites
- Added Option to disable tint and particles
- Added "Shiny Collected!" Completion Text for shinies
- Added Golden Endscreen
- Added VERY VERY basic anticheat (it literally just checks for practice and testmode lol)
- Added Pause Menu Indicator For Odds, also with option to hide it