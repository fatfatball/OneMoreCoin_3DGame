# Overall ideas
This should be a gambling-quiting game.  
The main scene is a dark room with a coin pusher.  
The player should earn 100 coins to get out of the room. (-100 start)
The gameplay is to put a coin into a turning coin-releasing port, in order to push the coin mountain and earn the dropped coins.  
When a button is pressed, remove 1 coin from the player and release 1 coin. Every dropped coin give 1 coin to the player.  

As this is a gambing-quiting game, the total coins that the player can get should be calculated so that 100 coins are hard to earn.  
The only method to win is just to open the locked door which is not locked from the beginning, and then quit the game.  
If the player earned 100 coins for some reasons, it would still fail.  

# Current things to do
1. add the prev stats and cur stats to the BaseObject, so that the Draw function can use the interpolated stats between 2 fixed updates using t.  
2. figure out a method to interpolate between stats. maybe storing the pos, scale, and rotation, then calculate transform matrix is ok. or maybe storing the tranform matrix and then calculate rotation is better.  

# Future works
1. implement the object-scene system from the previous objects.
2. implement the PBD phisical simulation in 3d.
3. implement the collision-caused rotation in PBD, which should be mostly about solving the collision constraint. https://doi.org/10.1111/cgf.14105  
note that there's a substep method need to implement. the paper said a coin should have 20 substeps.  
4. implement the friction using the similar method.  