Task 3: Bezier (BB-form)

Formulas for BB-coefficients c[i] in terms of B-spline control points P[i]:

BB-coefficients for each BB-piece of degree 2 has 3 coefficients
c[i]={c[i,0], c[i,1], c[i,2]}
where
c[i,0] = P[(i-1)%N] + P[i] / 2
(aka the average of P[i-1] and P[i], modulo to wrap around the control points),
c[i,1] = P[i],
c[i,2] = P[i] + P[(i+1)%N] / 2
(aka the average of P[i] and P[i+1], modulo to wrap around the control points).

These formulas are located in my PointsObject::getControlPoints function.

In order to enforce the B-spline smoothness at the endpoints of each BB-piece, the endpoints for each BB-piece (c[i,0] and c[i,2]) must have the same tangent as the endpoints of the next connecting BB-piece. The tangent for degree 2 is just the average of the points which is why I found the endpoints at the average of the B-spline points P[i] and P[i +/- 1].


Task 5: Similarity between the curves

Assuming the N=8 points Pi are uniformly distributed on a circle, the resulting
curve by both curve types (subdivision and B-spline with degree 2 BB-pieces) is a circle.
Subdivision divides each line segment into two equal-length line segments at the control points, basically averaging them. For each level of subdivision, averages of averages are taken, so when evaluated to an infinite level of subdivision, the lengths of the line segments will get infinitely small and their points will lie on the original circle.
The BB-pieces that make up the B-spline are evaluated by decasteljau's for n+1 times, so if they are evaluated for n to infinity, they will also generate an infinite number of points on the original circle. Because their smoothness is enforced at the endpoints, the circle will be smooth and continuous as well.
Therefore if the N original points were equidistant on a circle, then both curve types evaluated to infinity will result in infinite points lying on the circle, which is the same circle.