Grid:
Out of the 3 variations of representing the traversable areas of the level, Grids offer a mixture of simplicity to program, and free movement throughout the level. In contrast waypoints require manual creation, and limit the characters to specific lines, whilst a Navmesh is more complex to program but offers the most performant and free movement.



I chose a grid size of 100cm as the environment uses materials with a 1mx1m grid. This means the entire environment would take up 40x40 tiles or 1,600 tiles in total. Smaller values would make the grid more accurate to the world, however it is probably best to keep the grid size larger than the character's size, to prevent the character from moving to close to walls.



Heuristic:
The heuristic uses either Manhattan or Octile distance depending on whether diagonals are allowed. These are more suitable than Euclidian distance as they take into account the restrictive movement that occurs when using a grid. This is because Manhattan distance calculates distance by delta X and delta Y added, simulating moving across and then up for example.



Agent Response:
With the grid system the agent can traverse the world similarly to the Unreal Engine Navmesh, however, the grid system does not allow vertical movement for the walkable area, this means that the ramps in the level are counted as blocked. In addition, when pathfinding the AI traverses in fixed straight or diagonal lines, sometimes creating steps like movement in the paths, or causing the AI to move in very strict lines.



Sources:

https://www.redblobgames.com/pathfinding/a-star/introduction.html

https://dev.epicgames.com/documentation/unreal-engine/unreal-engine-5-9-documentation



https://stackoverflow.com/questions/73711191/get-world-space-oriented-boundin-box-8-points-in-unreal-c

https://gamedev.stackexchange.com/questions/178178/accessing-the-properties-of-an-object-already-in-scene-in-unreal-engine-using-c



https://medium.com/@mscansian/a-with-navigation-meshes-246fd9e72424



