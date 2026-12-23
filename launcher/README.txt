LobotomizedQuake
================

Plays Quake for the Sega Saturn on your PC, from your own copy of the game.

This is an unofficial fan project. It is not affiliated with or endorsed by id Software,
Lobotomy Software, Sega or the makers of Ymir. No game files, BIOS or emulator are included.


What you need
-------------
1. Your own disc image of Quake (USA) for the Sega Saturn, as a .cue file with its .bin files.
2. Ymir, a Saturn emulator for Windows: https://github.com/ymir-emu/Ymir/releases/latest
   Use version 0.3.2 or newer. This was tested with 0.4.3; other versions should work.
3. The BIOS file from your own Saturn console (512 KB).


Setting it up
-------------
1. Put this LobotomizedQuake folder on your desktop.
2. Copy the .cue file and all of the .bin files into the "data" folder.
3. Unzip Ymir, and move its whole folder into this folder.
4. Put the BIOS file into the "roms\ipl" folder inside the Ymir folder.
   (If that folder isn't there yet, start LobotomizedQuake.exe once: it makes it for you.)
5. Double-click LobotomizedQuake.exe.

It should look like this:

    LobotomizedQuake
        LobotomizedQuake.exe
        README.txt
        data
            Quake (USA).cue
            Quake (USA) (Track 01).bin, and so on
        ymir-windows-...
            ymir-sdl3.exe
            roms\ipl\your BIOS file


Playing with the mouse
----------------------
This version lets the mouse turn the view, and has a small white crosshair. Switch it on once in Ymir:

1. Press F10 (Settings), choose Input, and set Port 2 to "Shuttle Mouse".
   Leave Port 1 on "Control Pad": the keyboard uses that one.
2. For smooth movement, close Ymir and open Ymir.toml in its folder with Notepad. Change
       SH2ClockFactor = 100      to 300  (about 60 frames per second instead of 20)
   and, below [Input.Port2.ShuttleMouse],
       Sensitivity = 4.0         to 1.0  (finer steps; a bit higher turns faster)
3. Click the game picture so that Ymir takes the mouse, then click once more to connect it.
   Press Esc to get the mouse back.

    Move the mouse    look around
    Left mouse button       fire
    Right mouse button      jump
    Mouse Wheel up, down    next and previous weapon
    W, S              walk forward and back
    A, D              step left and right
    Q, E              turn left and right

The wheel only works when you start the game with LobotomizedQuake.exe. It presses the keys set for
the Control Pad's Y and Z buttons in Ymir (I and O, unless you change them to other letters).
To use Enter for the menu and pause (F and G do that already), change "Start" to Enter for the
Control Pad in Port 1 in Ymir's settings.
Without a mouse in Port 2, A and D turn and Q and E step sideways, as in the original game.


If something is missing, LobotomizedQuake tells you what, and opens the folder it belongs in.
Your disc image is never changed. If this version has changes to the game, a changed copy of the
data track is made in a folder called "patched"; you can delete that folder at any time.

Controls and settings are Ymir's own: press F10 in Ymir to see or change them.
Don't share this folder once your game, BIOS or "patched" folder is in it.
