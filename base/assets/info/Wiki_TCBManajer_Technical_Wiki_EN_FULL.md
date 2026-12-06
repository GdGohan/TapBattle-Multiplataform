
# Technical Wiki - TCBManajer.java

## Index
1. [General Overview](#general-overview)
2. [Game States](#game-states)
3. [Files and Resources](#files-and-resources)
4. [Touch and Button System](#touch-and-button-system)
5. [Important Global Variables](#important-global-variables)
6. [Camera, Zoom, TCB, tcbNow.obj](#camera-zoom-tcb-tcbnow.obj)

---

## General Overview
The `TCBManajer` class is the core of the engine. It coordinates:

- Loading of characters, cards, HUDs, etc.
- State and transition management
- Reading and writing `.pac`, `.bin`, `.dac` files
- Input and touch system
- Script execution (e.g., `Run()`)

---

## Game States
Controlled by:
- `tcbNow.md` (current mode)
- `tcbNow.lp` (time in mode)

---

## System States (`tcbNow.md`)

`tcbNow.md` represents the current "mode" or phase of real-time execution. It changes frame by frame as the game progresses.

| Value Meaning                             Situation                                                           
|-------|-------------------------------------|----------------------------------------------------------------------|
| 0     Start                                Default initial state                                               
| 71    Error (smap)                        Returns to menu                                                     
| 84    Error (Download/Connection)       Shows warning                                                       
| 87    End of data loading                                                                                     
| 89    Character version check                                                                                 
| 97    Wipe out                                                                                                
| 106   Error or fallback                    Used for reset or failure                                           
| 109   Preparing to download character/cards                                                                     
| 110   Draws character artwork                                                                                 
| 138   Panel creation for preview                                                                              
| 145   Panel                               Mission/panel mode                                                  
| 193   Character selection                 Loading and choosing character                                      
| 196   Post-fight transition                                                                                   
| 197   Final fade before fight starts                                                                          
| 198   Battle initialization                  Initial setup of variables                                          
| 249   Main screen after fight                                                                                 
| 262,263,264,267   Main Menu (button images)                                                                               
| 264   Main Menu (touch collision)                                                                             
| 270   Main Menu (Button String)                                                                               
| 272   Main Menu (redirection)                                                                                 
| 273-276,1015 SMAP                       SMAP visualization                                                  
| 352   Settings Buttons
| 366   Scene effects finalization                                                                              
| 367-373 Ranking screen                                                                                        
| 384   Menu (difficulty selection images)                                                                      
| 390   Battle (active fight)                 Main combat loop                                                    
| 713-714   Loading                             Loading screen                                                      
| 718   Pre-battle                           Initial fight setup                                                 
| 721   Player initialization                 Sets state and loads characters                                     
| 722   Phase transition                    Used between fights or scenes                                       
| 783-784 Final data loading process                                                                            
| 809   Result screen                       Displays results after battle                                       
| 846   Settings Buttons in Battle
| 952   Training Execution                  Training logic ongoing                                              
| 953   AI Execution in training             Automated opponent actions in training                             
| 1006  Restart Battle
| 1008-1013,1016 Character selection screen                                                                     
| 1014  Settings                                                                                                
| 683 Start
| 697 Title Screen

| 1122 Arcade Menu
| 1123 Vs Menu
| 1124 Multiplayer Menu
| 1125 Card Purchase Menu
| 1126 Training Menu
| 1127 Config Menu
| 1128 Music Menu

| 272:
| tcbNow._work[11] = 0 Arcade Menu
| tcbNow._work[11] = 1 Vs Menu
| tcbNow._work[11] = 2 Multiplayer Menu
| tcbNow._work[11] = 3 Card Purchase Menu
| tcbNow._work[11] = 4 Training Menu
| tcbNow._work[11] = 5 Config Menu
| tcbNow._work[11] = 6 Store Menu
| tcbNow._work[11] = 7 Music Menu

| 352 Config Menu
| 418 Card Purchase Menu
| 760 Multiplayer Menu
| 284 Vs/Training Menu
| 384 Arcade Menu
| 276 Store Menu

---

### 1. LoadData[] (indices)
Central vector for loading characters, cards, HUDs, scenarios, etc.

| Index Use                                Notes                         
|-------|------------------------------------|--------------------------------|
| 1-2     Scenario ID                        E.g., 1 = Namek, 2 = Arena    
| 3     Player 1 character                 Reflected in [27]            
| 4     Player 2 character                 Reflected in [28]            
| 5     Loading type                       Can be 0, 1 or 2              
| 6–13  Player 1 cards                    Must be added to 255 for index|
| 14–21 Player 2 cards                    Same scheme as player 1       
| 22–25 Card states                       Like abilities or special effects|
| 27    Player 1 backup character         Helps in transitions/results  
| 28    Player 2 backup character         Same purpose                  
| 29–30 Internal reset                      Reset in `SetLoad()`          

---

### 2. PracticeSetting[]

Controls opponent behavior in training mode (`iPlayMode == 2`).

| Index Function                         Common Values             
|-------|----------------------------------|----------------------------|
| 0     Opponent initial direction       0 = Right, 1 = Left       
| 1     Initial position                 0 = Normal, 1 = Center
| 2     AI type                          0 = Idle, 1+ = Reacts     
| 3     AI subcommand                    Depends on AI type        
| 4     Reaction to attack               0 = Nothing, 1 = Defend   
| 5     Reserved                         Usually 0                 

---

### 3. PlayerType[]

Defines active characters in the game.

| Index Player     Value           
|-------|------------|------------------|
| 0     Player 1   Character ID    
| 1     Player 2   Character ID    

Mirrored in `LoadData[3]`, `[4]`, `[27]`, `[28]`.

---

### 4. ConfigData[]
- Structure: `ConfigData[char * 100 + 30 + offset]`
- Common Offsets:
  - `+1`: Unlocked
  - `+2`: Downloaded
  - `+3`: Version
  - `+22`: Equipped cards
  - `+53`: XP
  - `+85`: Available?

---

### 5. bCharIndex[], cstatusCount
- `bCharIndex[index] = (byte)index` char index
- `cstatusCount` char count

Example - Tutorial Mode:
- `bCharIndex[0]` = 0
- `cstatusCount` = 1
- Only char00 in characterselect

---

### 6. iPlayMode Values and Functionality

| Value Name                Confirmed Function                             HP Reduction Notes                              
|-------|---------------------|------------------------------------------------|--------------|-------------------------------------|
| 0     Arcade               Story/Arcade mode with rounds                 Yes          Mission with AI                    
| 1     (Unknown)           [Reserved]                                        ?            Not clearly used in code           
| 2     Training              Free training with AI, infinite life                 No           `PracticeSetting` defines AI       
| 3     (Unknown)           [Reserved]                                        ?            Not clearly used in code           
| 4     (Unknown)           [Reserved]                                        ?            Not clearly used in code           
| 5     Ranking              Score challenge mode                           N/A          Loads specific assets              
| 6     SMAP                SMAP viewer                                     N/A          Calls `glview.SmapStart()`         
| 7     Data / Cards         Access to card/config menus                   N/A          Allows deck building               
| 8     Versus (Multiplayer)  PvP                                        Yes          Ideal for 2-player mode            
| 9     Versus                Local PvP                                        Yes          Same as above                      

These values are assigned to the `iPlayMode` variable to determine the current game behavior. Each mode changes life system, AI, HUD, and resource loading.

---

## Detailed Important Variables

### CPULevel[]
- **Type**: `int[2]`
- **Description**: Defines AI difficulty (player 2)
- **Possible Values**:
  - `0-7`: Used in training mode
- **Usage**: Affects `CPUCommand`, `CPUCount`, response and defense

---

### LoadData and ChrGameData
- 0: common
- 1 and 2: back
- 3: char (Player 1)
- 4: char (Player 2)
- 5: demo_00 and effect
- 1: select0
- 6: chardemo (Player 1)
- 7: chardemo (Player 2)
- LoadData + SetLoad: ChrGameData with the new value loaded

---

### CreatePanel(...) (function)
- **Description**: Responsible for drawing UI/panel interfaces
- **Common Parameters**:
  - `GlobalWork gw`
  ?
  - `acttype`: `ChrGameData[acttype]`
  - `ano`
  ?
  - `wactflag`
  - `x`, `y`
  
BUTTON MAPPING (slightly inaccurate)
start of line x: ~ -60
start of line y: ~ - 20
end of line x: ~ 540
end of line y: ~ 320

- **Usage**: Menu, HUD, card selection, results

---

## Files and Resources
- Read by `SetBinary()`, `readDataFile()`, `Utility.checkFile()`
- Examples: `char01.pac`, `card001.pac`, `save.bin`
- Some are `.dac`, `.bin`, or `.pac`
- `pack_unpack()` used to install compressed files

---

## Touch and Button System

### Checks:
- `TapType[]`, `TapXPos[]`, `TapYPos[]` — touch input
- `_commandButton[]`, `_commandButtonBuf[]` — buttons and commands

---

### AddPad:
- `int AddPad(int x, int y, int width, int height, int type, int keyCode)`
- Type 2, 3, 5, 6, 7
- `Controller.PosNow[0-1]`

---

### PadId[]:
- 0: Joystick 
- 1: Buttons
- 4: Char Select
- 7: market button (character select)

---

## Important Global Variables

### Control and System
- `tcbNow`: current state control
- `gw`: pointer to `GlobalWork`
- `iStage`, `iPlayMode`, `iStagePoint`: stage control
- `bDrawLoading`: if loading screen is active

### Players
- `PlayerType[]`: current characters
- `PlayerCard[][]`: player cards
- `PlayerLife[]`, `PlayerState[]`: life and status
- `PlayerXPos[]`, `PlayerYPos[]`: screen position
- `PlayerEventFlag[]`: active events

### Cards
- `LoadData[6-21]`: loaded cards
- `PlayerCardCount[]`: number of cards
- `PlayerCardFormation[][]`: active formation

### Input System
- `TapType[]`, `TapXPos[]`, `TapYPos[]`: touches
- `TouchesCommand[][]`: commands
- `TouchesVal1/2Buf`, `TouchesVal1/2Work`: analysis values

### Button Control
- `_commandButton[]`: pressed buttons
- `_commandButtonBuf[][]`: input buffer
- `_commandButtonWork[][]`: state control

### Others
- `iBackNo`, `iBackNo2`: background stage
- `bTaskRepeat`: repeat frame

---

## Camera, Zoom, TCB, tcbNow.obj


# 1. Camera Zoom System

## 1.1 Focus Zoom
```
iZoomBase = (FocusZoom[var22] - 100) * tcbNow._work[3] / 100 + 100;
```

**Purpose:**  
Computes the global zoom level during battle based on the active **focus mode**.

- `FocusZoom[var22]` → preset zoom for the current focus type.  
- `tcbNow._work[3]` → intensity factor for the current camera event.

This determines the main camera zoom after `ChrGameData[3]` is created.

---

## 1.2 Zoom Center
- `iZoomXCenter`  
- `iZoomYCenter`  

Defines the camera's zoom origin (pivot point).  
Recalculated whenever focus or zoom changes.

---

## 1.3 Cinematic / Action Zoom

Triggered by hit commands **30** and **31** inside hit data:

- `iActionZoomW`  
- `iActionZoomH`  
- `iActionZoomFrame`  
- `iActionZoomX`  
- `iActionZoomY`  

Example:
```
iActionZoomW     = objExec.hit[var2+3];
iActionZoomH     = objExec.hit[var2+3];
iActionZoomFrame = objExec.hit[var2+4];
```

Used for dramatic zoom bursts during strong attacks.

---

## 1.4 Distance-Based Automatic Zoom

Controls how the camera zooms depending on the spacing between players.

Variables:
- `_screeneffect[3]`  
- `_screeneffect[4]`  
- `_screeneffect[5]`  

Default values:
```
_screeneffect[3] = 100;
_screeneffect[4] = 100;
_screeneffect[5] = 100;
```

These increase or decrease depending on player distance and camera lock logic.

---

# 2. TCB (Task Control Block) Overview

`tcbNow` represents the **current active task** in the engine's task scheduler.  
Each task manages animations, camera behavior, effects, or battle logic.

### 2.1 Core Fields of tcbNow

| Field   | Purpose |
|--------|---------|
| `md`   | Current state of the internal state machine. |
| `lp`   | Loop counter (ticks inside the state). |
| `ptr`  | Pointer to the associated object. |
| `_work[]` | Temporary working memory used for camera calculations, flags, timings, etc. |
| `obj`  | The graphical/logical object bound to this task. |

---

# 3. tcbNow.obj — Object Structure and Purpose

`tcbNow.obj` (often referenced as `objExec`) is the bound **renderable and interactive object**.

### 3.1 Fields Inside the Object

| Field | Function |
|-------|----------|
| `x`, `y` | World coordinates. |
| `iXZoomObj`, `iYZoomObj` | Per-object zoom; typically receives `iZoomBase`. |
| `wObjFlag` | Internal flags (flip, collision, priority, etc.). |
| `iActPrio` | Sprite priority for rendering. |
| `iAlpha` | Object transparency. |
| `acttype` | Current animation ID. |
| `hit[]` | Packed hitbox and effect data (includes zoom triggers). |
| `iHitNum` | Hit counter. |

Example usage:
```
objExec.iXZoomObj = iZoomBase;
objExec.iYZoomObj = iZoomBase;
```

---

# 4. What the TCB Does During Battle

## 4.1 Camera Management
TCB updates:

- global zoom  
- zoom center  
- cinematic zoom events  
- auto-zoom logic  
- focus transitions  

Values manipulated:
- `iZoomBase`  
- `_screeneffect[]`  
- `iActionZoom*`  
- `tcbNow._work[]`  

## 4.2 Animation and State Updates
States like **881**, **938**, **940**, **996** perform:

- attack animation execution  
- movement logic  
- special effects  
- priority adjustments  
- camera lock management  

Example:
```
this._SetAct(var1, 5, 102);
this._SetObj(var1, prio);
```

## 4.3 Cinematic Effects
TCB applies:

- hitstop  
- screen shake  
- zoom bursts  
- flashes  
- freezes  

These effects use combinations of object data and `_work[]`.

## 4.4 Task Lifecycle Control
Examples:
```
_TaskMake(...)
_TKill(...)
_TKilx(...)
_TLoop(var1, 120, 927);
```

Controls creation, destruction, and looping of tasks.

---

# 5. Final Summary

## 5.1 Camera Zoom Sources
- **iZoomBase** → the global zoom level  
- **_screeneffect[3..5]** → spacing‑based auto zoom  
- **iActionZoomW/H/Frame** → cinematic zoom on hits  
- **FocusZoom[]** → preset zoom for focus modes  

## 5.2 Role of tcbNow.obj
Stores:
- world position  
- zoom values  
- alpha  
- flags  
- animation info  
- hitbox/effect data  

## 5.3 Role of tcbNow
Acts as:
- a state machine  
- camera controller  
- effect processor  
- animation driver  
- bridge between engine logic → collisions → rendering  

---

# 6. Notes on Modifying the Default Camera Zoom

To increase the universal zoom level:
```
iZoomBase = iZoomBase * 130 / 100;   // +30% zoom
```

To force a fixed zoom:
```
iZoomBase = 150;
```

To scale every focus mode:
Adjust all entries in `FocusZoom[]`.

---

# More

WACTFLAG:

1: loop
2: End of the ano
4: Hit effect (or something similar)
8: Turns off the character's shadow (maybe)
16: Invert x
32: Invert y
64: Keeps xspeed and adds xcell if present

The WACTFLAGs below are not used in the DAC, but they might work:

8192: Alpha mode, image shines
16384: the ano is attached to the other, if another calls it, basically the link flag. (Link flag 14)
32768: same as the other, but for time (same link flag 12)

ObjReq.acttype -> ChrGameData[acttype]

pGameData.piGameData[piGameDataPos[hdat] + piGameDataXSize[hdat] * row + value]

hdat 170-250 - cards
hdat 136 - cards (store)
hdat 160 - initial cards
hdat 162 - initial amount of original zeni

iDifficulty: easy, normal and hard
iStageMax: number of fights
iStagePoints: number of points per round

Char HDATs:

37: Angry power

40: cpu opponents

3:
inital attack and defense level, Ki bars and recharges
starting from col/row 8: (&01), &00, (&04), (&64), (&64)
Amount + 2 / Ki recharge value / Life bar value / Life bar damage

7:
card levels
col 1 and 3

38:
player card

39:
player background

## SELECT0 Dac
0: "Choose your character"
1: Long bar
2: Empty, calls 1 (long bar) and 3 ("Main menu")
3: "Main menu"
4: Short bar
5: Short bar selected
6: Black bar (probably fade black)
7: Shop button
8: Illustrative image of the main menu (the one with Goku and Vegeta SSJ)
9: Illustrative image of the main menu (the one with Goku and Vegeta SSJ)
10: Illustrative image of the main menu (the one with Goku and Vegeta SSJ)
11: Icon 1 (the icon is the image next to the option in the main menu)
12: Icon 2
13: Icon 3
14: Icon 4
15: Icon 5
16: Icon 6
17: Icon 7 (does not appear in the game)
18/19: Empty
Years 20: "ARCADE" arriving
21: "standard"
22: "selected"
23: "leaving"
24: "VERSUS" arriving
25: "standard"
26: "selected"
27: "leaving"
28: "DADOS" chegando
29: " default"
30: " selected"
31: " exiting"
32: "RANKING" arriving
33: " default"
34: " selected"
35: " exiting"
36: "TRAINING" arriving
37: " default"
38: " selected"
39: " exiting"
40: "ADJUSTMENTS" arriving
41: "default"
42: "selected"
43: "exiting"
44/45/46/47/48/49: empty
50: icon 7 (calling the long bar)
51: "Connection" (calling the long bar) should be the menu that appears when "Connection failed" appears in Versus.
52: "Easy"
53: "Easy" selected
54: "Normal"
55: "normal" selected
56: "difficult"
57: "difficult" selected
58/59: empty
60: "profiles"
61: "character" (probably from "select character," "select" is a word and the character is this one here)
62 to 182: empty

---