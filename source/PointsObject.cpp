#include "PointsObject.hpp"
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include "OpenGLTutorial/shader.hpp"

PointsObject::PointsObject(const std::vector<glm::vec3>& initPositions, const std::vector<glm::vec3>& initColors) {
    if (initPositions.size() != initColors.size()) {
        std::cerr << "Error: positions and colors vectors must have the same size." << std::endl;
        return;
    }
    positions = initPositions;
    colors = initColors;
    addedPositions = std::vector<glm::vec3>(0);

    // Generate VAO and two VBOs (one for positions, one for colors)
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO_positions);
    glGenBuffers(1, &VBO_colors);
    glGenBuffers(1, &VBO_addedPositions);

    // Load the shader programs.
    pointShaderProgram = LoadShaders("../source/shaders/pointVertexShader.glsl", "../source/shaders/pointFragmentShader.glsl");
    lineShaderProgram = LoadShaders("../source/shaders/lineVertexShader.glsl", "../source/shaders/lineFragmentShader.glsl");
    oneColorShaderProgram = LoadShaders("../source/shaders/oneColorVertexShader.glsl", "../source/shaders/oneColorFragmentShader.glsl");
    pickingShaderProgram = LoadShaders("../source/shaders/pickingPointVertexShader.glsl", "../source/shaders/pickingPointFragmentShader.glsl");

    // bind VAO, send data to buffers, unbind VAO
    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO_positions);
    glBufferData(GL_ARRAY_BUFFER, positions.size() * sizeof(glm::vec3), positions.data(), GL_DYNAMIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, VBO_colors);
    glBufferData(GL_ARRAY_BUFFER, colors.size() * sizeof(glm::vec3), colors.data(), GL_DYNAMIC_DRAW);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
    glEnableVertexAttribArray(1);

    // the max number of points that can be added is N * 2^k
    // and in this case the max number of subdivision levels k is 4
    glBindBuffer(GL_ARRAY_BUFFER, VBO_addedPositions);
    glBufferData(GL_ARRAY_BUFFER, positions.size() * pow(2, 4) * sizeof(glm::vec3), addedPositions.data(), GL_DYNAMIC_DRAW);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);

    // initialize class variables
    subdivisionLevel = 0;
    numberEvaluations = 10;
    showBezier = false;
    drawDoubleView = false;
    drawDot = false;
    dotPosition = 0;
    dotSpeed = 0.015f;
}

PointsObject::~PointsObject() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO_positions);
    glDeleteBuffers(1, &VBO_colors);
    glDeleteProgram(pointShaderProgram);
    glDeleteProgram(lineShaderProgram);
    glDeleteProgram(oneColorShaderProgram);
    glDeleteProgram(pickingShaderProgram);
}

void PointsObject::incrementSubdivisionLevel() {
    showBezier = false; // don't show bezier curves
    subdivisionLevel = (subdivisionLevel + 1) % 5;    // cycle through the levels of subdivision
}

void PointsObject::showBezierCurves() {
    subdivisionLevel = 0;   // don't subdivide

    showBezier = !showBezier; // don't show bezier curves
}

void PointsObject::toggleDoubleView() {
    drawDoubleView = !drawDoubleView;
}

void PointsObject::toggleDot() {
    drawDot = !drawDot;
}


// subdivide - recursive function
// FORMULA: P(k)[2i] = ( 3 * P(k-1)[i] + P(k-1)[i+1] ) / 4
//          P(k)[2i+1] = ( P(k-1)[i] + 3 * P(k-1)[i+1] ) / 4
std::vector<glm::vec3> PointsObject::subdivide(int k) {
    // get points at level k-1
    if (k <= 0) { return positions; }  // base case
    std::vector<glm::vec3> pointsLevelKminus1 = subdivide(k - 1);  // recurse

    // instantiate new array for subdivision level k
    std::vector<glm::vec3> pointsLevelK;

    // evaluate each point
    for (int i = 0; i < pointsLevelKminus1.size(); i++) {
        pointsLevelK.push_back((3.0f * pointsLevelKminus1[i] + pointsLevelKminus1[(i + 1) % pointsLevelKminus1.size()]) / 4.0f);
        pointsLevelK.push_back((pointsLevelKminus1[i] + 3.0f * pointsLevelKminus1[(i + 1) % pointsLevelKminus1.size()]) / 4.0f);
    }

    // return points at level k
    return pointsLevelK;
}

