
#ifndef Canvas_h
#define Canvas_h

#include <string>
#include <memory>
#include "glut.h"

//! Canvas represents a 2D window with built-in support for drawing points and circles.
class Canvas
{
public:
    //! Default destructor.
    virtual ~Canvas();

    //! Create a canvas.
    void create(GLuint width, GLuint height, const std::string& title);

    //! Receive window resize events.
    void reshape(GLuint width, GLuint height);

    //! Receive and redraw the canvas.
    virtual void display() = 0;

    //! Receive keyboard input events.
    virtual void onKeyboard(unsigned char key, int x, int y) = 0;

    //! Receive mouse button events.
    virtual void onMouseButton(int button, int state, int x, int y) = 0;

    //! Receive mouse motion while a mouse button is held down.
    virtual void onMouseMotion(int x, int y);

    //! Access the singleton canvas instance.
    static Canvas& GetInstance();

protected:
    //! Default constructor.
    Canvas();

    //! Disable copy constructor.
    Canvas(const Canvas&) = delete;

    //! Disable assignment operator.
    Canvas& operator=(const Canvas&) = delete;

    //! Trigger a window refresh.
    void refresh();

    //! Clear the canvas.
    void clear();

    //! Show the canvas.
    void swapBuffers();

    //! Draw a point.
    void drawPoint(GLfloat cx, GLfloat cy, GLubyte red, GLubyte green,
        GLubyte blue, GLfloat size = 10.0f);

    //! Draw a circle.
    void drawCircle(GLfloat cx, GLfloat cy, GLfloat radius,
        GLubyte red, GLubyte green, GLubyte blue,
        GLfloat lineWidth = 1.3f);

    //! Set the singleton canvas instance.
    static void SetInstance(Canvas* instance);

protected:
    GLuint _width;
    GLuint _height;

    static std::unique_ptr<Canvas> _instance;
};

#endif // Canvas_h
