#ifndef POINTSOBJECT_HPP
#define POINTSOBJECT_HPP

#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <GL/glew.h>

class PointsObject {
public:
    // Constructor takes two vectors (positions and colors) of equal length.
    PointsObject(const std::vector<glm::vec3>& positions, const std::vector<glm::vec3>& colors);
    ~PointsObject();

    // subdivide the points
    void incrementSubdivisionLevel();

    // show/hide bezier curves, double view, dot
    void showBezierCurves();
    void toggleDoubleView();
    void toggleDot();

    // Update the position of the point at the given index.
    void updatePoint(int index, const glm::vec3& newPosition, bool isZdelta=false);
    void resetColors();

    // Draw the points normally.
    void draw(const glm::mat4& view, const glm::mat4& projection);

    // Draw the points for picking (using a picking shader).
    void drawPicking(const glm::mat4& view, const glm::mat4& projection);

private:
    // level of subdivision
    unsigned int subdivisionLevel;
    unsigned int numberEvaluations;

    // class variables to handle curves, double view, dot
    bool showBezier;
    bool drawDoubleView;
    bool drawDot;
    float dotPosition;
    float dotSpeed;

    // subdivide (recursive function)
    std::vector<glm::vec3> subdivide(int k);

    // Bezier
    std::vector<glm::vec3> bezierCurves();  // calls decasteljau for each point in positions
    std::vector<glm::vec3> getControlPoints(int index); // used by decasteljau to get the 3 control points of the point at index
    std::vector<glm::vec3> getAllControlPoints();   // get all control points for the curve
    glm::vec3 decasteljau(float t, std::vector<glm::vec3> controlPoints);  // get a point on the curve at t

    // add and remove tangent and normal points at dotPoint
    std::vector<glm::vec3> PointsObject::getFrenetFrame();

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