// calls decasteljau for each point in positions
std::vector<glm::vec3> PointsObject:: bezierCurves() {
    std::vector<glm::vec3> allCurvedPoints;

    // evaluate the curve for every point
    for (int i = 0; i < positions.size(); i++) {

        // get control points for this point
        std::vector<glm::vec3> controlPoints = getControlPoints(i);

        // evaluate the curve n times (number of evaluations
        for (int t = 0; t < numberEvaluations; t++) {
            allCurvedPoints.push_back(decasteljau((float)t / (float)numberEvaluations, controlPoints));
        }  
    }

    return allCurvedPoints;
}

// this calculates all the control points for the entire shape
std::vector<glm::vec3> PointsObject::getAllControlPoints() {
    std::vector<glm::vec3> controlPoints;

    for (int i = 0; i < positions.size(); i++) {
        controlPoints.push_back(positions[i]);
        controlPoints.push_back((positions[i] + positions[(i + 1) % positions.size()]) / 2.0f);
    }

    return controlPoints;
}

// this calculates the three control points for the point at index in the original positions
// where c(i,1) is just the position P(i)
// and the control points on either side c(i,0) and c(i,2) are the midpoints between P(i) and its neighbors
// because the 1st order derivative must match at the endpoints so the curve is smooth
std::vector<glm::vec3> PointsObject::getControlPoints(int index) {
    std::vector<glm::vec3> controlPoints;

    // control point 0 = c(i,0) -> the midpoint between P(i-1) and P(i)
    controlPoints.push_back((positions[(index - 1) % positions.size()] + positions[index]) / 2.0f);
    // control point 1 = c(i,1) -> P(i)
    controlPoints.push_back(positions[index]);
    // control point 2 = c(i,2) -> the midpoint between P(i) and P(i+1)
    controlPoints.push_back((positions[index] + positions[(index + 1) % positions.size()]) / 2.0f);

    return controlPoints;
}

// DeCasteljau's algorithm -> recursive
// evaluate the bezier curve n times (for a degree 2 curve)
// takes in the three control points that define the curve
glm::vec3 PointsObject::decasteljau(float t, std::vector<glm::vec3> controlPoints) {
    // return the point if it's the final point
    if (controlPoints.size() == 1) { return controlPoints[0]; }

    // otherwise, keep getting the levels of control points
    std::vector<glm::vec3> points;
    for (int i = 0; i < controlPoints.size() - 1; i++) {
        points.push_back((1 - t) * controlPoints[i] + t * controlPoints[i + 1]);
    }
    
    return decasteljau(t, points); // recurse
}

std::vector<glm::vec3> PointsObject::getFrenetFrame() {
    std::vector<glm::vec3> points;
    // get the point at dotPosition
    points.push_back(addedPositions[(int)std::floor(dotPosition)]);

    // calculate the tangent by taking the difference with its neighbor
    glm::vec3 tangent = addedPositions[(int)(std::floor(dotPosition)+1) % addedPositions.size()] - addedPositions[(int)std::floor(dotPosition)];
    tangent = glm::normalize(tangent);
    points.push_back(points[0] + tangent);
    // std::cout << "tangent:" << tangent.x << ", " << tangent.y << ", " << tangent.z << std::endl;

    // calculate the normal - flip  x and y and reverse sign
    glm::vec3 normal = glm::vec3(-tangent.y, tangent.x, tangent.z);
    normal = glm::normalize(normal);
    points.push_back(points[0] + normal);
    // std::cout << "normal:" << normal.x << ", " << normal.y << ", " << normal.z << std::endl;

    // calculate the binormal - take cross product
    glm::vec3 binormal = glm::cross(tangent, normal);
    binormal = glm::normalize(binormal);
    points.push_back(points[0] + binormal);
    // std::cout << "binormal:" << binormal.x << ", " << binormal.y << ", " << binormal.z << std::endl;

    return points;
}

