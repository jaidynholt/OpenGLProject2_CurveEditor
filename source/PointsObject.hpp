#ifndef POINTSOBJECT_HPP
#define POINTSOBJECT_HPP

#include <vector>
#include <glm/glm.hpp>
#include <GL/glew.h>

class PointsObject {
public:
    // Constructor takes two vectors (positions and colors) of equal length.
    PointsObject(const std::vector<glm::vec3>& positions, const std::vector<glm::vec3>& colors);
    ~PointsObject();

    // subdivide the points
    void incrementSubdivisionLevel();

    // show/hide bezier curves
    void showBezierCurves();

    // Update the position of the point at the given index.
    void updatePoint(int index, const glm::vec3& newPosition);
    void resetColors();

    // Draw the points normally.
    void draw(const glm::mat4& view, const glm::mat4& projection);

    // Draw the points for picking (using a picking shader).
    void drawPicking(const glm::mat4& view, const glm::mat4& projection);

private:
    // level of subdivision
    unsigned int subdivisionLevel;
    unsigned int numberEvaluations;

    // whether to show the bezier curves
    bool showBezier;

    // subdivide (recursive function)
    std::vector<glm::vec3> subdivide(int k);

    // Bezier
    std::vector<glm::vec3> bezierCurves();  // calls decasteljau for each point in positions
    std::vector<glm::vec3> getControlPoints(int index); // used by decasteljau to get the 3 control points of the point at index
    glm::vec3 decasteljau(float t, std::vector<glm::vec3> controlPoints);  // get a point on the curve at t

    // Storage for positions and colors.
    std::vector<glm::vec3> positions;
    std::vector<glm::vec3> colors;
    std::vector<glm::vec3> addedPositions;

    // update the addedPositions vector in the buffer (to draw the curved points)
    void updateAddedPositions();

    // OpenGL objects.
    GLuint VAO;
    GLuint VBO_positions;
    GLuint VBO_colors;
    GLuint VBO_addedPositions;

    // Shader programs.
    GLuint pointShaderProgram;
    GLuint lineShaderProgram;
    GLuint oneColorShaderProgram;
    GLuint pickingShaderProgram;
};

#endif // POINTSOBJECT_HPP
