#include <windows.h>
#include <gl/gl.h>

// Matrix Functions
void Initialize(bool IsTurning, GLfloat angle = 0) {
	glPushMatrix();
	if (IsTurning) {
		glRotatef(angle, 0.0f, 0.0f, 1.0f);
	}
}
void Finish() {
	glPopMatrix();
}

//Classes
class Color {
public:
	GLfloat red, green, blue;
};

class Point {
public:
	GLfloat x, y;
	Color color;
};

class TRIANGLE {
public:
	void DrawIt(Point p1, Point p2, Point p3);
};

class RECTANGLE {
public:
	void DrawIt(Point origin, Point end);
};

//Setting functions
Color SetColorVar(GLfloat red, GLfloat green, GLfloat blue) {
	Color c;
	c.red = red;
	c.green = green;
	c.blue = blue;
	return c;
}

Point SetPointVar(GLfloat x, GLfloat y, Color c) {
	Point r;
	r.x = x;
	r.y = y;
	r.color = c;
	return r;
}

//Forms methods
void TRIANGLE::DrawIt(Point p1, Point p2, Point p3) {
	glBegin(GL_TRIANGLES);
	glColor3f(p1.color.red, p1.color.green, p1.color.blue); glVertex2f(p1.x, p1.y);
	glColor3f(p2.color.red, p2.color.green, p2.color.blue); glVertex2f(p2.x, p2.y);
	glColor3f(p3.color.red, p3.color.green, p3.color.blue); glVertex2f(p3.x, p3.y);
	glEnd();
}

void RECTANGLE::DrawIt(Point origin, Point end) {
	Point enigin, orend;
	TRIANGLE t1, t2;

	enigin.x = end.x; enigin.y = origin.y; enigin.color = origin.color;
	orend.x = origin.x; orend.y = end.y; orend.color = end.color;

	t1.DrawIt(origin, orend, end);
	t2.DrawIt(end, enigin, origin);
}
