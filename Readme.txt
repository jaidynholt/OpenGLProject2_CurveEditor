Project 2c
Jaidyn Holt

Screencast: https://drive.google.com/file/d/1MZ-iOz_FViJ2ClSG15E9vv1NUVhdTVTz/view?usp=sharing 

Task 1: 3D Picking and Dragging

In the key_callback function, I detect when the left shift key is pressed or released and set an int so the main loop knows.

In the main loop, when the left mouse button is clicked, the last x position is set (used for calculating the x delta), the points are drawn in the picking shader (each a unique shade of red), the screen is drawn, and I get the mouse position to determine which screen pixel to read. The color of that pixel determines what point the mouse clicked on. That point becomes selected by setting an int.

If the key int also indicates shift is pressed, then I call getZPosition (if shift is not pressed, I call getWorldPosition). getZPosition gets the mouse position and calculates the z delta by subtracting from the last x pos. Then it sends that to the points object with updatePoint, sending true to indicate it is a z update as opposed to worldposition update in x-y.

In updatePoint, the z delta as added to the corresponding point in the positions array, and the buffer is updated so the draw function draws the new point.


Task 2: Double View

I created a bool in the points object for whether to show the double view. The bool is toggled by pressing the 4 key is the same way I implemented the 2 key press to toggle the Bezier curves: with key_callback setting an int and depending on it calling toggleDoubleView which flips the bool.

In the draw function, if the bool is true, I draw the points object twice (using a for loop). The first time, I translate the model matrix up 3 units. The second time, I translate the model down 3 units and rotate it 90 degrees about the y-axis so the bottom version shows the y-z plane.


Task 3: Dot

I created a bool in the points object for whether to show the dot, and also a float to keep track of which point the dot is currently on int he animation.

I implemented the 5 key press and toggling the bool the same way as task 2.

At the end of the draw function, if the bool is true and the show Bezier curves bool is also true (to only show the dot if the Bezier curves are visible), then I draw the dot, its tangent, normal, and binormal. First I draw the dot by drawing the point in the buffer only at the dot position.

Then I get the tangent, normal and binormal points in getFrenetFrame. There, I calculate the tangent by taking the difference of the dot's point and the next point in the loop. I calculate the normal by taking -y, x of the tangent (z the same) and normalizing. Finally I calculate the binormal by taking the cross product of the tangent and normal, and normalizing it.

I add each of them to the dot's point to get the points used for drawing the line and return that to the draw function. In the draw function, I set the buffer to the sets of points representing the tangent, normal, and binormal one at a time, drawing each.

Then I increment the dot position around the loop to make the animation.