void PointsObject::updateAddedPositions() {
    // change positions in buffer of all points to the new positions
    // bind buffer
    glBindBuffer(GL_ARRAY_BUFFER, VBO_addedPositions);
    // update entire buffer to be the addedPositions vector
    glBufferSubData(GL_ARRAY_BUFFER, 0, addedPositions.size() * sizeof(glm::vec3), addedPositions.data());
    // unbind buffer
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void PointsObject::updatePoint(int index, const glm::vec3& newPosition, bool isZdelta) {
    // check if index is valid
    if (index < 0 || index >= positions.size()) {
        std::cerr << "Error: point index out of range." << std::endl;
        return;
    }

    // change color in buffer of selected point to white
    // bind buffer
    glBindBuffer(GL_ARRAY_BUFFER, VBO_colors);
    // update point color in the buffer
    // Offset = index * sizeof(glm::vec3), size = sizeof(glm::vec3)
    glBufferSubData(GL_ARRAY_BUFFER, index * sizeof(glm::vec3), sizeof(glm::vec3), &glm::vec3(1.0f, 1.0f, 1.0f));
    // unbind buffer
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    // update position at index in position vector
    if (isZdelta) {
        // handle z position movement
        positions[index] = positions[index] + glm::vec3( 0.0f, 0.0f, newPosition.z );
    }
    else {
        // otherwise, update directly from newPosition
        positions[index] = newPosition;
    }

    // change position in buffer of selected point to new position
    // bind buffer
    glBindBuffer(GL_ARRAY_BUFFER, VBO_positions);
    // update point location in the buffer
    // Offset = index * sizeof(glm::vec3), size = sizeof(glm::vec3)
    glBufferSubData(GL_ARRAY_BUFFER, index * sizeof(glm::vec3), sizeof(glm::vec3), &positions[index]);
    // unbind buffer
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

// reset color back to originals
void PointsObject::resetColors() {
    // change color in buffer of all points back to their original color
    // bind buffer
    glBindBuffer(GL_ARRAY_BUFFER, VBO_colors);
    // update entire buffer to be the color vector
    glBufferSubData(GL_ARRAY_BUFFER, 0, colors.size() * sizeof(glm::vec3), colors.data());
    // unbind buffer
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

// Draw the points normally.
void PointsObject::draw(const glm::mat4& view, const glm::mat4& projection) {
    int numTimesDraw = 1;
    if (drawDoubleView) { numTimesDraw = 2; }
    for (int i = 0; i < numTimesDraw; ++i){
        // For the ORIGINAL points **************************************************************
        // specify shader program
        glUseProgram(pointShaderProgram);

        // translate matrix up if double view
        glm::mat4 model = glm::mat4(1.0f);
        if (drawDoubleView) {
            model = glm::translate(model, glm::vec3(0.0f, 3.0f - (6.0f * i), 0.0f));
            // on second time, rotate it
            if (i == 1) {
                model = glm::rotate(model, glm::radians(-90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
            }
        }
        glm::mat4 MVP = projection * view * model;

        // send uniforms to shader program
        GLuint mvpLoc = glGetUniformLocation(pointShaderProgram, "MVP");
        glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, glm::value_ptr(MVP));

        // bind VAO
        glBindVertexArray(VAO);

        // draw vertexes
        glPointSize(20);
        glDrawArrays(GL_POINTS, 0, positions.size());

        // For the ORIGINAL line segments *********************************************************
        // specify shader program
        glUseProgram(lineShaderProgram);

        // send uniforms to shader program
        mvpLoc = glGetUniformLocation(lineShaderProgram, "MVP");
        glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, glm::value_ptr(MVP));

        // draw lines connecting vertexes
        // GL_LINE_LOOP reference: https://stackoverflow.com/questions/22058426/opengl-gl-line-loop
        glLineWidth(6);
        glDrawArrays(GL_LINE_LOOP, 0, positions.size());
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < positions.size(); i++)
        {
            glVertex3f(positions[i].x, positions[i].y, positions[i].z);
        }
        glEnd();

        if (subdivisionLevel > 0 || showBezier) {
            if (showBezier) {
                subdivisionLevel = 0;
                addedPositions = getAllControlPoints();    // update the addedPoints vector
                updateAddedPositions(); // update the buffer
            }
            else {
                addedPositions = subdivide(subdivisionLevel);  // update the addedPoints vector
                updateAddedPositions(); // update the buffer
            }

            // specify shader program
            glUseProgram(oneColorShaderProgram);

            // send uniforms to shader program
            mvpLoc = glGetUniformLocation(oneColorShaderProgram, "MVP");
            glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, glm::value_ptr(MVP));
            GLuint colorLoc = glGetUniformLocation(oneColorShaderProgram, "color");

        // For the SUBDIVIDED points **************************************************************

            if (showBezier) {
                glUniform3f(colorLoc, 1.0f, 0.0f, 0.0f);

                // draw vertexes
                glPointSize(8);
                glDrawArrays(GL_POINTS, 0, addedPositions.size());


        // For the SUBDIVIDED line segments *********************************************************

                addedPositions = bezierCurves();    // update the addedPoints vector
                updateAddedPositions(); // update the buffer
            }

            // send uniforms to shader program
            glUniform3f(colorLoc, 0.0f, 1.0f, 1.0f);

            // draw lines connecting vertexes
            glLineWidth(6);
            glDrawArrays(GL_LINE_LOOP, 0, addedPositions.size());
            glBegin(GL_LINE_LOOP);
            for (int i = 0; i < addedPositions.size(); i++)
            {
                glVertex3f(addedPositions[i].x, addedPositions[i].y, addedPositions[i].z);
            }
            glEnd();

        // For the DOT, TANGENT, NORMAL
            if (showBezier && drawDot) {
                dotPosition += dotSpeed;                      //incrememnt the variable (tiny steps)
                if (dotPosition >= addedPositions.size()) { dotPosition = 0.0f; }  // wrap around
                // std::cout << "dotPosition: " << dotPosition << std::endl;

                // draw the point at the position specified by class variable
                glUniform3f(colorLoc, 1.0f, 1.0f, 0.0f);    // send color to shader program
                glPointSize(28);    // set large point size
                // draw dot (offset, size)
                glDrawArrays(GL_POINTS, std::floor(dotPosition), 1);

                // draw tangent
                std::vector<glm::vec3> frenetFrame = getFrenetFrame(); // get point, tangent point, normal point, binormal point
                addedPositions = { frenetFrame[0], frenetFrame[1] };
                updateAddedPositions(); // update buffer
                glUniform3f(colorLoc, 1.0f, 0.0f, 0.0f);    // send color to shader program
                glDrawArrays(GL_LINES, 0, 2);
                glBegin(GL_LINES);
                glVertex3f(addedPositions[0].x, addedPositions[0].y, addedPositions[0].z);
                glVertex3f(addedPositions[1].x, addedPositions[1].y, addedPositions[1].z);
                glEnd();

                // draw normal
                addedPositions = { frenetFrame[0], frenetFrame[2] };
                updateAddedPositions(); // update buffer
                glUniform3f(colorLoc, 0.0f, 1.0f, 0.0f);    // send color to shader program
                glDrawArrays(GL_LINES, 0, 2);
                glBegin(GL_LINES);
                glVertex3f(addedPositions[0].x, addedPositions[0].y, addedPositions[0].z);
                glVertex3f(addedPositions[1].x, addedPositions[1].y, addedPositions[1].z);
                glEnd();

                // draw binormal
                addedPositions = { frenetFrame[0], frenetFrame[3] };
                updateAddedPositions(); // update buffer
                glUniform3f(colorLoc, 0.0f, 0.0f, 1.0f);    // send color to shader program
                glDrawArrays(GL_LINES, 0, 2);
                glBegin(GL_LINES);
                glVertex3f(addedPositions[0].x, addedPositions[0].y, addedPositions[0].z);
                glVertex3f(addedPositions[1].x, addedPositions[1].y, addedPositions[1].z);
                glEnd();
            }

            // unbind VAO and shader program
            glBindVertexArray(0);
            glUseProgram(0);
        }
    }
}

// Draw the points for picking.
void PointsObject::drawPicking(const glm::mat4& view, const glm::mat4& projection) {
    glUseProgram(pickingShaderProgram);
    glm::mat4 MVP = projection * view;
    GLuint mvpLoc = glGetUniformLocation(pickingShaderProgram, "MVP");
    glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, glm::value_ptr(MVP));

    glBindVertexArray(VAO);
    // In the picking shader, we rely on gl_VertexID to generate a unique color per point.
    glDrawArrays(GL_POINTS, 0, positions.size());
    glBindVertexArray(0);
    glUseProgram(0);
}
