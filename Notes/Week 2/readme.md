## **Refinements**

Path Smoothing:

Path Smoothing helps as it reduces the amount of points in the path based on line of sight. This means that AI will generally follow longer paths, in a straight line, making them more believable, as diagnals no longer follow a 45 degree angle or staircases, and reduce any constant stopping and starting that occurs with the closely placed grid squares.

To smooth the paths we used string pulling, in which the code iterates through the path, checking if it can reach the next point without being blocked. If a point is blocked it adds the previous point to the path and repeats from their until it reaches the end.

Steering:

Steering incorperates smooth acceleration and deceleration into the AI controller. This makes the AI's movement more believable and natural as it takes time to speed up, slow down, and turn. It works by constantly accelerating the AI to a desired velocity, clamped by a max force value. The desired velocity is often the max speed in the direction of the target, but when using the arrive mode, it slowly reduces the desired speed until it comes to a stop.

Local Avoidance:

Local Avoidance uses two methods of detection to prevent the AI from colliding other AI and any blocking collisions not included on the navigation mesh/grid. This causes the AI to move away from each other if they get close, helping prevent collisions, which is important in any case where there are more than one AI navigating a region.

## Trade Offs

The steering system sometimes caused the AI to circle its desired points if it missed, often becuase either the max force or arrival distance are too low.

## Tuning

I modified the AI's values by increasing the Max Force, meaning the AI becomes more responsive to changes in direction, and increased the arrival distance as originally this was too low and often the AI couldn't reach it as the gradual slowdown stopped adding force before it reached the arrival distance.


### Sources:

https://dev.epicgames.com/documentation/unreal-engine/unreal-engine-5-9-documentation
