# How to build & run
1. Download the source code.
3. Delete all the files under `./shaders/compiled`.
2. Open `./3DGameAssignment.slnx` with Visual Studio.
4. Build and run.

# Overview
This is the assignment of the module Computer Grapics, built with C++20.  
It used DX12 and several external libraries to build a 3D engine and game. Although the code is messy because the time is short.  
It implemented some 3D rendering features, such as texture mapping, normal mapping, shading, skybox, instancing, animating, and physics simulating.  
There is a barely playable level.  

# How to play
- Move: `W`/`A`/`S`/`D`.
- Jump: `SPACE`.
- Move sight: mouse movement.
- Quit: `ESC`.
- Interact with pinball machine: every time you move close to the dinosour biting a roll paper, one pinball will be launched. 
- Nothing else.

# Old ideas, too complicated to finish
This should be a gambling-quiting game.  
The main scene is a dark room with a coin pusher.  
The player should earn 100 coins to get out of the room. (-100 start)
The gameplay is to put a coin into a turning coin-releasing port, in order to push the coin mountain and earn the dropped coins.  
When a button is pressed, remove 1 coin from the player and release 1 coin. Every dropped coin give 1 coin to the player.  

As this is a gambing-quiting game, the total coins that the player can get should be calculated so that 100 coins are hard to earn.  
The only method to win is just to open the locked door which is not locked from the beginning, and then quit the game.  
If the player earned 100 coins for some reasons, it would still fail.  
