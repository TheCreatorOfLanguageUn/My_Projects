#include <windows.h>
#include <gl/gl.h>


typedef struct Color {
	GLfloat red, green, blue;
}Color;

typedef struct Point {
	GLfloat x, y;
	Color color;
}Point;


void Initialize() {
	glPushMatrix();
}

void Rotate(GLfloat angle) {
	glRotatef(angle, 0, 0, 1);
}

void Finish() {
	glPopMatrix();
}


Color SetColorVar(GLfloat red, GLfloat green, GLfloat blue) {
	Color color;
	color.red = red;
	color.green = green;
	color.blue = blue;
	return color;
}

Point SetPointVar(GLfloat x, GLfloat y, Color color) {
	Point p;
	p.x = x;
	p.y = y;
	p.color = color;
	return p;
}


void DrawTriangle(Point a, Point b, Point c) {
	glBegin(GL_TRIANGLES);
	glColor3f(a.color.red, a.color.green, a.color.blue); glVertex2f(a.x, a.y);
	glColor3f(b.color.red, b.color.green, b.color.blue); glVertex2f(b.x, b.y);
	glColor3f(c.color.red, c.color.green, c.color.blue); glVertex2f(c.x, c.y);
	glEnd();
}

void DrawRectangle(Point origin, Point end) {
	Point enigin, orend;

	enigin.x = end.x; enigin.y = origin.y; enigin.color = origin.color;
	orend.x = origin.x; orend.y = end.y; orend.color = end.color;

	DrawTriangle(origin, orend, end);
	DrawTriangle(end, enigin, origin);
}

void DrawCircle(Point center, GLfloat radius) {
	Point side;

	side.x = center.x+0.01; side.y = center.y+radius; side.color = center.color;

	for (int i = 0; i < 3600; i++) {
		Rotate(i/10);
		DrawRectangle(center, side);
	}
}
