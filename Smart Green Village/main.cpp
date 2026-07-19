#ifdef __APPLE__
#else
#include <GL/glut.h>
#endif
#include <math.h>
#include <iostream>
using namespace std;

// ============================================================
//  SCENE A  �  River / Mountain / Boat
// ============================================================
namespace SceneA {

float bx = 3, by = 5;
float fanAngle = 0;
float cloudOffset = 0;
bool  fanMoving   = false;
bool  cloudMoving = false;
float birdOffset  = 0;
bool  birdMoving  = false;

void cloud(float cx, float cy, float r)
{
    glBegin(GL_POLYGON);
    for(int i = 0; i < 360; i++)
    {
        float angle = i * 3.1416f / 180;
        glVertex2f(cx + r * cos(angle), cy + r * sin(angle));
    }
    glEnd();
}

void ddaLine(float x1, float y1, float x2, float y2)
{
    glBegin(GL_LINES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glEnd();
}

void keyboard(unsigned char key, int x, int y)
{
    if(key == 'l' || key == 'L')
    {
        if(bx - 0.25f >= 1.25f) bx -= 0.25f;
        else cout << "Boat at LEFT" << endl;
    }
    if(key == 'r' || key == 'R')
    {
        if(bx + 0.25f <= 6.75f) bx += 0.25f;
        else cout << "Boat at RIGHT" << endl;
    }
    if(key == 't' || key == 'T')
    {
        fanMoving = !fanMoving;
        cout << (fanMoving ? "Turbine fan ON" : "Turbine fan OFF") << endl;
    }
    if(key == 'c' || key == 'C')
    {
        cloudMoving = !cloudMoving;
        cout << (cloudMoving ? "Cloud moving ON" : "Cloud moving OFF") << endl;
    }
    if(key == 'b' || key == 'B')
    {
        birdMoving = !birdMoving;
        cout << (birdMoving ? "Birds moving ON" : "Birds moving OFF") << endl;
    }
    glutPostRedisplay();
}

void update(int value)
{
    if(fanMoving)
    {
        fanAngle -= 2;
        if(fanAngle < -360) fanAngle += 360;
    }
    if(cloudMoving)
    {
        cloudOffset += 0.02f;
        if(cloudOffset > 20) cloudOffset = -20;
    }
    if(birdMoving)
    {
        birdOffset -= 0.02f;
        if(birdOffset < -20) birdOffset += 20;
    }
    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

//Sky
    glColor3f(0.4f, 0.8f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(0, 12); glVertex2f(20, 12);
    glVertex2f(20, 20); glVertex2f(0, 20);
    glEnd();

//Mountain 1
    glColor3f(0.08f, 0.38f, 0.10f);
    glBegin(GL_TRIANGLES);
    glVertex2f(0,12); glVertex2f(6,12); glVertex2f(3,18);
    glEnd();
//Mountain 2
    glColor3f(0.18f, 0.55f, 0.20f);
    glBegin(GL_TRIANGLES);
    glVertex2f(5,12); glVertex2f(8,12); glVertex2f(6.5f,15);
    glEnd();
//Mountain 3
    glColor3f(0.08f, 0.38f, 0.10f);
    glBegin(GL_TRIANGLES);
    glVertex2f(7,12); glVertex2f(13,12); glVertex2f(10,18);
    glEnd();
//Mountain 4
    glColor3f(0.18f, 0.55f, 0.20f);
    glBegin(GL_TRIANGLES);
    glVertex2f(12,12); glVertex2f(15,12); glVertex2f(13.5f,15);
    glEnd();
//Mountain 5
    glColor3f(0.08f, 0.38f, 0.10f);
    glBegin(GL_TRIANGLES);
    glVertex2f(14,12); glVertex2f(20,12); glVertex2f(17,18);
    glEnd();

//Sun
    glColor3f(1.0f, 0.8f, 0.0f);
    float centerX=16, centerY=16, radius=1;
    glBegin(GL_POLYGON);
    for(int i=0;i<360;i++){
        float angle=i*3.1416f/180;
        glVertex2f(centerX+radius*cos(angle), centerY+radius*sin(angle));
    }
    glEnd();
//SunRay
    glLineWidth(2);
    glColor3f(1.0f, 1.0f, 0.2f);
    glBegin(GL_LINES);
    glVertex2f(16, 17.1f);  glVertex2f(16, 19);
    glVertex2f(16, 14.9f);  glVertex2f(16, 13);
    glVertex2f(14.9f, 16);  glVertex2f(13, 16);
    glVertex2f(17.1f, 16);  glVertex2f(19, 16);
    glVertex2f(16.7f, 16.7f); glVertex2f(18.2f, 18.2f);
    glVertex2f(15.3f, 16.7f); glVertex2f(13.8f, 18.2f);
    glVertex2f(16.7f, 15.3f); glVertex2f(18.2f, 13.8f);
    glVertex2f(15.3f, 15.3f); glVertex2f(13.8f, 13.8f);
    glVertex2f(16.4f, 17.0f); glVertex2f(17.2f, 19.2f);
    glVertex2f(15.6f, 17.0f); glVertex2f(14.8f, 19.2f);
    glVertex2f(16.4f, 15.0f); glVertex2f(17.2f, 12.8f);
    glVertex2f(15.6f, 15.0f); glVertex2f(14.8f, 12.8f);
    glVertex2f(14.9f, 16.5f); glVertex2f(12.8f, 17.2f);
    glVertex2f(17.1f, 16.5f); glVertex2f(19.2f, 17.2f);
    glVertex2f(14.9f, 15.5f); glVertex2f(12.8f, 14.8f);
    glVertex2f(17.1f, 15.5f); glVertex2f(19.2f, 14.8f);
    glEnd();

//Cloud 1
    glColor3f(1,1,1);
    cloud(3.5f+cloudOffset, 17.5f, 0.8f);
    cloud(4.3f+cloudOffset, 18.0f, 0.9f);
    cloud(5.2f+cloudOffset, 17.8f, 0.8f);
    cloud(4.6f+cloudOffset, 17.2f, 0.9f);
    cloud(5.8f+cloudOffset, 17.4f, 0.7f);
//Cloud 2
    cloud(10.5f+cloudOffset, 18.0f, 0.9f);
    cloud(11.5f+cloudOffset, 18.5f, 1.0f);
    cloud(12.5f+cloudOffset, 18.0f, 0.9f);
    cloud(11.8f+cloudOffset, 17.4f, 1.0f);
    cloud(12.8f+cloudOffset, 17.6f, 0.8f);
//Cloud 3
    cloud(15.5f+cloudOffset, 17.2f, 0.7f);
    cloud(16.2f+cloudOffset, 17.6f, 0.8f);
    cloud(16.8f+cloudOffset, 17.2f, 0.7f);

//Birds
    glPointSize(2.0f);
    glColor3f(0,0,0);
    glBegin(GL_POINTS);
    glVertex2f(1.6f+birdOffset, 18.4f); glVertex2f(1.8f+birdOffset, 18.3f); glVertex2f(2.0f+birdOffset, 18.4f);
    glVertex2f(2.4f+birdOffset, 18.7f); glVertex2f(2.6f+birdOffset, 18.6f); glVertex2f(2.8f+birdOffset, 18.7f);
    glVertex2f(3.1f+birdOffset, 18.2f); glVertex2f(3.3f+birdOffset, 18.1f); glVertex2f(3.5f+birdOffset, 18.2f);
    glVertex2f(2.0f+birdOffset, 17.8f); glVertex2f(2.2f+birdOffset, 17.7f); glVertex2f(2.4f+birdOffset, 17.8f);
    glVertex2f(8.2f+birdOffset, 17.9f); glVertex2f(8.4f+birdOffset, 17.8f); glVertex2f(8.6f+birdOffset, 17.9f);
    glVertex2f(9.0f+birdOffset, 18.3f); glVertex2f(9.2f+birdOffset, 18.2f); glVertex2f(9.4f+birdOffset, 18.3f);
    glVertex2f(9.8f+birdOffset, 17.7f); glVertex2f(10.0f+birdOffset, 17.6f); glVertex2f(10.2f+birdOffset, 17.7f);
    glVertex2f(8.7f+birdOffset, 17.3f); glVertex2f(8.9f+birdOffset, 17.2f); glVertex2f(9.1f+birdOffset, 17.3f);
    glVertex2f(13.2f+birdOffset, 17.6f); glVertex2f(13.4f+birdOffset, 17.5f); glVertex2f(13.6f+birdOffset, 17.6f);
    glVertex2f(14.0f+birdOffset, 18.0f); glVertex2f(14.2f+birdOffset, 17.9f); glVertex2f(14.4f+birdOffset, 18.0f);
    glVertex2f(14.7f+birdOffset, 17.5f); glVertex2f(14.9f+birdOffset, 17.4f); glVertex2f(15.1f+birdOffset, 17.5f);
    glEnd();

//Ground
    glColor3f(0.30f, 0.70f, 0.05f);
    glBegin(GL_QUADS);
    glVertex2f(0,0); glVertex2f(20,0);
    glVertex2f(20,12); glVertex2f(0,12);
    glEnd();

//DotGrass
    glColor3f(0.08f, 0.38f, 0.05f);
    glPointSize(3.0f);
    glBegin(GL_POINTS);
    glVertex2f(0.5f,0.3f); glVertex2f(1.2f,0.8f); glVertex2f(2.0f,0.2f);
    glVertex2f(2.8f,0.6f); glVertex2f(3.5f,0.9f); glVertex2f(4.2f,0.3f);
    glVertex2f(5.0f,0.7f); glVertex2f(5.8f,0.2f); glVertex2f(6.5f,0.8f);
    glVertex2f(7.2f,0.4f); glVertex2f(8.0f,0.9f); glVertex2f(8.8f,0.3f);
    glVertex2f(9.5f,0.6f); glVertex2f(10.2f,0.2f); glVertex2f(11.0f,0.8f);
    glVertex2f(11.8f,0.4f); glVertex2f(12.5f,0.7f); glVertex2f(13.2f,0.2f);
    glVertex2f(14.0f,0.9f); glVertex2f(14.8f,0.4f); glVertex2f(15.5f,0.6f);
    glVertex2f(16.2f,0.3f); glVertex2f(17.0f,0.8f); glVertex2f(17.8f,0.2f);
    glVertex2f(18.5f,0.6f); glVertex2f(19.2f,0.4f); glVertex2f(19.8f,0.9f);
    glVertex2f(0.8f,1.5f); glVertex2f(1.8f,2.0f); glVertex2f(2.5f,1.8f);
    glVertex2f(3.2f,2.5f); glVertex2f(4.0f,1.6f); glVertex2f(4.8f,2.2f);
    glVertex2f(5.5f,1.9f); glVertex2f(6.3f,2.6f); glVertex2f(7.0f,1.5f);
    glVertex2f(7.8f,2.3f); glVertex2f(8.5f,1.7f); glVertex2f(9.3f,2.8f);
    glVertex2f(10.0f,1.6f); glVertex2f(10.8f,2.4f); glVertex2f(11.5f,1.8f);
    glVertex2f(12.3f,2.7f); glVertex2f(13.0f,1.5f); glVertex2f(13.8f,2.2f);
    glVertex2f(14.5f,1.9f); glVertex2f(15.3f,2.6f); glVertex2f(16.0f,1.4f);
    glVertex2f(16.8f,2.3f); glVertex2f(17.5f,1.8f); glVertex2f(18.3f,2.5f);
    glVertex2f(19.0f,1.6f); glVertex2f(19.7f,2.1f); glVertex2f(0.3f,3.2f);
    glVertex2f(1.5f,3.8f); glVertex2f(2.2f,4.2f); glVertex2f(3.0f,3.5f);
    glVertex2f(3.8f,4.8f); glVertex2f(4.5f,3.6f); glVertex2f(5.2f,4.5f);
    glVertex2f(6.0f,3.9f); glVertex2f(6.8f,4.6f); glVertex2f(7.5f,3.2f);
    glVertex2f(8.2f,4.8f); glVertex2f(9.0f,3.5f); glVertex2f(9.8f,4.2f);
    glVertex2f(10.5f,3.8f); glVertex2f(11.2f,4.6f); glVertex2f(12.0f,3.3f);
    glVertex2f(12.8f,4.9f); glVertex2f(13.5f,3.6f); glVertex2f(14.2f,4.4f);
    glVertex2f(15.0f,3.8f); glVertex2f(15.8f,4.7f); glVertex2f(16.5f,3.2f);
    glVertex2f(17.2f,4.5f); glVertex2f(18.0f,3.9f); glVertex2f(18.8f,4.3f);
    glVertex2f(19.5f,3.6f); glVertex2f(0.6f,5.5f); glVertex2f(1.4f,6.2f);
    glVertex2f(2.2f,5.8f); glVertex2f(3.0f,6.5f); glVertex2f(3.8f,5.3f);
    glVertex2f(4.6f,6.8f); glVertex2f(5.4f,5.6f); glVertex2f(6.2f,6.4f);
    glVertex2f(7.0f,5.9f); glVertex2f(7.8f,6.7f); glVertex2f(8.6f,5.4f);
    glVertex2f(9.4f,6.2f); glVertex2f(10.2f,5.8f); glVertex2f(11.0f,6.6f);
    glVertex2f(11.8f,5.3f); glVertex2f(12.6f,6.9f); glVertex2f(13.4f,5.5f);
    glVertex2f(14.2f,6.3f); glVertex2f(15.0f,5.8f); glVertex2f(15.8f,6.6f);
    glVertex2f(16.6f,5.2f); glVertex2f(17.4f,6.4f); glVertex2f(18.2f,5.7f);
    glVertex2f(19.0f,6.3f); glVertex2f(19.8f,5.9f); glVertex2f(0.4f,7.5f);
    glVertex2f(1.2f,8.2f); glVertex2f(2.0f,7.8f); glVertex2f(2.8f,8.6f);
    glVertex2f(3.6f,7.3f); glVertex2f(4.4f,8.8f); glVertex2f(5.2f,7.6f);
    glVertex2f(6.0f,8.4f); glVertex2f(6.8f,7.9f); glVertex2f(7.6f,8.7f);
    glVertex2f(8.4f,7.4f); glVertex2f(9.2f,8.2f); glVertex2f(10.0f,7.8f);
    glVertex2f(10.8f,8.6f); glVertex2f(11.6f,7.3f); glVertex2f(12.4f,8.9f);
    glVertex2f(13.2f,7.5f); glVertex2f(14.0f,8.3f); glVertex2f(14.8f,7.8f);
    glVertex2f(15.6f,8.7f); glVertex2f(16.4f,7.2f); glVertex2f(17.2f,8.5f);
    glVertex2f(18.0f,7.9f); glVertex2f(18.8f,8.4f); glVertex2f(19.6f,7.6f);
    glVertex2f(0.7f,9.5f); glVertex2f(1.5f,10.2f); glVertex2f(2.3f,9.8f);
    glVertex2f(3.1f,10.6f); glVertex2f(3.9f,9.3f); glVertex2f(4.7f,10.8f);
    glVertex2f(5.5f,9.6f); glVertex2f(6.3f,10.4f); glVertex2f(7.1f,9.9f);
    glVertex2f(7.9f,10.7f); glVertex2f(8.7f,9.4f); glVertex2f(9.5f,10.2f);
    glVertex2f(10.3f,9.8f); glVertex2f(11.1f,10.6f); glVertex2f(11.9f,9.3f);
    glVertex2f(12.7f,10.9f); glVertex2f(13.5f,9.5f); glVertex2f(14.3f,10.3f);
    glVertex2f(15.1f,9.8f); glVertex2f(15.9f,10.7f); glVertex2f(16.7f,9.2f);
    glVertex2f(17.5f,10.5f); glVertex2f(18.3f,9.9f); glVertex2f(19.1f,10.4f);
    glVertex2f(19.9f,9.6f); glVertex2f(0.9f,11.2f); glVertex2f(1.7f,11.8f);
    glVertex2f(2.5f,11.4f); glVertex2f(3.3f,11.9f); glVertex2f(4.1f,11.3f);
    glVertex2f(4.9f,11.7f); glVertex2f(5.7f,11.5f); glVertex2f(6.5f,11.8f);
    glVertex2f(7.3f,11.2f); glVertex2f(8.1f,11.6f); glVertex2f(8.9f,11.4f);
    glVertex2f(9.7f,11.9f); glVertex2f(10.5f,11.3f); glVertex2f(11.3f,11.7f);
    glVertex2f(12.1f,11.5f); glVertex2f(12.9f,11.8f); glVertex2f(13.7f,11.2f);
    glVertex2f(14.5f,11.6f); glVertex2f(15.3f,11.4f); glVertex2f(16.1f,11.9f);
    glVertex2f(16.9f,11.3f); glVertex2f(17.7f,11.7f); glVertex2f(18.5f,11.5f);
    glVertex2f(19.3f,11.8f); glVertex2f(19.9f,11.2f); glVertex2f(5.55f,6.65f);
    glEnd();

//CrossGrass
    glColor3f(0.10f, 0.42f, 0.06f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glVertex2f(0.6f,0.0f); glVertex2f(0.3f,0.5f);
    glVertex2f(1.3f,0.0f); glVertex2f(1.0f,0.5f);
    glVertex2f(2.0f,0.0f); glVertex2f(1.7f,0.5f);
    glVertex2f(2.7f,0.0f); glVertex2f(2.4f,0.5f);
    glVertex2f(3.4f,0.0f); glVertex2f(3.1f,0.5f);
    glVertex2f(4.1f,0.0f); glVertex2f(3.8f,0.5f);
    glVertex2f(4.8f,0.0f); glVertex2f(4.5f,0.5f);
    glVertex2f(5.6f,0.0f); glVertex2f(5.3f,0.5f);
    glVertex2f(6.4f,0.0f); glVertex2f(6.1f,0.5f);
    glVertex2f(7.2f,0.0f); glVertex2f(6.9f,0.5f);
    glVertex2f(8.0f,0.0f); glVertex2f(7.7f,0.5f);
    glVertex2f(8.6f,0.0f); glVertex2f(8.3f,0.5f);
    glVertex2f(9.4f,0.0f); glVertex2f(9.1f,0.5f);
    glVertex2f(10.2f,0.0f); glVertex2f(9.9f,0.5f);
    glVertex2f(10.9f,0.0f); glVertex2f(10.6f,0.5f);
    glVertex2f(11.6f,0.0f); glVertex2f(11.3f,0.5f);
    glVertex2f(12.4f,0.0f); glVertex2f(12.1f,0.5f);
    glVertex2f(13.2f,0.0f); glVertex2f(12.9f,0.5f);
    glVertex2f(13.9f,0.0f); glVertex2f(13.6f,0.5f);
    glVertex2f(14.6f,0.0f); glVertex2f(14.3f,0.5f);
    glVertex2f(15.4f,0.0f); glVertex2f(15.1f,0.5f);
    glVertex2f(16.2f,0.0f); glVertex2f(15.9f,0.5f);
    glVertex2f(16.9f,0.0f); glVertex2f(16.6f,0.5f);
    glVertex2f(17.6f,0.0f); glVertex2f(17.3f,0.5f);
    glVertex2f(18.4f,0.0f); glVertex2f(18.1f,0.5f);
    glVertex2f(19.2f,0.0f); glVertex2f(18.9f,0.5f);
    glVertex2f(19.8f,0.0f); glVertex2f(19.5f,0.5f);
    glVertex2f(0.3f,0.0f); glVertex2f(0.6f,0.5f);
    glVertex2f(1.0f,0.0f); glVertex2f(1.3f,0.5f);
    glVertex2f(1.7f,0.0f); glVertex2f(2.0f,0.5f);
    glVertex2f(2.4f,0.0f); glVertex2f(2.7f,0.5f);
    glVertex2f(3.1f,0.0f); glVertex2f(3.4f,0.5f);
    glVertex2f(3.8f,0.0f); glVertex2f(4.1f,0.5f);
    glVertex2f(4.5f,0.0f); glVertex2f(4.8f,0.5f);
    glVertex2f(5.3f,0.0f); glVertex2f(5.6f,0.5f);
    glVertex2f(6.1f,0.0f); glVertex2f(6.4f,0.5f);
    glVertex2f(6.9f,0.0f); glVertex2f(7.2f,0.5f);
    glVertex2f(7.7f,0.0f); glVertex2f(8.0f,0.5f);
    glVertex2f(8.3f,0.0f); glVertex2f(8.6f,0.5f);
    glVertex2f(9.1f,0.0f); glVertex2f(9.4f,0.5f);
    glVertex2f(9.9f,0.0f); glVertex2f(10.2f,0.5f);
    glVertex2f(10.6f,0.0f); glVertex2f(10.9f,0.5f);
    glVertex2f(11.3f,0.0f); glVertex2f(11.6f,0.5f);
    glVertex2f(12.1f,0.0f); glVertex2f(12.4f,0.5f);
    glVertex2f(12.9f,0.0f); glVertex2f(13.2f,0.5f);
    glVertex2f(13.6f,0.0f); glVertex2f(13.9f,0.5f);
    glVertex2f(14.3f,0.0f); glVertex2f(14.6f,0.5f);
    glVertex2f(15.1f,0.0f); glVertex2f(15.4f,0.5f);
    glVertex2f(15.9f,0.0f); glVertex2f(16.2f,0.5f);
    glVertex2f(16.6f,0.0f); glVertex2f(16.9f,0.5f);
    glVertex2f(17.3f,0.0f); glVertex2f(17.6f,0.5f);
    glVertex2f(18.1f,0.0f); glVertex2f(18.4f,0.5f);
    glVertex2f(18.9f,0.0f); glVertex2f(19.2f,0.5f);
    glVertex2f(19.5f,0.0f); glVertex2f(19.8f,0.5f);
    glVertex2f(0.7f,1.2f); glVertex2f(0.4f,1.7f);
    glVertex2f(1.4f,1.2f); glVertex2f(1.1f,1.7f);
    glVertex2f(2.4f,1.2f); glVertex2f(2.1f,1.7f);
    glVertex2f(3.2f,1.2f); glVertex2f(2.9f,1.7f);
    glVertex2f(3.9f,1.2f); glVertex2f(3.6f,1.7f);
    glVertex2f(4.6f,1.2f); glVertex2f(4.3f,1.7f);
    glVertex2f(5.4f,1.2f); glVertex2f(5.1f,1.7f);
    glVertex2f(6.2f,1.2f); glVertex2f(5.9f,1.7f);
    glVertex2f(7.0f,1.2f); glVertex2f(6.7f,1.7f);
    glVertex2f(7.7f,1.2f); glVertex2f(7.4f,1.7f);
    glVertex2f(8.4f,1.2f); glVertex2f(8.1f,1.7f);
    glVertex2f(9.2f,1.2f); glVertex2f(8.9f,1.7f);
    glVertex2f(10.0f,1.2f); glVertex2f(9.7f,1.7f);
    glVertex2f(10.7f,1.2f); glVertex2f(10.4f,1.7f);
    glVertex2f(11.4f,1.2f); glVertex2f(11.1f,1.7f);
    glVertex2f(12.2f,1.2f); glVertex2f(11.9f,1.7f);
    glVertex2f(13.0f,1.2f); glVertex2f(12.7f,1.7f);
    glVertex2f(13.7f,1.2f); glVertex2f(13.4f,1.7f);
    glVertex2f(14.4f,1.2f); glVertex2f(14.1f,1.7f);
    glVertex2f(15.2f,1.2f); glVertex2f(14.9f,1.7f);
    glVertex2f(16.0f,1.2f); glVertex2f(15.7f,1.7f);
    glVertex2f(16.7f,1.2f); glVertex2f(16.4f,1.7f);
    glVertex2f(17.4f,1.2f); glVertex2f(17.1f,1.7f);
    glVertex2f(18.2f,1.2f); glVertex2f(17.9f,1.7f);
    glVertex2f(19.0f,1.2f); glVertex2f(18.7f,1.7f);
    glVertex2f(19.7f,1.2f); glVertex2f(19.4f,1.7f);
    glVertex2f(0.4f,1.2f); glVertex2f(0.7f,1.7f);
    glVertex2f(1.1f,1.2f); glVertex2f(1.4f,1.7f);
    glVertex2f(2.1f,1.2f); glVertex2f(2.4f,1.7f);
    glVertex2f(2.9f,1.2f); glVertex2f(3.2f,1.7f);
    glVertex2f(3.6f,1.2f); glVertex2f(3.9f,1.7f);
    glVertex2f(4.3f,1.2f); glVertex2f(4.6f,1.7f);
    glVertex2f(5.1f,1.2f); glVertex2f(5.4f,1.7f);
    glVertex2f(5.9f,1.2f); glVertex2f(6.2f,1.7f);
    glVertex2f(6.7f,1.2f); glVertex2f(7.0f,1.7f);
    glVertex2f(7.4f,1.2f); glVertex2f(7.7f,1.7f);
    glVertex2f(8.1f,1.2f); glVertex2f(8.4f,1.7f);
    glVertex2f(8.9f,1.2f); glVertex2f(9.2f,1.7f);
    glVertex2f(9.7f,1.2f); glVertex2f(10.0f,1.7f);
    glVertex2f(10.4f,1.2f); glVertex2f(10.7f,1.7f);
    glVertex2f(11.1f,1.2f); glVertex2f(11.4f,1.7f);
    glVertex2f(11.9f,1.2f); glVertex2f(12.2f,1.7f);
    glVertex2f(12.7f,1.2f); glVertex2f(13.0f,1.7f);
    glVertex2f(13.4f,1.2f); glVertex2f(13.7f,1.7f);
    glVertex2f(14.1f,1.2f); glVertex2f(14.4f,1.7f);
    glVertex2f(14.9f,1.2f); glVertex2f(15.2f,1.7f);
    glVertex2f(15.7f,1.2f); glVertex2f(16.0f,1.7f);
    glVertex2f(16.4f,1.2f); glVertex2f(16.7f,1.7f);
    glVertex2f(17.1f,1.2f); glVertex2f(17.4f,1.7f);
    glVertex2f(17.9f,1.2f); glVertex2f(18.2f,1.7f);
    glVertex2f(18.7f,1.2f); glVertex2f(19.0f,1.7f);
    glVertex2f(19.4f,1.2f); glVertex2f(19.7f,1.7f);
    glVertex2f(0.7f,3.0f); glVertex2f(0.4f,3.5f);
    glVertex2f(1.4f,3.0f); glVertex2f(1.1f,3.5f);
    glVertex2f(2.2f,3.0f); glVertex2f(1.9f,3.5f);
    glVertex2f(2.9f,3.0f); glVertex2f(2.6f,3.5f);
    glVertex2f(3.7f,3.0f); glVertex2f(3.4f,3.5f);
    glVertex2f(4.5f,3.0f); glVertex2f(4.2f,3.5f);
    glVertex2f(5.2f,3.0f); glVertex2f(4.9f,3.5f);
    glVertex2f(6.0f,3.0f); glVertex2f(5.7f,3.5f);
    glVertex2f(6.7f,3.0f); glVertex2f(6.4f,3.5f);
    glVertex2f(7.5f,3.0f); glVertex2f(7.2f,3.5f);
    glVertex2f(8.3f,3.0f); glVertex2f(8.0f,3.5f);
    glVertex2f(9.0f,3.0f); glVertex2f(8.7f,3.5f);
    glVertex2f(9.7f,3.0f); glVertex2f(9.4f,3.5f);
    glVertex2f(10.5f,3.0f); glVertex2f(10.2f,3.5f);
    glVertex2f(11.2f,3.0f); glVertex2f(10.9f,3.5f);
    glVertex2f(12.0f,3.0f); glVertex2f(11.7f,3.5f);
    glVertex2f(12.7f,3.0f); glVertex2f(12.4f,3.5f);
    glVertex2f(13.5f,3.0f); glVertex2f(13.2f,3.5f);
    glVertex2f(14.3f,3.0f); glVertex2f(14.0f,3.5f);
    glVertex2f(15.0f,3.0f); glVertex2f(14.7f,3.5f);
    glVertex2f(15.8f,3.0f); glVertex2f(15.5f,3.5f);
    glVertex2f(16.5f,3.0f); glVertex2f(16.2f,3.5f);
    glVertex2f(17.3f,3.0f); glVertex2f(17.0f,3.5f);
    glVertex2f(18.0f,3.0f); glVertex2f(17.7f,3.5f);
    glVertex2f(18.8f,3.0f); glVertex2f(18.5f,3.5f);
    glVertex2f(19.5f,3.0f); glVertex2f(19.2f,3.5f);
    glVertex2f(0.4f,3.0f); glVertex2f(0.7f,3.5f);
    glVertex2f(1.1f,3.0f); glVertex2f(1.4f,3.5f);
    glVertex2f(1.9f,3.0f); glVertex2f(2.2f,3.5f);
    glVertex2f(2.6f,3.0f); glVertex2f(2.9f,3.5f);
    glVertex2f(3.4f,3.0f); glVertex2f(3.7f,3.5f);
    glVertex2f(4.2f,3.0f); glVertex2f(4.5f,3.5f);
    glVertex2f(4.9f,3.0f); glVertex2f(5.2f,3.5f);
    glVertex2f(5.7f,3.0f); glVertex2f(6.0f,3.5f);
    glVertex2f(6.4f,3.0f); glVertex2f(6.7f,3.5f);
    glVertex2f(7.2f,3.0f); glVertex2f(7.5f,3.5f);
    glVertex2f(8.0f,3.0f); glVertex2f(8.3f,3.5f);
    glVertex2f(8.7f,3.0f); glVertex2f(9.0f,3.5f);
    glVertex2f(9.4f,3.0f); glVertex2f(9.7f,3.5f);
    glVertex2f(10.2f,3.0f); glVertex2f(10.5f,3.5f);
    glVertex2f(10.9f,3.0f); glVertex2f(11.2f,3.5f);
    glVertex2f(11.7f,3.0f); glVertex2f(12.0f,3.5f);
    glVertex2f(12.4f,3.0f); glVertex2f(12.7f,3.5f);
    glVertex2f(13.2f,3.0f); glVertex2f(13.5f,3.5f);
    glVertex2f(14.0f,3.0f); glVertex2f(14.3f,3.5f);
    glVertex2f(14.7f,3.0f); glVertex2f(15.0f,3.5f);
    glVertex2f(15.5f,3.0f); glVertex2f(15.8f,3.5f);
    glVertex2f(16.2f,3.0f); glVertex2f(16.5f,3.5f);
    glVertex2f(17.0f,3.0f); glVertex2f(17.3f,3.5f);
    glVertex2f(17.7f,3.0f); glVertex2f(18.0f,3.5f);
    glVertex2f(18.5f,3.0f); glVertex2f(18.8f,3.5f);
    glVertex2f(19.2f,3.0f); glVertex2f(19.5f,3.5f);
    glVertex2f(0.6f,5.0f); glVertex2f(0.3f,5.5f);
    glVertex2f(1.3f,5.0f); glVertex2f(1.0f,5.5f);
    glVertex2f(2.1f,5.0f); glVertex2f(1.8f,5.5f);
    glVertex2f(2.9f,5.0f); glVertex2f(2.6f,5.5f);
    glVertex2f(3.6f,5.0f); glVertex2f(3.3f,5.5f);
    glVertex2f(4.4f,5.0f); glVertex2f(4.1f,5.5f);
    glVertex2f(5.2f,5.0f); glVertex2f(4.9f,5.5f);
    glVertex2f(6.0f,5.0f); glVertex2f(5.7f,5.5f);
    glVertex2f(6.8f,5.0f); glVertex2f(6.5f,5.5f);
    glVertex2f(7.6f,5.0f); glVertex2f(7.3f,5.5f);
    glVertex2f(8.4f,5.0f); glVertex2f(8.1f,5.5f);
    glVertex2f(9.2f,5.0f); glVertex2f(8.9f,5.5f);
    glVertex2f(10.0f,5.0f); glVertex2f(9.7f,5.5f);
    glVertex2f(10.8f,5.0f); glVertex2f(10.5f,5.5f);
    glVertex2f(11.6f,5.0f); glVertex2f(11.3f,5.5f);
    glVertex2f(12.4f,5.0f); glVertex2f(12.1f,5.5f);
    glVertex2f(13.2f,5.0f); glVertex2f(12.9f,5.5f);
    glVertex2f(14.0f,5.0f); glVertex2f(13.7f,5.5f);
    glVertex2f(14.8f,5.0f); glVertex2f(14.5f,5.5f);
    glVertex2f(15.5f,5.0f); glVertex2f(15.2f,5.5f);
    glVertex2f(16.3f,5.0f); glVertex2f(16.0f,5.5f);
    glVertex2f(17.1f,5.0f); glVertex2f(16.8f,5.5f);
    glVertex2f(17.9f,5.0f); glVertex2f(17.6f,5.5f);
    glVertex2f(18.7f,5.0f); glVertex2f(18.4f,5.5f);
    glVertex2f(19.4f,5.0f); glVertex2f(19.1f,5.5f);
    glVertex2f(0.3f,5.0f); glVertex2f(0.6f,5.5f);
    glVertex2f(1.0f,5.0f); glVertex2f(1.3f,5.5f);
    glVertex2f(1.8f,5.0f); glVertex2f(2.1f,5.5f);
    glVertex2f(2.6f,5.0f); glVertex2f(2.9f,5.5f);
    glVertex2f(3.3f,5.0f); glVertex2f(3.6f,5.5f);
    glVertex2f(4.1f,5.0f); glVertex2f(4.4f,5.5f);
    glVertex2f(4.9f,5.0f); glVertex2f(5.2f,5.5f);
    glVertex2f(5.7f,5.0f); glVertex2f(6.0f,5.5f);
    glVertex2f(6.5f,5.0f); glVertex2f(6.8f,5.5f);
    glVertex2f(7.3f,5.0f); glVertex2f(7.6f,5.5f);
    glVertex2f(8.1f,5.0f); glVertex2f(8.4f,5.5f);
    glVertex2f(8.9f,5.0f); glVertex2f(9.2f,5.5f);
    glVertex2f(9.7f,5.0f); glVertex2f(10.0f,5.5f);
    glVertex2f(10.5f,5.0f); glVertex2f(10.8f,5.5f);
    glVertex2f(11.3f,5.0f); glVertex2f(11.6f,5.5f);
    glVertex2f(12.1f,5.0f); glVertex2f(12.4f,5.5f);
    glVertex2f(12.9f,5.0f); glVertex2f(13.2f,5.5f);
    glVertex2f(13.7f,5.0f); glVertex2f(14.0f,5.5f);
    glVertex2f(14.5f,5.0f); glVertex2f(14.8f,5.5f);
    glVertex2f(15.2f,5.0f); glVertex2f(15.5f,5.5f);
    glVertex2f(16.0f,5.0f); glVertex2f(16.3f,5.5f);
    glVertex2f(16.8f,5.0f); glVertex2f(17.1f,5.5f);
    glVertex2f(17.6f,5.0f); glVertex2f(17.9f,5.5f);
    glVertex2f(18.4f,5.0f); glVertex2f(18.7f,5.5f);
    glVertex2f(19.1f,5.0f); glVertex2f(19.4f,5.5f);
    glVertex2f(0.7f,7.0f); glVertex2f(0.4f,7.5f);
    glVertex2f(1.4f,7.0f); glVertex2f(1.1f,7.5f);
    glVertex2f(2.2f,7.0f); glVertex2f(1.9f,7.5f);
    glVertex2f(3.0f,7.0f); glVertex2f(2.7f,7.5f);
    glVertex2f(3.8f,7.0f); glVertex2f(3.5f,7.5f);
    glVertex2f(4.6f,7.0f); glVertex2f(4.3f,7.5f);
    glVertex2f(5.4f,7.0f); glVertex2f(5.1f,7.5f);
    glVertex2f(6.2f,7.0f); glVertex2f(5.9f,7.5f);
    glVertex2f(7.0f,7.0f); glVertex2f(6.7f,7.5f);
    glVertex2f(7.8f,7.0f); glVertex2f(7.5f,7.5f);
    glVertex2f(8.5f,7.0f); glVertex2f(8.2f,7.5f);
    glVertex2f(9.3f,7.0f); glVertex2f(9.0f,7.5f);
    glVertex2f(10.1f,7.0f); glVertex2f(9.8f,7.5f);
    glVertex2f(10.9f,7.0f); glVertex2f(10.6f,7.5f);
    glVertex2f(11.7f,7.0f); glVertex2f(11.4f,7.5f);
    glVertex2f(12.5f,7.0f); glVertex2f(12.2f,7.5f);
    glVertex2f(13.2f,7.0f); glVertex2f(12.9f,7.5f);
    glVertex2f(14.0f,7.0f); glVertex2f(13.7f,7.5f);
    glVertex2f(14.8f,7.0f); glVertex2f(14.5f,7.5f);
    glVertex2f(15.6f,7.0f); glVertex2f(15.3f,7.5f);
    glVertex2f(16.4f,7.0f); glVertex2f(16.1f,7.5f);
    glVertex2f(17.2f,7.0f); glVertex2f(16.9f,7.5f);
    glVertex2f(17.9f,7.0f); glVertex2f(17.6f,7.5f);
    glVertex2f(18.7f,7.0f); glVertex2f(18.4f,7.5f);
    glVertex2f(19.5f,7.0f); glVertex2f(19.2f,7.5f);
    glVertex2f(0.4f,7.0f); glVertex2f(0.7f,7.5f);
    glVertex2f(1.1f,7.0f); glVertex2f(1.4f,7.5f);
    glVertex2f(1.9f,7.0f); glVertex2f(2.2f,7.5f);
    glVertex2f(2.7f,7.0f); glVertex2f(3.0f,7.5f);
    glVertex2f(3.5f,7.0f); glVertex2f(3.8f,7.5f);
    glVertex2f(4.3f,7.0f); glVertex2f(4.6f,7.5f);
    glVertex2f(5.1f,7.0f); glVertex2f(5.4f,7.5f);
    glVertex2f(5.9f,7.0f); glVertex2f(6.2f,7.5f);
    glVertex2f(6.7f,7.0f); glVertex2f(7.0f,7.5f);
    glVertex2f(7.5f,7.0f); glVertex2f(7.8f,7.5f);
    glVertex2f(8.2f,7.0f); glVertex2f(8.5f,7.5f);
    glVertex2f(9.0f,7.0f); glVertex2f(9.3f,7.5f);
    glVertex2f(9.8f,7.0f); glVertex2f(10.1f,7.5f);
    glVertex2f(10.6f,7.0f); glVertex2f(10.9f,7.5f);
    glVertex2f(11.4f,7.0f); glVertex2f(11.7f,7.5f);
    glVertex2f(12.2f,7.0f); glVertex2f(12.5f,7.5f);
    glVertex2f(12.9f,7.0f); glVertex2f(13.2f,7.5f);
    glVertex2f(13.7f,7.0f); glVertex2f(14.0f,7.5f);
    glVertex2f(14.5f,7.0f); glVertex2f(14.8f,7.5f);
    glVertex2f(15.3f,7.0f); glVertex2f(15.6f,7.5f);
    glVertex2f(16.1f,7.0f); glVertex2f(16.4f,7.5f);
    glVertex2f(16.9f,7.0f); glVertex2f(17.2f,7.5f);
    glVertex2f(17.6f,7.0f); glVertex2f(17.9f,7.5f);
    glVertex2f(18.4f,7.0f); glVertex2f(18.7f,7.5f);
    glVertex2f(19.2f,7.0f); glVertex2f(19.5f,7.5f);
    glVertex2f(0.6f,9.0f); glVertex2f(0.3f,9.5f);
    glVertex2f(1.3f,9.0f); glVertex2f(1.0f,9.5f);
    glVertex2f(2.1f,9.0f); glVertex2f(1.8f,9.5f);
    glVertex2f(2.8f,9.0f); glVertex2f(2.5f,9.5f);
    glVertex2f(3.6f,9.0f); glVertex2f(3.3f,9.5f);
    glVertex2f(4.4f,9.0f); glVertex2f(4.1f,9.5f);
    glVertex2f(5.2f,9.0f); glVertex2f(4.9f,9.5f);
    glVertex2f(5.9f,9.0f); glVertex2f(5.6f,9.5f);
    glVertex2f(6.7f,9.0f); glVertex2f(6.4f,9.5f);
    glVertex2f(7.5f,9.0f); glVertex2f(7.2f,9.5f);
    glVertex2f(8.3f,9.0f); glVertex2f(8.0f,9.5f);
    glVertex2f(9.1f,9.0f); glVertex2f(8.8f,9.5f);
    glVertex2f(9.9f,9.0f); glVertex2f(9.6f,9.5f);
    glVertex2f(10.6f,9.0f); glVertex2f(10.3f,9.5f);
    glVertex2f(11.4f,9.0f); glVertex2f(11.1f,9.5f);
    glVertex2f(12.2f,9.0f); glVertex2f(11.9f,9.5f);
    glVertex2f(13.0f,9.0f); glVertex2f(12.7f,9.5f);
    glVertex2f(13.7f,9.0f); glVertex2f(13.4f,9.5f);
    glVertex2f(14.5f,9.0f); glVertex2f(14.2f,9.5f);
    glVertex2f(15.3f,9.0f); glVertex2f(15.0f,9.5f);
    glVertex2f(16.1f,9.0f); glVertex2f(15.8f,9.5f);
    glVertex2f(16.8f,9.0f); glVertex2f(16.5f,9.5f);
    glVertex2f(17.6f,9.0f); glVertex2f(17.3f,9.5f);
    glVertex2f(18.4f,9.0f); glVertex2f(18.1f,9.5f);
    glVertex2f(19.2f,9.0f); glVertex2f(18.9f,9.5f);
    glVertex2f(19.9f,9.0f); glVertex2f(19.6f,9.5f);
    glVertex2f(0.3f,9.0f); glVertex2f(0.6f,9.5f);
    glVertex2f(1.0f,9.0f); glVertex2f(1.3f,9.5f);
    glVertex2f(1.8f,9.0f); glVertex2f(2.1f,9.5f);
    glVertex2f(2.5f,9.0f); glVertex2f(2.8f,9.5f);
    glVertex2f(3.3f,9.0f); glVertex2f(3.6f,9.5f);
    glVertex2f(4.1f,9.0f); glVertex2f(4.4f,9.5f);
    glVertex2f(4.9f,9.0f); glVertex2f(5.2f,9.5f);
    glVertex2f(5.6f,9.0f); glVertex2f(5.9f,9.5f);
    glVertex2f(6.4f,9.0f); glVertex2f(6.7f,9.5f);
    glVertex2f(7.2f,9.0f); glVertex2f(7.5f,9.5f);
    glVertex2f(8.0f,9.0f); glVertex2f(8.3f,9.5f);
    glVertex2f(8.8f,9.0f); glVertex2f(9.1f,9.5f);
    glVertex2f(9.6f,9.0f); glVertex2f(9.9f,9.5f);
    glVertex2f(10.3f,9.0f); glVertex2f(10.6f,9.5f);
    glVertex2f(11.1f,9.0f); glVertex2f(11.4f,9.5f);
    glVertex2f(11.9f,9.0f); glVertex2f(12.2f,9.5f);
    glVertex2f(12.7f,9.0f); glVertex2f(13.0f,9.5f);
    glVertex2f(13.4f,9.0f); glVertex2f(13.7f,9.5f);
    glVertex2f(14.2f,9.0f); glVertex2f(14.5f,9.5f);
    glVertex2f(15.0f,9.0f); glVertex2f(15.3f,9.5f);
    glVertex2f(15.8f,9.0f); glVertex2f(16.1f,9.5f);
    glVertex2f(16.5f,9.0f); glVertex2f(16.8f,9.5f);
    glVertex2f(17.3f,9.0f); glVertex2f(17.6f,9.5f);
    glVertex2f(18.1f,9.0f); glVertex2f(18.4f,9.5f);
    glVertex2f(18.9f,9.0f); glVertex2f(19.2f,9.5f);
    glVertex2f(19.6f,9.0f); glVertex2f(19.9f,9.5f);
    glVertex2f(0.7f,11.0f); glVertex2f(0.4f,11.5f);
    glVertex2f(1.4f,11.0f); glVertex2f(1.1f,11.5f);
    glVertex2f(2.2f,11.0f); glVertex2f(1.9f,11.5f);
    glVertex2f(3.0f,11.0f); glVertex2f(2.7f,11.5f);
    glVertex2f(3.8f,11.0f); glVertex2f(3.5f,11.5f);
    glVertex2f(4.5f,11.0f); glVertex2f(4.2f,11.5f);
    glVertex2f(5.3f,11.0f); glVertex2f(5.0f,11.5f);
    glVertex2f(6.1f,11.0f); glVertex2f(5.8f,11.5f);
    glVertex2f(6.9f,11.0f); glVertex2f(6.6f,11.5f);
    glVertex2f(7.7f,11.0f); glVertex2f(7.4f,11.5f);
    glVertex2f(8.5f,11.0f); glVertex2f(8.2f,11.5f);
    glVertex2f(9.3f,11.0f); glVertex2f(9.0f,11.5f);
    glVertex2f(10.1f,11.0f); glVertex2f(9.8f,11.5f);
    glVertex2f(10.9f,11.0f); glVertex2f(10.6f,11.5f);
    glVertex2f(11.7f,11.0f); glVertex2f(11.4f,11.5f);
    glVertex2f(12.5f,11.0f); glVertex2f(12.2f,11.5f);
    glVertex2f(13.2f,11.0f); glVertex2f(12.9f,11.5f);
    glVertex2f(14.0f,11.0f); glVertex2f(13.7f,11.5f);
    glVertex2f(14.8f,11.0f); glVertex2f(14.5f,11.5f);
    glVertex2f(15.6f,11.0f); glVertex2f(15.3f,11.5f);
    glVertex2f(16.4f,11.0f); glVertex2f(16.1f,11.5f);
    glVertex2f(17.1f,11.0f); glVertex2f(16.8f,11.5f);
    glVertex2f(17.9f,11.0f); glVertex2f(17.6f,11.5f);
    glVertex2f(18.7f,11.0f); glVertex2f(18.4f,11.5f);
    glVertex2f(19.5f,11.0f); glVertex2f(19.2f,11.5f);
    glVertex2f(0.4f,11.0f); glVertex2f(0.7f,11.5f);
    glVertex2f(1.1f,11.0f); glVertex2f(1.4f,11.5f);
    glVertex2f(1.9f,11.0f); glVertex2f(2.2f,11.5f);
    glVertex2f(2.7f,11.0f); glVertex2f(3.0f,11.5f);
    glVertex2f(3.5f,11.0f); glVertex2f(3.8f,11.5f);
    glVertex2f(4.2f,11.0f); glVertex2f(4.5f,11.5f);
    glVertex2f(5.0f,11.0f); glVertex2f(5.3f,11.5f);
    glVertex2f(5.8f,11.0f); glVertex2f(6.1f,11.5f);
    glVertex2f(6.6f,11.0f); glVertex2f(6.9f,11.5f);
    glVertex2f(7.4f,11.0f); glVertex2f(7.7f,11.5f);
    glVertex2f(8.2f,11.0f); glVertex2f(8.5f,11.5f);
    glVertex2f(9.0f,11.0f); glVertex2f(9.3f,11.5f);
    glVertex2f(9.8f,11.0f); glVertex2f(10.1f,11.5f);
    glVertex2f(10.6f,11.0f); glVertex2f(10.9f,11.5f);
    glVertex2f(11.4f,11.0f); glVertex2f(11.7f,11.5f);
    glVertex2f(12.2f,11.0f); glVertex2f(12.5f,11.5f);
    glVertex2f(12.9f,11.0f); glVertex2f(13.2f,11.5f);
    glVertex2f(13.7f,11.0f); glVertex2f(14.0f,11.5f);
    glVertex2f(14.5f,11.0f); glVertex2f(14.8f,11.5f);
    glVertex2f(15.3f,11.0f); glVertex2f(15.6f,11.5f);
    glVertex2f(16.1f,11.0f); glVertex2f(16.4f,11.5f);
    glVertex2f(16.8f,11.0f); glVertex2f(17.1f,11.5f);
    glVertex2f(17.6f,11.0f); glVertex2f(17.9f,11.5f);
    glVertex2f(18.4f,11.0f); glVertex2f(18.7f,11.5f);
    glVertex2f(19.2f,11.0f); glVertex2f(19.5f,11.5f);
    glEnd();

//BundleGrass
    glColor3f(0.08f, 0.38f, 0.05f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glVertex2f(15.20f,0.0f); glVertex2f(15.20f,2.0f);
    glVertex2f(15.25f,0.0f); glVertex2f(15.55f,2.0f);
    glVertex2f(15.25f,0.0f); glVertex2f(14.95f,2.0f);
    glVertex2f(15.35f,0.0f); glVertex2f(15.75f,1.8f);
    glVertex2f(15.10f,0.0f); glVertex2f(14.70f,1.8f);
    glVertex2f(15.40f,0.0f); glVertex2f(15.90f,1.5f);
    glVertex2f(15.05f,0.0f); glVertex2f(14.55f,1.5f);
    glVertex2f(16.20f,0.0f); glVertex2f(16.20f,2.2f);
    glVertex2f(16.25f,0.0f); glVertex2f(16.55f,2.2f);
    glVertex2f(16.25f,0.0f); glVertex2f(15.95f,2.2f);
    glVertex2f(16.35f,0.0f); glVertex2f(16.75f,2.0f);
    glVertex2f(16.10f,0.0f); glVertex2f(15.70f,2.0f);
    glVertex2f(16.40f,0.0f); glVertex2f(16.90f,1.8f);
    glVertex2f(16.05f,0.0f); glVertex2f(15.55f,1.8f);
    glVertex2f(17.20f,0.0f); glVertex2f(17.20f,2.0f);
    glVertex2f(17.25f,0.0f); glVertex2f(17.55f,2.0f);
    glVertex2f(17.25f,0.0f); glVertex2f(16.95f,2.0f);
    glVertex2f(17.35f,0.0f); glVertex2f(17.75f,1.8f);
    glVertex2f(17.10f,0.0f); glVertex2f(16.70f,1.8f);
    glVertex2f(17.40f,0.0f); glVertex2f(17.90f,1.5f);
    glVertex2f(17.05f,0.0f); glVertex2f(16.55f,1.5f);
    glVertex2f(18.20f,0.0f); glVertex2f(18.20f,2.2f);
    glVertex2f(18.25f,0.0f); glVertex2f(18.55f,2.2f);
    glVertex2f(18.25f,0.0f); glVertex2f(17.95f,2.2f);
    glVertex2f(18.35f,0.0f); glVertex2f(18.75f,2.0f);
    glVertex2f(18.10f,0.0f); glVertex2f(17.70f,2.0f);
    glVertex2f(18.40f,0.0f); glVertex2f(18.90f,1.8f);
    glVertex2f(18.05f,0.0f); glVertex2f(17.55f,1.8f);
    glVertex2f(19.20f,0.0f); glVertex2f(19.20f,2.0f);
    glVertex2f(19.25f,0.0f); glVertex2f(19.55f,2.0f);
    glVertex2f(19.25f,0.0f); glVertex2f(18.95f,2.0f);
    glVertex2f(19.35f,0.0f); glVertex2f(19.75f,1.8f);
    glVertex2f(19.10f,0.0f); glVertex2f(18.70f,1.8f);
    glVertex2f(19.40f,0.0f); glVertex2f(19.90f,1.5f);
    glVertex2f(19.05f,0.0f); glVertex2f(18.55f,1.5f);
    glVertex2f(15.50f,1.5f); glVertex2f(15.50f,3.5f);
    glVertex2f(15.55f,1.5f); glVertex2f(15.85f,3.5f);
    glVertex2f(15.55f,1.5f); glVertex2f(15.25f,3.5f);
    glVertex2f(15.65f,1.5f); glVertex2f(16.05f,3.2f);
    glVertex2f(15.40f,1.5f); glVertex2f(15.00f,3.2f);
    glVertex2f(15.70f,1.5f); glVertex2f(16.20f,3.0f);
    glVertex2f(15.35f,1.5f); glVertex2f(14.85f,3.0f);
    glVertex2f(16.80f,1.2f); glVertex2f(16.80f,3.2f);
    glVertex2f(16.85f,1.2f); glVertex2f(17.15f,3.2f);
    glVertex2f(16.85f,1.2f); glVertex2f(16.55f,3.2f);
    glVertex2f(16.95f,1.2f); glVertex2f(17.35f,3.0f);
    glVertex2f(16.70f,1.2f); glVertex2f(16.30f,3.0f);
    glVertex2f(17.00f,1.2f); glVertex2f(17.50f,2.8f);
    glVertex2f(16.65f,1.2f); glVertex2f(16.15f,2.8f);
    glVertex2f(18.00f,1.5f); glVertex2f(18.00f,3.5f);
    glVertex2f(18.05f,1.5f); glVertex2f(18.35f,3.5f);
    glVertex2f(18.05f,1.5f); glVertex2f(17.75f,3.5f);
    glVertex2f(18.15f,1.5f); glVertex2f(18.55f,3.2f);
    glVertex2f(17.95f,1.5f); glVertex2f(17.55f,3.2f);
    glVertex2f(18.20f,1.5f); glVertex2f(18.70f,3.0f);
    glVertex2f(17.90f,1.5f); glVertex2f(17.40f,3.0f);
    glVertex2f(19.50f,1.2f); glVertex2f(19.50f,3.2f);
    glVertex2f(19.55f,1.2f); glVertex2f(19.85f,3.2f);
    glVertex2f(19.55f,1.2f); glVertex2f(19.25f,3.2f);
    glVertex2f(19.65f,1.2f); glVertex2f(19.98f,3.0f);
    glVertex2f(19.40f,1.2f); glVertex2f(19.00f,3.0f);
    glVertex2f(19.70f,1.2f); glVertex2f(19.98f,2.8f);
    glVertex2f(19.35f,1.2f); glVertex2f(18.85f,2.8f);
    glVertex2f(15.80f,2.8f); glVertex2f(15.80f,4.6f);
    glVertex2f(15.85f,2.8f); glVertex2f(16.15f,4.6f);
    glVertex2f(15.85f,2.8f); glVertex2f(15.55f,4.6f);
    glVertex2f(15.95f,2.8f); glVertex2f(16.35f,4.3f);
    glVertex2f(15.70f,2.8f); glVertex2f(15.30f,4.3f);
    glVertex2f(16.00f,2.8f); glVertex2f(16.50f,4.0f);
    glVertex2f(15.65f,2.8f); glVertex2f(15.15f,4.0f);
    glVertex2f(17.20f,2.5f); glVertex2f(17.20f,4.5f);
    glVertex2f(17.25f,2.5f); glVertex2f(17.55f,4.5f);
    glVertex2f(17.25f,2.5f); glVertex2f(16.95f,4.5f);
    glVertex2f(17.35f,2.5f); glVertex2f(17.75f,4.2f);
    glVertex2f(17.10f,2.5f); glVertex2f(16.70f,4.2f);
    glVertex2f(17.40f,2.5f); glVertex2f(17.90f,4.0f);
    glVertex2f(17.05f,2.5f); glVertex2f(16.55f,4.0f);
    glVertex2f(18.80f,2.8f); glVertex2f(18.80f,4.8f);
    glVertex2f(18.85f,2.8f); glVertex2f(19.15f,4.8f);
    glVertex2f(18.85f,2.8f); glVertex2f(18.55f,4.8f);
    glVertex2f(18.95f,2.8f); glVertex2f(19.35f,4.5f);
    glVertex2f(18.70f,2.8f); glVertex2f(18.30f,4.5f);
    glVertex2f(19.00f,2.8f); glVertex2f(19.50f,4.2f);
    glVertex2f(18.65f,2.8f); glVertex2f(18.15f,4.2f);
    glEnd();
    glColor3f(0.38f, 0.78f, 0.18f);
    glLineWidth(0.5f);
    glBegin(GL_LINES);
    glVertex2f(15.20f,0.0f); glVertex2f(15.20f,1.80f);
    glVertex2f(16.20f,0.0f); glVertex2f(16.20f,2.00f);
    glVertex2f(17.20f,0.0f); glVertex2f(17.20f,1.80f);
    glVertex2f(18.20f,0.0f); glVertex2f(18.20f,2.00f);
    glVertex2f(19.20f,0.0f); glVertex2f(19.20f,1.80f);
    glVertex2f(15.50f,1.5f); glVertex2f(15.50f,3.30f);
    glVertex2f(16.80f,1.2f); glVertex2f(16.80f,3.00f);
    glVertex2f(18.00f,1.5f); glVertex2f(18.00f,3.30f);
    glVertex2f(19.50f,1.2f); glVertex2f(19.50f,3.00f);
    glVertex2f(15.80f,2.8f); glVertex2f(15.80f,4.40f);
    glVertex2f(17.20f,2.5f); glVertex2f(17.20f,4.30f);
    glVertex2f(18.80f,2.8f); glVertex2f(18.80f,4.60f);
    glEnd();

//TurbineTower
    glColor3f(0.75f, 0.75f, 0.75f);
    glBegin(GL_QUADS);
    glVertex2f(7.5f,12); glVertex2f(7.5f,13);
    glVertex2f(8.5f,13); glVertex2f(8.5f,12);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    glVertex2f(7.5f,12.25f); glVertex2f(8.5f,12.25f);
    glVertex2f(7.5f,12.50f); glVertex2f(8.5f,12.50f);
    glVertex2f(7.5f,12.75f); glVertex2f(8.5f,12.75f);
    glVertex2f(7.75f,12); glVertex2f(7.75f,13);
    glVertex2f(8.00f,12); glVertex2f(8.00f,13);
    glVertex2f(8.25f,12); glVertex2f(8.25f,13);
    glEnd();
    glColor3f(0.55f,0.55f,0.55f);
    glBegin(GL_QUADS);
    glVertex2f(7.7f,13); glVertex2f(7.7f,14.4f);
    glVertex2f(8.3f,14.4f); glVertex2f(8.3f,13);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    glVertex2f(7.7f,13.47f); glVertex2f(8.3f,13.47f);
    glVertex2f(7.7f,13.93f); glVertex2f(8.3f,13.93f);
    glVertex2f(7.90f,13); glVertex2f(7.90f,14.4f);
    glVertex2f(8.10f,13); glVertex2f(8.10f,14.4f);
    glEnd();
    glColor3f(0.35f,0.35f,0.35f);
    glBegin(GL_QUADS);
    glVertex2f(7.9f,14.4f); glVertex2f(7.9f,16);
    glVertex2f(8.1f,16); glVertex2f(8.1f,14.4f);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    glVertex2f(7.9f,15.20f); glVertex2f(8.1f,15.20f);
    glVertex2f(8.00f,14.4f); glVertex2f(8.00f,16);
    glEnd();

//Turbine midpoint circle
    float tx = 8, ty = 16, tr = 0.5f;
    float x3 = 0, y3 = tr;
    float d3 = 1 - tr;
    glColor3f(1.0f,1.0f,1.0f);
    glPointSize(3);
    glBegin(GL_POINTS);
    while(x3 <= y3)
    {
        glVertex2f(tx+x3, ty+y3); glVertex2f(tx-x3, ty+y3);
        glVertex2f(tx+x3, ty-y3); glVertex2f(tx-x3, ty-y3);
        glVertex2f(tx+y3, ty+x3); glVertex2f(tx-y3, ty+x3);
        glVertex2f(tx+y3, ty-x3); glVertex2f(tx-y3, ty-x3);
        if(d3 < 0) { d3 = d3+(2*x3)+3; }
        else       { d3 = d3+(2*x3)-(2*y3)+5; y3-=0.01f; }
        x3+=0.01f;
    }
    glEnd();
    glColor3f(1.0f,0.0f,0.0f);
    glPointSize(10);
    glBegin(GL_POINTS);
    glVertex2f(tx, ty);
    glEnd();

//TurbineFan
    float tx1 = 8, ty1 = 16;
    glPushMatrix();
    glTranslatef(tx1, ty1, 0);
    glRotatef(fanAngle, 0, 0, 1);
    glTranslatef(-tx1, -ty1, 0);

    glColor3f(0.28f,0.30f,0.35f);
    glBegin(GL_POLYGON);
    glVertex2f(tx1,ty1+0.20f); glVertex2f(tx1-0.08f,ty1+0.40f);
    glVertex2f(tx1-0.40f,ty1+1.20f); glVertex2f(tx1-0.20f,ty1+1.60f);
    glVertex2f(tx1,ty1+1.70f); glVertex2f(tx1+0.20f,ty1+1.60f);
    glVertex2f(tx1+0.40f,ty1+1.20f); glVertex2f(tx1+0.08f,ty1+0.40f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(tx1,ty1-0.20f); glVertex2f(tx1+0.08f,ty1-0.40f);
    glVertex2f(tx1+0.40f,ty1-1.20f); glVertex2f(tx1+0.20f,ty1-1.60f);
    glVertex2f(tx1,ty1-1.70f); glVertex2f(tx1-0.20f,ty1-1.60f);
    glVertex2f(tx1-0.40f,ty1-1.20f); glVertex2f(tx1-0.08f,ty1-0.40f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(tx1-0.20f,ty1); glVertex2f(tx1-0.40f,ty1-0.08f);
    glVertex2f(tx1-1.20f,ty1-0.40f); glVertex2f(tx1-1.60f,ty1-0.20f);
    glVertex2f(tx1-1.70f,ty1); glVertex2f(tx1-1.60f,ty1+0.20f);
    glVertex2f(tx1-1.20f,ty1+0.40f); glVertex2f(tx1-0.40f,ty1+0.08f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(tx1+0.20f,ty1); glVertex2f(tx1+0.40f,ty1+0.08f);
    glVertex2f(tx1+1.20f,ty1+0.40f); glVertex2f(tx1+1.60f,ty1+0.20f);
    glVertex2f(tx1+1.70f,ty1); glVertex2f(tx1+1.60f,ty1-0.20f);
    glVertex2f(tx1+1.20f,ty1-0.40f); glVertex2f(tx1+0.40f,ty1-0.08f);
    glEnd();
    glColor3f(0.18f,0.20f,0.25f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(tx1,ty1+0.20f); glVertex2f(tx1-0.08f,ty1+0.40f);
    glVertex2f(tx1-0.40f,ty1+1.20f); glVertex2f(tx1-0.20f,ty1+1.60f);
    glVertex2f(tx1,ty1+1.70f); glVertex2f(tx1+0.20f,ty1+1.60f);
    glVertex2f(tx1+0.40f,ty1+1.20f); glVertex2f(tx1+0.08f,ty1+0.40f);
    glEnd();
    glBegin(GL_LINE_LOOP);
    glVertex2f(tx1,ty1-0.20f); glVertex2f(tx1+0.08f,ty1-0.40f);
    glVertex2f(tx1+0.40f,ty1-1.20f); glVertex2f(tx1+0.20f,ty1-1.60f);
    glVertex2f(tx1,ty1-1.70f); glVertex2f(tx1-0.20f,ty1-1.60f);
    glVertex2f(tx1-0.40f,ty1-1.20f); glVertex2f(tx1-0.08f,ty1-0.40f);
    glEnd();
    glBegin(GL_LINE_LOOP);
    glVertex2f(tx1-0.20f,ty1); glVertex2f(tx1-0.40f,ty1-0.08f);
    glVertex2f(tx1-1.20f,ty1-0.40f); glVertex2f(tx1-1.60f,ty1-0.20f);
    glVertex2f(tx1-1.70f,ty1); glVertex2f(tx1-1.60f,ty1+0.20f);
    glVertex2f(tx1-1.20f,ty1+0.40f); glVertex2f(tx1-0.40f,ty1+0.08f);
    glEnd();
    glBegin(GL_LINE_LOOP);
    glVertex2f(tx1+0.20f,ty1); glVertex2f(tx1+0.40f,ty1+0.08f);
    glVertex2f(tx1+1.20f,ty1+0.40f); glVertex2f(tx1+1.60f,ty1+0.20f);
    glVertex2f(tx1+1.70f,ty1); glVertex2f(tx1+1.60f,ty1-0.20f);
    glVertex2f(tx1+1.20f,ty1-0.40f); glVertex2f(tx1+0.40f,ty1-0.08f);
    glEnd();
    glPopMatrix();

//Flowers
    float fxf[] = {
         0.8f,  2.2f,  3.8f,  5.2f,  6.8f,  8.2f,  9.8f, 11.2f,
        12.8f, 14.2f, 15.8f, 17.2f, 18.8f,  1.5f,  4.5f,  7.5f,
        10.5f, 13.5f, 16.5f, 19.5f,  0.5f,  3.0f,  6.0f,  9.0f,
        12.0f, 15.0f, 18.0f,  2.0f,  5.0f,  8.0f, 11.0f, 14.0f
    };
    float fyf[] = {
         0.8f,  1.5f,  0.6f,  2.0f,  1.2f,  0.5f,  1.8f,  1.0f,
         0.7f,  1.4f,  0.9f,  1.6f,  0.8f,  2.2f,  1.5f,  1.8f,
         3.5f,  4.2f,  3.0f,  4.8f,  3.8f,  4.0f,  3.2f,  4.5f,
         3.6f,  4.4f,  3.2f,  4.8f,  6.5f,  7.2f,  6.0f,  7.8f
    };
    int fcf[] = {
        0,1,2,3,0,1,2,3,1,2,3,0,1,2,3,0,
        2,3,0,1,2,3,0,1,3,0,1,2,3,0,1,2
    };
    int numF = 32;
    for(int i = 0; i < numF; i++)
    {
        float cxf = fxf[i], cyf = fyf[i];
        glColor3f(0.12f, 0.50f, 0.08f);
        glBegin(GL_TRIANGLES);
        glVertex2f(cxf, cyf-0.35f); glVertex2f(cxf-0.30f, cyf-0.48f); glVertex2f(cxf, cyf-0.55f);
        glEnd();
        glBegin(GL_TRIANGLES);
        glVertex2f(cxf, cyf-0.45f); glVertex2f(cxf+0.30f, cyf-0.58f); glVertex2f(cxf, cyf-0.65f);
        glEnd();
        float pr, pg, pb;
        if(fcf[i]==0)      {pr=0.95f;pg=0.10f;pb=0.10f;}
        else if(fcf[i]==1) {pr=1.00f;pg=1.00f;pb=1.00f;}
        else if(fcf[i]==2) {pr=1.00f;pg=0.90f;pb=0.10f;}
        else               {pr=1.00f;pg=0.45f;pb=0.75f;}
        float pr2=0.20f, pd=0.20f;
        for(int p=0;p<5;p++)
        {
            float a=p*72*3.1416f/180;
            float px2=cxf+pd*cos(a), py2=cyf+pd*sin(a);
            glColor3f(pr,pg,pb);
            glBegin(GL_POLYGON);
            for(int j=0;j<360;j++){float aa=j*3.1416f/180; glVertex2f(px2+pr2*cos(aa),py2+pr2*sin(aa));}
            glEnd();
        }
        glColor3f(1.0f,0.85f,0.10f);
        glBegin(GL_POLYGON);
        for(int j=0;j<360;j++){float a=j*3.1416f/180; glVertex2f(cxf+0.10f*cos(a),cyf+0.10f*sin(a));}
        glEnd();
    }

//House
    glColor3f(1.0f,0.95f,0.85f);
    glBegin(GL_QUADS);
    glVertex2f(13,10); glVertex2f(16,10); glVertex2f(16,7); glVertex2f(13,7);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); glLineWidth(1);
    glBegin(GL_LINE_LOOP);
    glVertex2f(13,10); glVertex2f(16,10); glVertex2f(16,7); glVertex2f(13,7);
    glEnd();
    glColor3f(0.1f,0.5f,1.0f);
    glBegin(GL_QUADS);
    glVertex2f(13.3f,8.4f); glVertex2f(14.2f,8.4f); glVertex2f(14.2f,9.3f); glVertex2f(13.3f,9.3f);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(13.3f,8.4f); glVertex2f(14.2f,8.4f); glVertex2f(14.2f,9.3f); glVertex2f(13.3f,9.3f);
    glEnd();
    glBegin(GL_LINES);
    glVertex2f(13.75f,8.4f); glVertex2f(13.75f,9.3f);
    glVertex2f(13.3f,8.85f); glVertex2f(14.2f,8.85f);
    glEnd();
    glColor3f(0.1f,0.5f,1.0f);
    glBegin(GL_QUADS);
    glVertex2f(14.8f,8.4f); glVertex2f(15.7f,8.4f); glVertex2f(15.7f,9.3f); glVertex2f(14.8f,9.3f);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(14.8f,8.4f); glVertex2f(15.7f,8.4f); glVertex2f(15.7f,9.3f); glVertex2f(14.8f,9.3f);
    glEnd();
    glBegin(GL_LINES);
    glVertex2f(15.25f,8.4f); glVertex2f(15.25f,9.3f);
    glVertex2f(14.8f,8.85f); glVertex2f(15.7f,8.85f);
    glEnd();
    glColor3f(1.0f,0.95f,0.85f);
    glBegin(GL_QUADS);
    glVertex2f(11,10); glVertex2f(13,10); glVertex2f(13,7); glVertex2f(11,7);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(11,10); glVertex2f(13,10); glVertex2f(13,7); glVertex2f(11,7);
    glEnd();
    glColor3f(0.5f,0.25f,0.0f);
    glBegin(GL_QUADS);
    glVertex2f(11.7f,7); glVertex2f(12.3f,7); glVertex2f(12.3f,9); glVertex2f(11.7f,9);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(11.7f,7); glVertex2f(12.3f,7); glVertex2f(12.3f,9); glVertex2f(11.7f,9);
    glEnd();
    glBegin(GL_LINES); glVertex2f(12.0f,7); glVertex2f(12.0f,9); glEnd();
    glPointSize(4); glBegin(GL_POINTS); glVertex2f(11.9f,8); glEnd();
    glColor3f(0.6f,0.0f,0.0f);
    glBegin(GL_TRIANGLES);
    glVertex2f(11,10); glVertex2f(12,11.5f); glVertex2f(13,10);
    glEnd();
    glColor3f(0.9f,0.0f,0.0f);
    glBegin(GL_QUADS);
    glVertex2f(12,11.5f); glVertex2f(15,11.5f); glVertex2f(16.2f,9.8f); glVertex2f(13,9.8f);
    glEnd();

//RoofLine DDA
    {
        float x1r=10.9f,y1r=10.0f,x2r=12.0f,y2r=11.5f;
        float dxr=x2r-x1r, dyr=y2r-y1r, mr=dyr/dxr;
        float xxr=x1r, yyr=y1r;
        glPointSize(5); glBegin(GL_POINTS);
        if(fabs(mr)<1){while(xxr<=x2r){glVertex2f(xxr,yyr);xxr+=0.01f;yyr+=mr*0.01f;}}
        else{while(yyr<=y2r){glVertex2f(xxr,yyr);yyr+=0.01f;xxr+=(1.0f/mr)*0.01f;}}
        glEnd();
    }

//Hut
    glColor3f(0.95f,0.55f,0.05f);
    glBegin(GL_QUADS);
    glVertex2f(16.55f,6.42f); glVertex2f(19.45f,6.42f);
    glVertex2f(19.45f,8.58f); glVertex2f(16.55f,8.58f);
    glEnd();
    glColor3f(0.88f,0.48f,0.02f);
    glBegin(GL_POLYGON);
    for(int i=0;i<360;i++){float a=i*3.1416f/180; glVertex2f(18.00f+1.45f*cos(a),6.42f+0.25f*sin(a));}
    glEnd();
    glBegin(GL_POLYGON);
    for(int i=0;i<360;i++){float a=i*3.1416f/180; glVertex2f(18.00f+1.45f*cos(a),8.58f+0.25f*sin(a));}
    glEnd();
    glColor3f(0.10f,0.06f,0.0f); glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(16.55f,6.42f); glVertex2f(19.45f,6.42f);
    glVertex2f(19.45f,8.58f); glVertex2f(16.55f,8.58f);
    glEnd();
    glColor3f(0.82f,0.63f,0.18f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(18.00f,10.50f);
    for(int i=0;i<=360;i++){float a=i*3.1416f/180; glVertex2f(18.00f+1.60f*cos(a),8.58f+0.32f*sin(a));}
    glEnd();
    glColor3f(0.58f,0.42f,0.08f); glLineWidth(1.0f);
    for(int i=0;i<=360;i+=18){float a=i*3.1416f/180; glBegin(GL_LINES); glVertex2f(18.00f,10.50f); glVertex2f(18.00f+1.60f*cos(a),8.58f+0.32f*sin(a)); glEnd();}
    glColor3f(0.10f,0.06f,0.0f); glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
    for(int i=0;i<360;i++){float a=i*3.1416f/180; glVertex2f(18.00f+1.60f*cos(a),8.58f+0.32f*sin(a));}
    glEnd();
    glColor3f(0.92f,0.75f,0.15f);
    glBegin(GL_POLYGON);
    for(int i=0;i<360;i++){float a=i*3.1416f/180; glVertex2f(18.00f+0.18f*cos(a),10.50f+0.18f*sin(a));}
    glEnd();
    glColor3f(0.42f,0.22f,0.05f);
    glBegin(GL_QUADS);
    glVertex2f(17.45f,6.42f); glVertex2f(17.92f,6.42f); glVertex2f(17.92f,7.60f); glVertex2f(17.45f,7.60f);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(18.07f,6.42f); glVertex2f(18.55f,6.42f); glVertex2f(18.55f,7.60f); glVertex2f(18.07f,7.60f);
    glEnd();

//River
    glColor3f(0,0,1);
    glBegin(GL_QUADS);
    glVertex2f(3,12); glVertex2f(5,12); glVertex2f(8,0); glVertex2f(0,0);
    glEnd();
    glColor3f(0.55f,0.75f,1.0f);
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    glVertex2f(3.6f,11.0f); glVertex2f(3.9f,11.0f);
    glVertex2f(3.2f,10.5f); glVertex2f(3.6f,10.5f);
    glVertex2f(3.8f,10.0f); glVertex2f(4.2f,10.0f);
    glVertex2f(3.0f, 9.5f); glVertex2f(3.5f, 9.5f);
    glVertex2f(3.8f, 9.0f); glVertex2f(4.3f, 9.0f);
    glVertex2f(2.5f, 8.5f); glVertex2f(3.1f, 8.5f);
    glVertex2f(3.3f, 8.2f); glVertex2f(3.9f, 8.2f);
    glVertex2f(4.2f, 8.0f); glVertex2f(4.8f, 8.0f);
    glVertex2f(2.0f, 7.5f); glVertex2f(2.7f, 7.5f);
    glVertex2f(3.0f, 7.2f); glVertex2f(3.8f, 7.2f);
    glVertex2f(4.5f, 7.0f); glVertex2f(5.2f, 7.0f);
    glVertex2f(1.5f, 6.5f); glVertex2f(2.3f, 6.5f);
    glVertex2f(2.8f, 6.3f); glVertex2f(3.6f, 6.3f);
    glVertex2f(3.8f, 6.0f); glVertex2f(4.6f, 6.0f);
    glVertex2f(5.0f, 6.2f); glVertex2f(5.7f, 6.2f);
    glVertex2f(2.5f, 5.3f); glVertex2f(3.4f, 5.3f);
    glVertex2f(3.8f, 5.0f); glVertex2f(4.8f, 5.0f);
    glVertex2f(5.2f, 5.2f); glVertex2f(6.0f, 5.2f);
    glVertex2f(1.8f, 4.4f); glVertex2f(2.8f, 4.4f);
    glVertex2f(3.2f, 4.1f); glVertex2f(4.2f, 4.1f);
    glVertex2f(4.6f, 4.3f); glVertex2f(5.5f, 4.3f);
    glVertex2f(5.8f, 4.0f); glVertex2f(6.6f, 4.0f);
    glVertex2f(1.7f, 3.4f); glVertex2f(2.8f, 3.4f);
    glVertex2f(3.2f, 3.1f); glVertex2f(4.3f, 3.1f);
    glVertex2f(4.7f, 3.3f); glVertex2f(5.7f, 3.3f);
    glVertex2f(6.0f, 3.0f); glVertex2f(6.9f, 3.0f);
    glVertex2f(1.5f, 2.4f); glVertex2f(2.6f, 2.4f);
    glVertex2f(2.9f, 2.1f); glVertex2f(4.0f, 2.1f);
    glVertex2f(4.3f, 2.3f); glVertex2f(5.4f, 2.3f);
    glVertex2f(5.6f, 2.0f); glVertex2f(6.5f, 2.0f);
    glVertex2f(6.7f, 2.2f); glVertex2f(7.4f, 2.2f);
    glVertex2f(1.5f, 1.4f); glVertex2f(2.6f, 1.4f);
    glVertex2f(3.0f, 1.1f); glVertex2f(4.1f, 1.1f);
    glVertex2f(4.4f, 1.3f); glVertex2f(5.5f, 1.3f);
    glVertex2f(5.7f, 1.0f); glVertex2f(6.6f, 1.0f);
    glVertex2f(6.8f, 1.2f); glVertex2f(7.5f, 1.2f);
    glEnd();
//River banks
    glColor3f(0.6f,0.6f,0.6f);
    glBegin(GL_QUADS);
    glVertex2f(0.0f, 0.0f); glVertex2f(3.0f,12.0f);
    glVertex2f(2.8f,12.0f); glVertex2f(0.5f, 0.0f);
    glEnd();
    glColor3f(0.55f,0.55f,0.55f);
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, 0.0f); glVertex2f(2.8f,12.0f);
    glVertex2f(3.0f,12.0f); glVertex2f(0.2f, 0.0f);
    glEnd();
    glColor3f(0.6f,0.6f,0.6f);
    glBegin(GL_QUADS);
    glVertex2f(5.0f,12.0f); glVertex2f(8.0f, 0.0f);
    glVertex2f(7.8f, 0.0f); glVertex2f(5.2f,12.0f);
    glEnd();
    glColor3f(0.55f,0.55f,0.55f);
    glBegin(GL_POLYGON);
    glVertex2f(5.0f,12.0f); glVertex2f(5.2f,12.0f);
    glVertex2f(8.3f, 0.0f); glVertex2f(8.0f, 0.0f);
    glEnd();

//Trees
    glColor3f(0.45f,0.24f,0.06f);
    glBegin(GL_QUADS);
    glVertex2f(6.25f,7.0f); glVertex2f(6.75f,7.0f); glVertex2f(6.65f,10.0f); glVertex2f(6.35f,10.0f);
    glEnd();
    glColor3f(0.25f,0.12f,0.02f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(6.25f,7.0f); glVertex2f(6.75f,7.0f); glVertex2f(6.65f,10.0f); glVertex2f(6.35f,10.0f);
    glEnd();
    glColor3f(0.08f,0.42f,0.05f);
    glBegin(GL_TRIANGLES); glVertex2f(5.2f,9.8f); glVertex2f(7.8f,9.8f); glVertex2f(6.5f,11.8f); glEnd();
    glColor3f(0.03f,0.22f,0.02f);
    glBegin(GL_LINE_LOOP); glVertex2f(5.2f,9.8f); glVertex2f(7.8f,9.8f); glVertex2f(6.5f,11.8f); glEnd();
    glColor3f(0.15f,0.55f,0.10f);
    glBegin(GL_TRIANGLES); glVertex2f(5.6f,10.5f); glVertex2f(7.4f,10.5f); glVertex2f(6.5f,11.8f); glEnd();
    glColor3f(0.10f,0.48f,0.06f);
    glBegin(GL_TRIANGLES); glVertex2f(5.5f,11.2f); glVertex2f(7.5f,11.2f); glVertex2f(6.5f,13.0f); glEnd();
    glColor3f(0.03f,0.22f,0.02f);
    glBegin(GL_LINE_LOOP); glVertex2f(5.5f,11.2f); glVertex2f(7.5f,11.2f); glVertex2f(6.5f,13.0f); glEnd();
    glColor3f(0.18f,0.60f,0.12f);
    glBegin(GL_TRIANGLES); glVertex2f(5.9f,11.8f); glVertex2f(7.1f,11.8f); glVertex2f(6.5f,13.0f); glEnd();
    glColor3f(0.12f,0.50f,0.08f);
    glBegin(GL_TRIANGLES); glVertex2f(6.1f,12.4f); glVertex2f(6.9f,12.4f); glVertex2f(6.5f,13.5f); glEnd();

    glColor3f(0.45f,0.24f,0.06f);
    glBegin(GL_QUADS);
    glVertex2f(9.25f,7.0f); glVertex2f(9.75f,7.0f); glVertex2f(9.65f,9.5f); glVertex2f(9.35f,9.5f);
    glEnd();
    glColor3f(0.08f,0.42f,0.05f);
    glBegin(GL_TRIANGLES); glVertex2f(8.3f,9.3f); glVertex2f(10.7f,9.3f); glVertex2f(9.5f,11.1f); glEnd();
    glColor3f(0.03f,0.22f,0.02f);
    glBegin(GL_LINE_LOOP); glVertex2f(8.3f,9.3f); glVertex2f(10.7f,9.3f); glVertex2f(9.5f,11.1f); glEnd();
    glColor3f(0.15f,0.55f,0.10f);
    glBegin(GL_TRIANGLES); glVertex2f(8.7f,9.9f); glVertex2f(10.3f,9.9f); glVertex2f(9.5f,11.1f); glEnd();
    glColor3f(0.10f,0.48f,0.06f);
    glBegin(GL_TRIANGLES); glVertex2f(8.6f,10.6f); glVertex2f(10.4f,10.6f); glVertex2f(9.5f,12.2f); glEnd();
    glColor3f(0.03f,0.22f,0.02f);
    glBegin(GL_LINE_LOOP); glVertex2f(8.6f,10.6f); glVertex2f(10.4f,10.6f); glVertex2f(9.5f,12.2f); glEnd();
    glColor3f(0.18f,0.60f,0.12f);
    glBegin(GL_TRIANGLES); glVertex2f(9.0f,11.2f); glVertex2f(10.0f,11.2f); glVertex2f(9.5f,12.2f); glEnd();
    glColor3f(0.12f,0.50f,0.08f);
    glBegin(GL_TRIANGLES); glVertex2f(8.9f,11.8f); glVertex2f(10.1f,11.8f); glVertex2f(9.5f,13.2f); glEnd();
    glColor3f(0.22f,0.65f,0.15f);
    glBegin(GL_TRIANGLES); glVertex2f(9.1f,12.3f); glVertex2f(9.9f,12.3f); glVertex2f(9.5f,13.2f); glEnd();

    glColor3f(0.45f,0.24f,0.06f);
    glBegin(GL_QUADS);
    glVertex2f(1.25f,7.0f); glVertex2f(1.75f,7.0f); glVertex2f(1.65f,10.5f); glVertex2f(1.35f,10.5f);
    glEnd();
    glColor3f(0.08f,0.42f,0.05f);
    glBegin(GL_TRIANGLES); glVertex2f(0.3f,10.2f); glVertex2f(2.7f,10.2f); glVertex2f(1.5f,12.2f); glEnd();
    glColor3f(0.15f,0.55f,0.10f);
    glBegin(GL_TRIANGLES); glVertex2f(0.7f,10.9f); glVertex2f(2.3f,10.9f); glVertex2f(1.5f,12.2f); glEnd();
    glColor3f(0.10f,0.48f,0.06f);
    glBegin(GL_TRIANGLES); glVertex2f(0.5f,11.6f); glVertex2f(2.5f,11.6f); glVertex2f(1.5f,13.4f); glEnd();
    glColor3f(0.18f,0.60f,0.12f);
    glBegin(GL_TRIANGLES); glVertex2f(0.9f,12.2f); glVertex2f(2.1f,12.2f); glVertex2f(1.5f,13.4f); glEnd();
    glColor3f(0.12f,0.50f,0.08f);
    glBegin(GL_TRIANGLES); glVertex2f(0.9f,12.8f); glVertex2f(2.1f,12.8f); glVertex2f(1.5f,14.5f); glEnd();
    glColor3f(0.22f,0.65f,0.15f);
    glBegin(GL_TRIANGLES); glVertex2f(1.1f,13.4f); glVertex2f(1.9f,13.4f); glVertex2f(1.5f,14.5f); glEnd();

//Bridge
    glColor3f(0.35f,0.16f,0.04f);
    glBegin(GL_POLYGON);
    glVertex2f(1.50f,6.31f); glVertex2f(2.00f,6.20f); glVertex2f(2.50f,6.11f);
    glVertex2f(3.00f,6.05f); glVertex2f(3.50f,6.01f); glVertex2f(4.00f,6.00f);
    glVertex2f(4.50f,6.01f); glVertex2f(5.00f,6.05f); glVertex2f(5.50f,6.11f);
    glVertex2f(6.00f,6.20f); glVertex2f(6.50f,6.31f); glVertex2f(6.50f,6.80f); glVertex2f(1.50f,6.80f);
    glEnd();
    glColor3f(0.12f,0.05f,0.01f); glLineWidth(2.5f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(1.50f,6.31f); glVertex2f(2.00f,6.20f); glVertex2f(2.50f,6.11f);
    glVertex2f(3.00f,6.05f); glVertex2f(3.50f,6.01f); glVertex2f(4.00f,6.00f);
    glVertex2f(4.50f,6.01f); glVertex2f(5.00f,6.05f); glVertex2f(5.50f,6.11f);
    glVertex2f(6.00f,6.20f); glVertex2f(6.50f,6.31f);
    glEnd();
    glColor3f(0.52f,0.28f,0.08f);
    glBegin(GL_POLYGON);
    glVertex2f(1.50f,7.52f); glVertex2f(6.50f,7.52f); glVertex2f(6.50f,7.66f); glVertex2f(1.50f,7.66f);
    glEnd();
    glColor3f(0.45f,0.22f,0.06f);
    glBegin(GL_POLYGON);
    glVertex2f(1.50f,7.20f); glVertex2f(6.50f,7.20f); glVertex2f(6.50f,7.32f); glVertex2f(1.50f,7.32f);
    glEnd();
    glColor3f(0.45f,0.22f,0.06f);
    glBegin(GL_POLYGON);
    glVertex2f(1.50f,6.94f); glVertex2f(6.50f,6.94f); glVertex2f(6.50f,7.06f); glVertex2f(1.50f,7.06f);
    glEnd();
    glColor3f(0.30f,0.14f,0.04f); glLineWidth(6.0f);
    glBegin(GL_LINES);
    glVertex2f(1.90f,6.92f); glVertex2f(1.90f,7.52f);
    glVertex2f(2.45f,6.92f); glVertex2f(2.45f,7.52f);
    glVertex2f(3.00f,6.92f); glVertex2f(3.00f,7.52f);
    glVertex2f(3.55f,6.92f); glVertex2f(3.55f,7.52f);
    glVertex2f(4.00f,6.92f); glVertex2f(4.00f,7.52f);
    glVertex2f(4.45f,6.92f); glVertex2f(4.45f,7.52f);
    glVertex2f(5.00f,6.92f); glVertex2f(5.00f,7.52f);
    glVertex2f(5.55f,6.92f); glVertex2f(5.55f,7.52f);
    glVertex2f(6.10f,6.92f); glVertex2f(6.10f,7.52f);
    glVertex2f(1.48f,5.90f); glVertex2f(1.48f,8.0f);
    glVertex2f(6.52f,5.90f); glVertex2f(6.52f,8.0f);
    glEnd();

//Road
    glColor3f(0.15f,0.15f,0.15f);
    glBegin(GL_QUADS);
    glVertex2f(11.4f,7.0f); glVertex2f(12.6f,7.0f);
    glVertex2f(13.5f,0.0f); glVertex2f(10.5f,0.0f);
    glEnd();
    glColor3f(1.0f,1.0f,1.0f); glLineWidth(2.0f);
    glBegin(GL_LINES);
    glVertex2f(11.4f,7.0f); glVertex2f(10.5f,0.0f);
    glVertex2f(12.6f,7.0f); glVertex2f(13.5f,0.0f);
    glVertex2f(12.0f,6.8f); glVertex2f(12.0f,6.2f);
    glVertex2f(12.1f,5.0f); glVertex2f(11.9f,4.5f);
    glVertex2f(12.2f,3.5f); glVertex2f(11.8f,3.0f);
    glVertex2f(12.3f,1.8f); glVertex2f(11.7f,1.3f);
    glEnd();

//Boat
    glColor3f(0.52f, 0.28f, 0.08f);
    glBegin(GL_POLYGON);
    glVertex3f(bx-0.80f, by+0.20f, 0.0f);
    glVertex3f(bx+0.80f, by+0.20f, 0.0f);
    glVertex3f(bx+0.65f, by-0.30f, 0.0f);
    glVertex3f(bx,       by-0.50f, 0.0f);
    glVertex3f(bx-0.65f, by-0.30f, 0.0f);
    glEnd();
    glColor3f(0.25f, 0.12f, 0.02f); glLineWidth(1.5f);
    glBegin(GL_LINE_LOOP);
    glVertex3f(bx-0.80f, by+0.20f, 0.0f);
    glVertex3f(bx+0.80f, by+0.20f, 0.0f);
    glVertex3f(bx+0.65f, by-0.30f, 0.0f);
    glVertex3f(bx,       by-0.50f, 0.0f);
    glVertex3f(bx-0.65f, by-0.30f, 0.0f);
    glEnd();
    glColor3f(0.35f, 0.18f, 0.04f); glLineWidth(1.5f);
    glBegin(GL_LINES);
    glVertex3f(bx-0.80f, by+0.10f, 0.0f);
    glVertex3f(bx+0.80f, by+0.10f, 0.0f);
    glEnd();
    glColor3f(0.45f, 0.25f, 0.07f); glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex3f(bx+0.30f, by+0.15f, 0.0f);
    glVertex3f(bx+0.80f, by-0.60f, 0.0f);
    glEnd();
    glColor3f(0.52f, 0.30f, 0.08f);
    glBegin(GL_POLYGON);
    glVertex3f(bx+0.70f, by-0.55f, 0.0f);
    glVertex3f(bx+0.90f, by-0.55f, 0.0f);
    glVertex3f(bx+0.95f, by-0.85f, 0.0f);
    glVertex3f(bx+0.65f, by-0.85f, 0.0f);
    glEnd();

    glutSwapBuffers();
}

void setup()
{
    gluOrtho2D(0, 20, 0, 20);
}

} // namespace SceneA


// ============================================================
//  SCENE B  �  Chicken Farm
// ============================================================
namespace SceneB {

float c1=2.0f, c2=4.0f, c3=6.0f;
bool  red   = false;
float timer = 0;
float angle = 0;
float cloudX = 5.0f;

void circle(float x, float y, float r)
{
    glBegin(GL_POLYGON);
    for(int i=0;i<360;i++){
        float rad=i*3.1416f/180;
        glVertex2f(x+r*cos(rad), y+r*sin(rad));
    }
    glEnd();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // Sky
    glColor3f(0.53f,0.81f,0.98f);
    glBegin(GL_QUADS);
    glVertex2f(0,8); glVertex2f(20,8); glVertex2f(20,20); glVertex2f(0,20);
    glEnd();

    // Sun
    glColor3f(1,0.8f,0);
    circle(17,17,1.5f);

    // Ground
    glColor3f(0.2f,0.0f,0.1f);
    glBegin(GL_QUADS);
    glVertex2f(0,8); glVertex2f(20,8); glVertex2f(20,0); glVertex2f(0,0);
    glEnd();

    // Grass tufts
    for(float fx=1;fx<20;fx+=2){
        glColor3f(0,0.6f,0);
        glBegin(GL_LINES); glVertex2f(fx,8); glVertex2f(fx,9); glEnd();
        glColor3f(1,0,1);
        circle(fx,9.2f,0.2f);
    }

    // Cloud
    glColor3f(1,1,1);
    circle(cloudX,16,0.8f);
    circle(cloudX+0.5f,16.3f,0.7f);

    // Barn
    glColor3f(0.7f,0.4f,0.2f);
    glBegin(GL_QUADS);
    glVertex2f(12,9); glVertex2f(16,9); glVertex2f(16,12); glVertex2f(12,12);
    glEnd();
    glColor3f(0.8f,0,0);
    glBegin(GL_TRIANGLES);
    glVertex2f(11.5f,12); glVertex2f(16.5f,12); glVertex2f(14,14);
    glEnd();

    // Trees
    glColor3f(0.4f,0.2f,0);
    glBegin(GL_QUADS);
    glVertex2f(4,8); glVertex2f(4.5f,8); glVertex2f(4.5f,10); glVertex2f(4,10);
    glEnd();
    glColor3f(0,0.6f,0);
    glBegin(GL_TRIANGLES);
    glVertex2f(3,10); glVertex2f(5.5f,10); glVertex2f(4.25f,12);
    glEnd();

    glColor3f(0.4f,0.2f,0);
    glBegin(GL_QUADS);
    glVertex2f(6,8); glVertex2f(6.5f,8); glVertex2f(6.5f,10); glVertex2f(6,10);
    glEnd();
    glColor3f(0,0.6f,0);
    glBegin(GL_TRIANGLES);
    glVertex2f(5,10); glVertex2f(7.5f,10); glVertex2f(6.25f,12);
    glEnd();

    // Traffic light indicator
    if(red) glColor3f(1,0,0);
    else    glColor3f(0,1,0);
    circle(10,13,0.3f);

    // Chickens
    auto drawChicken = [](float cx){
        glColor3f(1,1,1);
        // body
        glBegin(GL_POLYGON);
        for(int i=0;i<360;i++){float a=i*3.1416f/180; glVertex2f(cx+0.3f*cos(a),8.5f+0.3f*sin(a));}
        glEnd();
        // head
        glBegin(GL_POLYGON);
        for(int i=0;i<360;i++){float a=i*3.1416f/180; glVertex2f(cx+0.4f+0.2f*cos(a),8.7f+0.2f*sin(a));}
        glEnd();
        // beak
        glColor3f(1,0.5f,0);
        glBegin(GL_TRIANGLES);
        glVertex2f(cx+0.6f,8.7f); glVertex2f(cx+0.4f,8.6f); glVertex2f(cx+0.4f,8.8f);
        glEnd();
    };
    drawChicken(c1);
    drawChicken(c2);
    drawChicken(c3);

    // Windmill 1
    glColor3f(0.6f,0.6f,0.6f);
    glBegin(GL_QUADS);
    glVertex2f(17,8); glVertex2f(17.3f,8); glVertex2f(17.2f,12); glVertex2f(16.9f,12);
    glEnd();
    for(int i=0;i<4;i++){
        float a=(angle+i*90)*3.1416f/180;
        glBegin(GL_LINES);
        glVertex2f(17.1f,12); glVertex2f(17.1f+1.5f*cos(a),12+1.5f*sin(a));
        glEnd();
    }

    // Windmill 2
    glColor3f(0.6f,0.6f,0.6f);
    glBegin(GL_QUADS);
    glVertex2f(2,8); glVertex2f(2.3f,8); glVertex2f(2.2f,12); glVertex2f(1.9f,12);
    glEnd();
    for(int i=0;i<4;i++){
        float a=(angle+i*90)*3.1416f/180;
        glBegin(GL_LINES);
        glVertex2f(2.1f,12); glVertex2f(2.1f+1.2f*cos(a),12+1.2f*sin(a));
        glEnd();
    }

    glutSwapBuffers();
}

void update(int v)
{
    timer+=0.016f;
    if(timer>3){ red=!red; timer=0; }
    if(red){
        if(c1<13.5f) c1+=0.03f;
        if(c2<13.5f) c2+=0.03f;
        if(c3<13.5f) c3+=0.03f;
    } else {
        if(c1>2)  c1-=0.02f;
        if(c2>4)  c2-=0.02f;
        if(c3>6)  c3-=0.02f;
    }
    cloudX+=0.02f;
    if(cloudX>22) cloudX=-2;
    angle+=2;
    if(angle>360) angle-=360;
    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void setup()
{
    glClearColor(0.5f,0.8f,1,1);
    gluOrtho2D(0,20,0,20);
}

} // namespace SceneB


// ============================================================
//  SCENE C  �  Smart Green Village (Solar Energy)
// ============================================================
namespace SceneC {

int   mode     = 0;
float sunAngle = 0.0f;
float p1 = 0.0f, p2 = 0.33f, p3 = 0.66f;
float clipXmin = -1.0f, clipXmax = 1.0f;
float clipYmin = -1.0f, clipYmax = 1.0f;
float rainX[60], rainY[60];

void initRain() {
    for(int i=0;i<60;i++){
        rainX[i]=-1.0f+(rand()%200)*0.01f;
        rainY[i]=-0.55f+(rand()%155)*0.01f;
    }
}

void ddaLine(float x1,float y1,float x2,float y2)
{
    float dx=x2-x1, dy=y2-y1, m=dy/dx, x=x1, y=y1;
    glPointSize(5);
    glBegin(GL_POINTS);
    if(fabs(m)<1){ while(x<=x2){glVertex2f(x,y);x+=1;y+=m;} }
    else          { while(y<=y2){glVertex2f(x,y);y+=1;x+=(0.001f/m);} }
    glEnd();
}

void midpointLine(int x1,int y1,int x2,int y2)
{
    int dx=abs(x2-x1),dy=abs(y2-y1);
    int sx=(x2>x1)?1:-1, sy=(y2>y1)?1:-1;
    int x=x1,y=y1;
    glBegin(GL_POINTS);
    if(dx>dy){ int d=2*dy-dx; for(int i=0;i<=dx;i++){glVertex2f(x/1000.0f,y/1000.0f); if(d>0){y+=sy;d-=2*dx;} d+=2*dy;x+=sx;} }
    else      { int d=2*dx-dy; for(int i=0;i<=dy;i++){glVertex2f(x/1000.0f,y/1000.0f); if(d>0){x+=sx;d-=2*dy;} d+=2*dx;y+=sy;} }
    glEnd();
}

void midpointCircle(float cx,float cy,float r){
    int ri=(int)(r*1000),x=0,y=ri,d=1-ri;
    glBegin(GL_POINTS);
    while(x<=y){
        glVertex2f(cx+x/1000.0f,cy+y/1000.0f); glVertex2f(cx-x/1000.0f,cy+y/1000.0f);
        glVertex2f(cx+x/1000.0f,cy-y/1000.0f); glVertex2f(cx-x/1000.0f,cy-y/1000.0f);
        glVertex2f(cx+y/1000.0f,cy+x/1000.0f); glVertex2f(cx-y/1000.0f,cy+x/1000.0f);
        glVertex2f(cx+y/1000.0f,cy-x/1000.0f); glVertex2f(cx-y/1000.0f,cy-x/1000.0f);
        if(d<0) d+=2*x+3; else{d+=2*(x-y)+5;y--;} x++;
    }
    glEnd();
}

void filledCircle(float cx,float cy,float r){
    int x=0,y=(int)(r*1000),d=1-y;
    while(x<=y){
        float xf=x/1000.0f,yf=y/1000.0f;
        glBegin(GL_LINES);
        glVertex2f(cx-xf,cy+yf); glVertex2f(cx+xf,cy+yf);
        glVertex2f(cx-xf,cy-yf); glVertex2f(cx+xf,cy-yf);
        glVertex2f(cx-yf,cy+xf); glVertex2f(cx+yf,cy+xf);
        glVertex2f(cx-yf,cy-xf); glVertex2f(cx+yf,cy-xf);
        glEnd();
        if(d<0) d+=2*x+3; else{d+=2*(x-y)+5;y--;} x++;
    }
}

#define C_INSIDE 0
#define C_LEFT   1
#define C_RIGHT  2
#define C_BOTTOM 4
#define C_TOP    8

int computeCode(float x,float y){
    int code=C_INSIDE;
    if(x<clipXmin) code|=C_LEFT; else if(x>clipXmax) code|=C_RIGHT;
    if(y<clipYmin) code|=C_BOTTOM; else if(y>clipYmax) code|=C_TOP;
    return code;
}

void cohenSutherlandLine(float x1,float y1,float x2,float y2){
    int code1=computeCode(x1,y1),code2=computeCode(x2,y2),accept=0;
    while(1){
        if((code1|code2)==0){accept=1;break;}
        else if(code1&code2) break;
        else{
            float x,y; int codeOut=code1?code1:code2;
            if(codeOut&C_TOP){x=x1+(x2-x1)*(clipYmax-y1)/(y2-y1);y=clipYmax;}
            else if(codeOut&C_BOTTOM){x=x1+(x2-x1)*(clipYmin-y1)/(y2-y1);y=clipYmin;}
            else if(codeOut&C_RIGHT){y=y1+(y2-y1)*(clipXmax-x1)/(x2-x1);x=clipXmax;}
            else{y=y1+(y2-y1)*(clipXmin-x1)/(x2-x1);x=clipXmin;}
            if(codeOut==code1){x1=x;y1=y;code1=computeCode(x1,y1);}
            else{x2=x;y2=y;code2=computeCode(x2,y2);}
        }
    }
    if(accept) ddaLine(x1,y1,x2,y2);
}

void drawSun(){
    float cx=-0.75f,cy=0.75f;
    glColor3f(1.0f,0.90f,0.0f); filledCircle(cx,cy,0.08f);
    glColor3f(1.0f,0.85f,0.0f); glLineWidth(2.0f);
    for(int i=0;i<8;i++){
        float a=(sunAngle+i*45.0f)*3.14159f/180.0f;
        glBegin(GL_LINES);
        glVertex2f(cx+0.10f*cos(a),cy+0.10f*sin(a));
        glVertex2f(cx+0.16f*cos(a),cy+0.16f*sin(a));
        glEnd();
    }
}

void drawMoon(){
    float cx=-0.75f,cy=0.75f;
    glColor3f(0.95f,0.95f,0.80f);
    for(float r=0.0f;r<=0.07f;r+=0.002f) midpointCircle(cx,cy,r);
    glColor3f(0.05f,0.05f,0.18f);
    for(float r=0.0f;r<=0.055f;r+=0.002f) midpointCircle(cx+0.03f,cy+0.02f,r);
}

void drawStars(){
    float sx[]={-0.4f,-0.1f,0.2f,0.5f,0.7f,-0.6f,0.0f,0.85f,0.4f,-0.2f};
    float sy[]={0.85f,0.90f,0.80f,0.88f,0.75f,0.70f,0.70f,0.82f,0.65f,0.60f};
    glColor3f(1,1,1); glPointSize(3);
    glBegin(GL_POINTS);
    for(int i=0;i<10;i++) glVertex2f(sx[i],sy[i]);
    glEnd();
}

void drawCloud(float cx,float cy){
    glColor3f(1,1,1);
    for(float r=0;r<=0.07f;r+=0.003f) midpointCircle(cx,cy,r);
    for(float r=0;r<=0.056f;r+=0.003f) midpointCircle(cx+0.08f,cy-0.01f,r);
    for(float r=0;r<=0.056f;r+=0.003f) midpointCircle(cx-0.08f,cy-0.01f,r);
}

void drawRainCloud(float cx,float cy){
    glColor3f(0.4f,0.4f,0.45f);
    for(float r=0;r<=0.10f;r+=0.003f) midpointCircle(cx,cy,r);
    for(float r=0;r<=0.08f;r+=0.003f) midpointCircle(cx+0.09f,cy-0.01f,r);
    for(float r=0;r<=0.08f;r+=0.003f) midpointCircle(cx-0.09f,cy-0.01f,r);
}

void drawRain(){
    glColor3f(0.5f,0.7f,1.0f); glLineWidth(1);
    for(int i=0;i<60;i++){
        glBegin(GL_LINES);
        glVertex2f(rainX[i],rainY[i]);
        glVertex2f(rainX[i]-0.01f,rainY[i]-0.05f);
        glEnd();
    }
}

void drawUmbrella(float cx,float cy){
    glColor3f(0.4f,0.25f,0.1f); glLineWidth(2);
    glBegin(GL_LINES); glVertex2f(cx,cy); glVertex2f(cx,cy+0.25f); glEnd();
    if(mode==2){
        glColor3f(0.8f,0.1f,0.1f);
        for(float r=0;r<=0.18f;r+=0.005f){
            int ri=(int)(r*1000),x=0,y=ri,d=1-ri;
            glBegin(GL_POINTS);
            while(x<=y){
                glVertex2f(cx+x/1000.0f,cy+0.25f+y/1000.0f);
                glVertex2f(cx-x/1000.0f,cy+0.25f+y/1000.0f);
                glVertex2f(cx+y/1000.0f,cy+0.25f+x/1000.0f);
                glVertex2f(cx-y/1000.0f,cy+0.25f+x/1000.0f);
                if(d<0) d+=2*x+3; else{d+=2*(x-y)+5;y--;} x++;
            }
            glEnd();
        }
        glColor3f(0.5f,0.5f,0.5f); glLineWidth(1);
        glBegin(GL_LINES); glVertex2f(cx,cy+0.25f); glVertex2f(cx-0.18f,cy+0.25f); glEnd();
        glBegin(GL_LINES); glVertex2f(cx,cy+0.25f); glVertex2f(cx+0.18f,cy+0.25f); glEnd();
    } else {
        glColor3f(0.8f,0.1f,0.1f); glLineWidth(3);
        glBegin(GL_LINES); glVertex2f(cx,cy+0.25f); glVertex2f(cx,cy+0.43f); glEnd();
        glColor3f(0.5f,0.5f,0.5f); filledCircle(cx,cy+0.43f,0.012f);
    }
}

void drawHumanStanding(float cx,float cy){
    glColor3f(0.95f,0.75f,0.55f); filledCircle(cx,cy+0.13f,0.03f);
    glColor3f(0.2f,0.4f,0.8f); glLineWidth(2);
    glBegin(GL_LINES); glVertex2f(cx,cy+0.10f); glVertex2f(cx,cy-0.05f); glEnd();
    glBegin(GL_LINES); glVertex2f(cx-0.05f,cy+0.04f); glVertex2f(cx+0.05f,cy+0.04f); glEnd();
    glBegin(GL_LINES); glVertex2f(cx,cy-0.05f); glVertex2f(cx-0.03f,cy-0.13f); glEnd();
    glBegin(GL_LINES); glVertex2f(cx,cy-0.05f); glVertex2f(cx+0.03f,cy-0.13f); glEnd();
}

void drawHumanSitting(float cx,float cy){
    glColor3f(0.95f,0.75f,0.55f); filledCircle(cx,cy+0.08f,0.03f);
    glColor3f(0.8f,0.3f,0.2f); glLineWidth(2);
    glBegin(GL_LINES); glVertex2f(cx,cy+0.05f); glVertex2f(cx,cy-0.03f); glEnd();
    glBegin(GL_LINES); glVertex2f(cx-0.05f,cy+0.01f); glVertex2f(cx+0.05f,cy+0.01f); glEnd();
    glBegin(GL_LINES); glVertex2f(cx,cy-0.03f); glVertex2f(cx-0.06f,cy-0.03f); glEnd();
    glBegin(GL_LINES); glVertex2f(cx-0.06f,cy-0.03f); glVertex2f(cx-0.06f,cy-0.10f); glEnd();
    glBegin(GL_LINES); glVertex2f(cx,cy-0.03f); glVertex2f(cx+0.06f,cy-0.03f); glEnd();
    glBegin(GL_LINES); glVertex2f(cx+0.06f,cy-0.03f); glVertex2f(cx+0.06f,cy-0.10f); glEnd();
}

void drawHouse1(){
    glColor3f(0.91f,0.78f,0.48f);
    glBegin(GL_QUADS);
    glVertex2f(-0.95f,-0.55f); glVertex2f(-0.55f,-0.55f);
    glVertex2f(-0.55f,-0.15f); glVertex2f(-0.95f,-0.15f);
    glEnd();
    glColor3f(0.75f,0.22f,0.17f);
    glBegin(GL_TRIANGLES);
    glVertex2f(-1.00f,-0.15f); glVertex2f(-0.50f,-0.15f); glVertex2f(-0.75f,0.12f);
    glEnd();
    glColor3f(0.42f,0.23f,0.17f);
    glBegin(GL_QUADS);
    glVertex2f(-0.80f,-0.55f); glVertex2f(-0.70f,-0.55f);
    glVertex2f(-0.70f,-0.35f); glVertex2f(-0.80f,-0.35f);
    glEnd();
    if(mode==1) glColor3f(1.0f,0.85f,0.20f); else glColor3f(0.68f,0.85f,0.95f);
    glBegin(GL_QUADS);
    glVertex2f(-0.93f,-0.35f); glVertex2f(-0.83f,-0.35f);
    glVertex2f(-0.83f,-0.25f); glVertex2f(-0.93f,-0.25f);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(-0.62f,-0.35f); glVertex2f(-0.57f,-0.35f);
    glVertex2f(-0.57f,-0.25f); glVertex2f(-0.62f,-0.25f);
    glEnd();
}

void drawHouse2(){
    glColor3f(0.94f,0.63f,0.44f);
    glBegin(GL_QUADS);
    glVertex2f(0.45f,-0.55f); glVertex2f(0.95f,-0.55f);
    glVertex2f(0.95f,-0.10f); glVertex2f(0.45f,-0.10f);
    glEnd();
    glColor3f(0.18f,0.52f,0.67f);
    glBegin(GL_TRIANGLES);
    glVertex2f(0.40f,-0.10f); glVertex2f(1.00f,-0.10f); glVertex2f(0.70f,0.18f);
    glEnd();
    glColor3f(0.42f,0.23f,0.17f);
    glBegin(GL_QUADS);
    glVertex2f(0.64f,-0.55f); glVertex2f(0.76f,-0.55f);
    glVertex2f(0.76f,-0.32f); glVertex2f(0.64f,-0.32f);
    glEnd();
    if(mode==1) glColor3f(1.0f,0.85f,0.20f); else glColor3f(0.68f,0.85f,0.95f);
    glBegin(GL_QUADS);
    glVertex2f(0.48f,-0.32f); glVertex2f(0.60f,-0.32f);
    glVertex2f(0.60f,-0.22f); glVertex2f(0.48f,-0.22f);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(0.82f,-0.32f); glVertex2f(0.93f,-0.32f);
    glVertex2f(0.93f,-0.22f); glVertex2f(0.82f,-0.22f);
    glEnd();
}

void drawSolarPanels(){
    glColor3f(0.20f,0.20f,0.20f);
    glBegin(GL_QUADS);
    glVertex2f(0.50f,0.02f); glVertex2f(0.90f,0.02f);
    glVertex2f(0.88f,0.15f); glVertex2f(0.52f,0.15f);
    glEnd();
    glColor3f(0.08f,0.20f,0.60f);
    float px[4]={0.52f,0.62f,0.72f,0.82f};
    for(int i=0;i<4;i++){
        glBegin(GL_QUADS);
        glVertex2f(px[i],0.03f); glVertex2f(px[i]+0.09f,0.03f);
        glVertex2f(px[i]+0.08f,0.14f); glVertex2f(px[i]-0.01f,0.14f);
        glEnd();
    }
}

void drawTree(float cx){
    glColor3f(0.55f,0.37f,0.20f);
    glBegin(GL_QUADS);
    glVertex2f(cx-0.03f,-0.55f); glVertex2f(cx+0.03f,-0.55f);
    glVertex2f(cx+0.03f,-0.30f); glVertex2f(cx-0.03f,-0.30f);
    glEnd();
    glColor3f(0.13f,0.55f,0.13f);
    filledCircle(cx,-0.22f,0.12f);
    filledCircle(cx-0.10f,-0.28f,0.09f);
    filledCircle(cx+0.10f,-0.28f,0.09f);
}

void drawStreetLight(float cx){
    glColor3f(0.50f,0.50f,0.50f);
    ddaLine(cx,-0.55f,cx,-0.15f);
    if(mode==1){
        glColor3f(1.0f,0.90f,0.40f); filledCircle(cx,-0.15f,0.035f);
        glColor3f(1.0f,0.95f,0.50f);
        glBegin(GL_TRIANGLES);
        glVertex2f(cx,-0.15f); glVertex2f(cx-0.10f,-0.35f); glVertex2f(cx+0.10f,-0.35f);
        glEnd();
    } else {
        glColor3f(0.85f,0.85f,0.85f); filledCircle(cx,-0.15f,0.025f);
    }
}

void drawEnergyLine(){
    glLineWidth(1.5f);
    if(mode==0){glColor3f(1.0f,0.85f,0.0f);cohenSutherlandLine(-0.75f,0.75f,0.70f,0.085f);}
    else if(mode==1){
        glColor3f(0.4f,0.8f,1.0f);
        cohenSutherlandLine(0.70f,0.085f,-0.88f,-0.30f);
        cohenSutherlandLine(0.70f,0.085f,0.54f,-0.27f);
        cohenSutherlandLine(0.70f,0.085f,-0.10f,-0.15f);
    } else {
        glColor3f(1.0f,0.85f,0.0f);
        cohenSutherlandLine(0.70f,0.085f,0.0f,-0.12f);
    }
}

void drawEnergyParticle(float t){
    float x1,y1,x2,y2;
    if(mode==0){x1=-0.75f;y1=0.75f;x2=0.70f;y2=0.085f;glColor3f(1.0f,0.85f,0.0f);}
    else if(mode==1){x1=0.70f;y1=0.085f;x2=-0.88f;y2=-0.30f;glColor3f(0.4f,0.8f,1.0f);}
    else{x1=0.70f;y1=0.085f;x2=0.0f;y2=-0.12f;glColor3f(1.0f,0.85f,0.0f);}
    float px=x1+(x2-x1)*t, py=y1+(y2-y1)*t;
    glPointSize(6); glBegin(GL_POINTS); glVertex2f(px,py); glEnd();
}

void display(){
    if(mode==1) glClearColor(0.05f,0.05f,0.18f,1);
    else if(mode==2) glClearColor(0.55f,0.60f,0.65f,1);
    else glClearColor(0.53f,0.81f,0.92f,1);
    glClear(GL_COLOR_BUFFER_BIT);

    if(mode==1){drawStars();drawMoon();}
    else if(mode==0){drawSun();drawCloud(-0.30f,0.80f);drawCloud(0.35f,0.72f);}
    else{drawRainCloud(-0.20f,0.80f);drawRainCloud(0.20f,0.75f);drawRainCloud(0.60f,0.80f);}

    if(mode==1) glColor3f(0.17f,0.29f,0.10f); else glColor3f(0.49f,0.78f,0.31f);
    glBegin(GL_QUADS);
    glVertex2f(-1,-0.55f); glVertex2f(1,-0.55f); glVertex2f(1,-1); glVertex2f(-1,-1);
    glEnd();

    drawHouse1(); drawHouse2(); drawSolarPanels();
    drawTree(-0.35f); drawTree(0.25f);
    drawStreetLight(-0.10f);
    drawUmbrella(0.0f,-0.55f);
    drawHumanStanding(-0.06f,-0.68f);
    drawHumanSitting(0.08f,-0.68f);
    if(mode==2) drawRain();
    drawEnergyLine();
    drawEnergyParticle(p1); drawEnergyParticle(p2); drawEnergyParticle(p3);

    glutSwapBuffers();
}

void update(int value){
    sunAngle+=0.5f; if(sunAngle>360) sunAngle=0;
    p1+=0.008f; if(p1>1) p1=0;
    p2+=0.008f; if(p2>1) p2=0;
    p3+=0.008f; if(p3>1) p3=0;
    if(mode==2){
        for(int i=0;i<60;i++){
            rainY[i]-=0.02f; rainX[i]-=0.005f;
            if(rainY[i]<-0.55f){rainY[i]=1.0f;rainX[i]=-1.0f+(rand()%200)*0.01f;}
        }
    }
    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void keyboard(unsigned char key,int x,int y){
    if(key=='d'||key=='D') mode=0;
    else if(key=='n'||key=='N') mode=1;
    else if(key=='r'||key=='R'){mode=2;initRain();}
    else if(key==27) exit(0);
    glutPostRedisplay();
}

void init(){
    glClearColor(0.53f,0.81f,0.92f,1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.0,1.0,-1.0,1.0);
}

} // namespace SceneC


// ============================================================
//  SCENE D  �  Smart Village Road Scene (main__1_.cpp)
// ============================================================
namespace SceneD {

float tx_d = 0.4f;   // car x offset
float bx_d = 0.4f;   // truck x offset
float shift_d = 0;

float carSpeed   = 0.036f;
float truckSpeed = 0.028f;

bool carMoving   = true;
bool truckMoving = true;

float bladeAngle = 0.0f;
bool  isNight    = false;

// ---- helpers ----
void circle(GLfloat rx, GLfloat ry, GLfloat cx, GLfloat cy)
{
    glBegin(GL_POLYGON);
    for(int i=0;i<360;i++){
        float a=i*3.1416f/180;
        glVertex2f(cx+rx*cos(a), cy+ry*sin(a));
    }
    glEnd();
}

void round_shape(GLfloat rx, GLfloat ry, GLfloat cx, GLfloat cy)
{
    float r=(rx+ry)/2.0f;
    glBegin(GL_POLYGON);
    for(int i=0;i<360;i++){
        float a=i*3.1416f/180;
        glVertex2f(cx+r*cos(a), cy+r*sin(a));
    }
    glEnd();
}

// ---- scene sub-functions ----
void Bushes()
{
    glColor3f(0,0.502f,0);
    circle(0.8f,0.72f, 0.8f, 4.32f);
    circle(0.8f,0.72f, 1.6f, 5.04f);
    circle(0.8f,0.72f, 2.4f, 4.32f);
    glColor3f(0.604f,0.804f,0.196f);
    circle(0.8f,0.72f,17.2f, 4.32f);
    circle(0.8f,0.72f,18.0f, 5.04f);
    circle(0.8f,0.72f,18.8f, 4.32f);
    glColor3f(0,0.502f,0);
    circle(0.8f,0.72f,19.6f, 4.32f);
    circle(0.8f,0.72f,20.4f, 5.04f);
}

void road()
{
    glColor3f(0,0.502f,0);
    glBegin(GL_POLYGON);
    glVertex2f(0,0); glVertex2f(20,0); glVertex2f(20,1.8f); glVertex2f(0,1.8f);
    glEnd();
    glColor3f(1,1,1);
    glBegin(GL_POLYGON);
    glVertex2f(0,0); glVertex2f(20,0); glVertex2f(20,1.32f); glVertex2f(0,1.32f);
    glEnd();
    glColor3f(0.412f,0.412f,0.412f);
    glBegin(GL_POLYGON);
    glVertex2f(0,0); glVertex2f(20,0); glVertex2f(20,1.2f); glVertex2f(0,1.2f);
    glEnd();
    // dashed centre line
    glColor3f(1,1,1);
    for(float xs=0.5f; xs<20; xs+=2.0f){
        glBegin(GL_POLYGON);
        glVertex2f(xs,0.58f); glVertex2f(xs+1,0.58f);
        glVertex2f(xs+1,0.66f); glVertex2f(xs,0.66f);
        glEnd();
    }
}

void drawSun_D()
{
    glColor3f(1,1,0);
    circle(0.8f,0.72f,18,10.8f);
}

void tree_D()
{
    glColor3f(0.545f,0.271f,0.075f);
    glBegin(GL_POLYGON);
    glVertex2f(3,4.32f); glVertex2f(3.4f,4.32f); glVertex2f(3.4f,8.4f); glVertex2f(3,8.4f);
    glEnd();
    glColor3f(0,0.502f,0);
    circle(1.2f,0.96f, 3.4f, 8.88f);
    circle(0.8f,0.72f, 3.6f, 8.16f);
    circle(0.8f,0.72f, 2.6f, 9.48f);
    glColor3f(0,0.392f,0);
    circle(1.6f,1.2f,  1.8f, 8.64f);
    circle(1.2f,0.72f, 2.4f, 7.92f);
    circle(0.8f,0.72f, 1.2f, 7.2f);
    circle(0.8f,0.72f, 2.4f, 7.2f);
    glColor3f(0.545f,0.271f,0.075f);
    glBegin(GL_POLYGON);
    glVertex2f(1.6f,4.32f); glVertex2f(2.0f,4.32f); glVertex2f(2.0f,7.104f);
    glVertex2f(2.4f,7.68f); glVertex2f(2.2f,7.824f); glVertex2f(2.0f,7.2f);
    glVertex2f(2.0f,8.4f); glVertex2f(1.8f,8.4f); glVertex2f(1.8f,7.44f);
    glEnd();
}

void little_tree_D()
{
    float treeXs[]={0.0f,2.6f,5.0f,7.6f,12.0f,14.6f,17.0f,19.6f};
    for(int t=0;t<8;t++){
        float bx=treeXs[t];
        glColor3f(0.545f,0.271f,0.075f);
        glBegin(GL_POLYGON);
        glVertex2f(bx,1.44f); glVertex2f(bx+0.4f,1.44f);
        glVertex2f(bx+0.4f,2.4f); glVertex2f(bx,2.4f);
        glEnd();
        glColor3f(0,0.392f,0);
        circle(0.6f,0.48f,bx,    2.64f);
        circle(0.6f,0.48f,bx+0.4f,2.64f);
        circle(0.6f,0.48f,bx+0.2f,3.12f);
    }
}

void clouds2_D()
{
    glPushMatrix();
    glTranslatef(shift_d*0.05f,0,0);
    glColor3f(1,1,1);
    round_shape(1.0f,0.6f, 5.0f, 11.2f);
    round_shape(0.7f,0.4f, 5.8f, 11.2f);
    round_shape(0.7f,0.4f, 4.2f, 11.2f);
    round_shape(1.0f,0.6f,10.0f,10.8f);
    round_shape(0.7f,0.4f,10.8f,10.8f);
    round_shape(0.7f,0.4f, 9.2f,10.8f);
    glPopMatrix();
}

void car_D()
{
    glPushMatrix();
    glTranslatef(tx_d,0,0);
    glColor3f(0.118f,0.392f,0.863f);
    glBegin(GL_POLYGON);
    glVertex2f(16.4f,0.96f); glVertex2f(19.6f,0.96f);
    glVertex2f(19.4f,1.68f); glVertex2f(16.4f,1.68f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(16.8f,1.68f); glVertex2f(19.0f,1.68f);
    glVertex2f(18.6f,2.4f);  glVertex2f(17.2f,2.4f);
    glEnd();
    glColor3f(0.863f,0.863f,0.863f);
    glBegin(GL_POLYGON);
    glVertex2f(17.0f,1.68f); glVertex2f(17.8f,1.68f); glVertex2f(17.8f,2.16f); glVertex2f(17.2f,2.16f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(18.0f,1.68f); glVertex2f(18.8f,1.68f); glVertex2f(18.6f,2.16f); glVertex2f(18.0f,2.16f);
    glEnd();
    glColor3f(0,0,0);
    circle(0.4f,0.336f,17.4f,0.96f);
    circle(0.4f,0.336f,18.6f,0.96f);
    glColor3f(0.961f,0.961f,0.961f);
    circle(0.24f,0.24f,17.4f,0.96f);
    circle(0.24f,0.24f,18.6f,0.96f);
    glPopMatrix();
    if(carMoving){ tx_d+=carSpeed; if(tx_d>0) tx_d=-20.0f; }
}

void truck_D()
{
    glPushMatrix();
    glTranslatef(bx_d,0,0);
    glColor3f(1.0f,0.549f,0);
    glBegin(GL_POLYGON);
    glVertex2f(18.0f,0.96f); glVertex2f(20.2f,0.96f); glVertex2f(20.2f,2.64f); glVertex2f(18.0f,2.64f);
    glEnd();
    glColor3f(0.706f,0.118f,0.118f);
    glBegin(GL_POLYGON);
    glVertex2f(20.2f,0.96f); glVertex2f(21.4f,0.96f); glVertex2f(21.4f,1.68f); glVertex2f(20.2f,1.68f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(20.2f,1.68f); glVertex2f(21.0f,1.68f); glVertex2f(20.6f,2.16f); glVertex2f(20.2f,2.16f);
    glEnd();
    glColor3f(0.863f,0.863f,0.863f);
    glBegin(GL_POLYGON);
    glVertex2f(20.2f,1.68f); glVertex2f(20.8f,1.68f); glVertex2f(20.6f,2.04f); glVertex2f(20.2f,2.04f);
    glEnd();
    glColor3f(0,0,0);
    circle(0.4f,0.336f,18.4f,0.96f);
    circle(0.4f,0.336f,20.4f,0.96f);
    glColor3f(0.961f,0.961f,0.961f);
    circle(0.24f,0.24f,18.4f,0.96f);
    circle(0.24f,0.24f,20.4f,0.96f);
    glPopMatrix();
    if(truckMoving){ bx_d+=truckSpeed; if(bx_d>0) bx_d=-20.4f; }
}

void flower_D()
{
    // flower helper
    auto drawFlower=[](float fx, float fy){
        glColor3f(1,0,0);
        float pr=0.12f;
        glBegin(GL_POLYGON);
        for(int i=0;i<360;i++){float a=i*3.1416f/180; glVertex2f(fx+pr*cos(a),(fy+0.12f)+pr*sin(a));}
        glEnd();
        glBegin(GL_POLYGON);
        for(int i=0;i<360;i++){float a=i*3.1416f/180; glVertex2f((fx+0.2f)+pr*cos(a),fy+pr*sin(a));}
        glEnd();
        glBegin(GL_POLYGON);
        for(int i=0;i<360;i++){float a=i*3.1416f/180; glVertex2f((fx+0.2f)+pr*cos(a),(fy+0.24f)+pr*sin(a));}
        glEnd();
        glBegin(GL_POLYGON);
        for(int i=0;i<360;i++){float a=i*3.1416f/180; glVertex2f((fx+0.4f)+pr*cos(a),(fy+0.12f)+pr*sin(a));}
        glEnd();
        glColor3f(1,0.843f,0);
        glBegin(GL_POLYGON);
        for(int i=0;i<360;i++){float a=i*3.1416f/180; glVertex2f((fx+0.2f)+pr*cos(a),(fy+0.12f)+pr*sin(a));}
        glEnd();
    };
    drawFlower(18.0f,4.92f);
    drawFlower(17.6f,4.56f);
    drawFlower(18.8f,4.56f);
    drawFlower(1.2f, 4.68f);
    drawFlower(0.4f, 4.92f);
}

void roadLight_D()
{
    glColor3f(0,0,0);
    glBegin(GL_POLYGON);
    glVertex2f(3.2f,1.2f); glVertex2f(3.4f,1.2f); glVertex2f(3.4f,4.32f); glVertex2f(3.2f,4.32f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(2.6f,3.6f); glVertex2f(4.0f,3.6f); glVertex2f(4.0f,3.72f); glVertex2f(2.6f,3.72f);
    glEnd();
    glColor3f(1,1,1);
    circle(0.4f,0.36f,3.32f,4.32f);
}

void drawTurbinePole(float x,float baseY,float h)
{
    glColor3f(0.784f,0.784f,0.784f);
    glBegin(GL_POLYGON);
    glVertex2f(x-0.08f,baseY); glVertex2f(x+0.08f,baseY);
    glVertex2f(x+0.04f,baseY+h); glVertex2f(x-0.04f,baseY+h);
    glEnd();
}

void drawTurbineBlades(float cx,float cy,float angle)
{
    glPushMatrix();
    glTranslatef(cx,cy,0);
    glRotatef(angle,0,0,1);
    glColor3f(0.902f,0.902f,0.902f);
    for(int i=0;i<3;i++){
        glRotatef(120,0,0,1);
        glBegin(GL_POLYGON);
        glVertex2f(0,0); glVertex2f(0.16f,0.048f);
        glVertex2f(1.4f,0); glVertex2f(0.16f,-0.048f);
        glEnd();
    }
    glPopMatrix();
}

void drawMovingTurbine(float x)
{
    float baseY=4.32f, h=3.84f;
    drawTurbinePole(x,baseY,h);
    drawTurbineBlades(x,baseY+h,bladeAngle);
}

void moon_D()
{
    glColor3f(1,1,0.706f);
    glBegin(GL_POLYGON);
    for(int i=0;i<360;i++){float a=i*3.1416f/180; glVertex2f(17+0.7f*cos(a),10.8f+0.7f*sin(a));}
    glEnd();
    glColor3f(0.039f,0.039f,0.157f);
    glBegin(GL_POLYGON);
    for(int i=0;i<360;i++){float a=i*3.1416f/180; glVertex2f(17.3f+0.55f*cos(a),10.8f+0.55f*sin(a));}
    glEnd();
}

void stars_D()
{
    glColor3f(1,1,1);
    float r=0.06f;
    float stx[]={2,5,7.5f,9,11.5f,13,3.5f,6.5f,15,1};
    float sty[]={11,10.5f,11.4f,10.2f,11.2f,10.6f,10,9.8f,11.5f,9.5f};
    for(int i=0;i<10;i++){
        glBegin(GL_POLYGON);
        for(int j=0;j<360;j++){float a=j*3.1416f/180; glVertex2f(stx[i]+r*cos(a),sty[i]+r*sin(a));}
        glEnd();
    }
}

void nightLightGlow_D()
{
    glColor3f(1,1,0.392f);
    glBegin(GL_POLYGON);
    for(int i=0;i<360;i++){float a=i*3.1416f/180; glVertex2f(3.32f+0.8f*cos(a),4.0f+0.8f*sin(a));}
    glEnd();
}

void carHeadlight_D()
{
    glPushMatrix(); glTranslatef(tx_d,0,0);
    glColor3f(1,1,0.588f);
    glBegin(GL_POLYGON);
    for(int i=0;i<360;i++){float a=i*3.1416f/180; glVertex2f(19.5f+0.18f*cos(a),1.44f+0.18f*sin(a));}
    glEnd();
    glPopMatrix();
}

void truckHeadlight_D()
{
    glPushMatrix(); glTranslatef(bx_d,0,0);
    glColor3f(1,1,0.588f);
    glBegin(GL_POLYGON);
    for(int i=0;i<360;i++){float a=i*3.1416f/180; glVertex2f(21.3f+0.18f*cos(a),1.32f+0.18f*sin(a));}
    glEnd();
    glPopMatrix();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    if(isNight)
    {
        glColor3f(0.039f,0.039f,0.157f);
        glBegin(GL_POLYGON);
        glVertex2f(0,0); glVertex2f(20,0); glVertex2f(20,12); glVertex2f(0,12);
        glEnd();
        stars_D(); moon_D();
        glColor3f(0,0.235f,0);
        glBegin(GL_POLYGON);
        glVertex2f(0,0); glVertex2f(20,0); glVertex2f(20,4.32f); glVertex2f(0,4.32f);
        glEnd();
        glColor3f(0,0.235f,0);
        circle(0.8f,0.72f,0.8f,4.32f); circle(0.8f,0.72f,1.6f,5.04f); circle(0.8f,0.72f,2.4f,4.32f);
        circle(0.8f,0.72f,17.2f,4.32f); circle(0.8f,0.72f,18.0f,5.04f); circle(0.8f,0.72f,18.8f,4.32f);
        circle(0.8f,0.72f,19.6f,4.32f); circle(0.8f,0.72f,20.4f,5.04f);
        little_tree_D(); road(); tree_D();
        drawMovingTurbine(4.8f); drawMovingTurbine(18.4f);
        nightLightGlow_D(); roadLight_D(); flower_D();
        truck_D(); car_D();
        carHeadlight_D(); truckHeadlight_D();
    }
    else
    {
        glColor3f(0.118f,0.565f,1.0f);
        glBegin(GL_POLYGON);
        glVertex2f(0,0); glVertex2f(20,0); glVertex2f(20,12); glVertex2f(0,12);
        glEnd();
        Bushes();
        glColor3f(0,1,0);
        glBegin(GL_POLYGON);
        glVertex2f(0,0); glVertex2f(20,0); glVertex2f(20,4.32f); glVertex2f(0,4.32f);
        glEnd();
        little_tree_D(); road(); drawSun_D(); clouds2_D(); tree_D();
        drawMovingTurbine(4.8f); drawMovingTurbine(18.4f);
        roadLight_D(); flower_D();
        truck_D(); car_D();
    }

    bladeAngle+=2.0f;
    if(bladeAngle>360) bladeAngle-=360;

    glutSwapBuffers();
}

void specialKey(int key, int x, int y)
{
    if(key==GLUT_KEY_LEFT)  { shift_d-=0.04f; glutPostRedisplay(); }
    if(key==GLUT_KEY_RIGHT) { shift_d+=0.04f; glutPostRedisplay(); }
}

void keyboard(unsigned char key, int x, int y)
{
    switch(key){
        case 'c': case 'C': carMoving=!carMoving; break;
        case 't': case 'T': truckMoving=!truckMoving; break;
        case 'n': case 'N': isNight=!isNight; break;
        case '+': case '=': carSpeed+=0.02f; truckSpeed+=0.02f; break;
        case '-': carSpeed=max(0.0f,carSpeed-0.02f); truckSpeed=max(0.0f,truckSpeed-0.02f); break;
        case 27: exit(0);
    }
    glutPostRedisplay();
}

void setup()
{
    glClearColor(0,0.9f,0.9f,0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0,20,0,12);
}

} // namespace SceneD


// ============================================================
//  APP NAVIGATION  -  single window, menu-driven page switching
// ============================================================
enum Page { PAGE_MENU = 0, PAGE_A, PAGE_B, PAGE_C, PAGE_D };

Page  currentPage = PAGE_MENU;
int   winW = 1000, winH = 700;

// Draws a bitmap string starting at (x, y) in current ortho coords
void drawText(float x, float y, void* font, const char* text)
{
    glRasterPos2f(x, y);
    for(const char* c = text; *c; c++) glutBitmapCharacter(font, *c);
}

// Sets the projection/clear-color for whichever page is being entered
void applyPageProjection(Page p)
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    switch(p)
    {
        case PAGE_MENU: glClearColor(0.06f, 0.09f, 0.16f, 1); gluOrtho2D(0, winW, 0, winH); break;
        case PAGE_A:    glClearColor(0, 0, 0, 1); SceneA::setup(); break;
        case PAGE_B:    SceneB::setup(); break;
        case PAGE_C:    SceneC::init();  break;
        case PAGE_D:    SceneD::setup(); break;
    }
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void goToPage(Page p)
{
    currentPage = p;
    applyPageProjection(p);
    glutPostRedisplay();
}

// centers a bitmap string horizontally around cx
void drawTextCentered(float cx, float y, void* font, const char* text)
{
    int w = 0;
    for(const char* c = text; *c; c++) w += glutBitmapWidth(font, *c);
    drawText(cx - w / 2.0f, y, font, text);
}

// vertical gradient background (dark navy -> deep green, like dusk over a village)
void drawMenuBackground()
{
    glBegin(GL_QUADS);
        glColor3f(0.03f, 0.05f, 0.10f); glVertex2f(0, winH);
        glColor3f(0.03f, 0.05f, 0.10f); glVertex2f(winW, winH);
        glColor3f(0.05f, 0.16f, 0.12f); glVertex2f(winW, 0);
        glColor3f(0.05f, 0.16f, 0.12f); glVertex2f(0, 0);
    glEnd();
}

// simple sun-with-leaves icon to give the menu a "renewable energy" identity
void drawEmblem(float cx, float cy, float r)
{
    glColor3f(1.0f, 0.82f, 0.25f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for(int i = 0; i <= 40; i++)
        {
            float a = i * 2.0f * 3.14159f / 40;
            glVertex2f(cx + r * cosf(a), cy + r * sinf(a));
        }
    glEnd();

    glColor3f(0.15f, 0.65f, 0.25f);
    for(int i = 0; i < 8; i++)
    {
        float a = i * 2.0f * 3.14159f / 8;
        float x1 = cx + (r + 6) * cosf(a),        y1 = cy + (r + 6) * sinf(a);
        float x2 = cx + (r + 26) * cosf(a - 0.12f), y2 = cy + (r + 26) * sinf(a - 0.12f);
        float x3 = cx + (r + 26) * cosf(a + 0.12f), y3 = cy + (r + 26) * sinf(a + 0.12f);
        glBegin(GL_TRIANGLES);
            glVertex2f(x1, y1); glVertex2f(x2, y2); glVertex2f(x3, y3);
        glEnd();
    }
}

// rounded-look card behind each menu option (plain rect + accent bar, kept simple for GL1.1)
void drawOptionCard(float x, float y, float w, float h, bool accent)
{
    glColor4f(1, 1, 1, 0.06f);
    glBegin(GL_QUADS);
        glVertex2f(x, y); glVertex2f(x + w, y); glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();

    glColor3f(accent ? 1.0f : 0.3f, accent ? 0.82f : 0.7f, accent ? 0.25f : 0.4f);
    glBegin(GL_QUADS);
        glVertex2f(x, y); glVertex2f(x + 6, y); glVertex2f(x + 6, y + h); glVertex2f(x, y + h);
    glEnd();

    glColor4f(1, 1, 1, 0.15f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(x, y); glVertex2f(x + w, y); glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();
}

void drawMenu()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    drawMenuBackground();
    drawEmblem(winW / 2.0f, winH - 90.0f, 22.0f);

    // title block
    glColor3f(1, 1, 1);
    drawTextCentered(winW / 2.0f, winH - 150, GLUT_BITMAP_TIMES_ROMAN_24, "Smart Green Village:");
    drawTextCentered(winW / 2.0f, winH - 180, GLUT_BITMAP_TIMES_ROMAN_24, "Integrated Renewable Energy Environment");

    glColor3f(0.75f, 0.85f, 0.95f);
    drawTextCentered(winW / 2.0f, winH - 220, GLUT_BITMAP_HELVETICA_18, "Select a scene to view:");

    // option cards
    const char* options[4] = {
        "1   Scene A  -  River / Mountain / Boat",
        "2   Scene B  -  Chicken Farm",
        "3   Scene C  -  Smart Green Village (Solar Energy)",
        "4   Scene D  -  Smart Village Road"
    };
    float cardW = 520, cardH = 44, startY = winH - 300;
    for(int i = 0; i < 4; i++)
    {
        float cx = winW / 2.0f - cardW / 2.0f;
        float cy = startY - i * (cardH + 14);
        drawOptionCard(cx, cy, cardW, cardH, i % 2 == 0);
        glColor3f(1.0f, 0.95f, 0.85f);
        drawText(cx + 24, cy + cardH / 2.0f - 6, GLUT_BITMAP_HELVETICA_18, options[i]);
    }

    // footer
    glColor3f(0.65f, 0.65f, 0.65f);
    drawTextCentered(winW / 2.0f, 55, GLUT_BITMAP_HELVETICA_18, "Inside any scene, press M to return to this menu");
    drawTextCentered(winW / 2.0f, 28, GLUT_BITMAP_HELVETICA_18, "Press ESC to Quit");

    glDisable(GL_BLEND);
    glutSwapBuffers();
}

void masterDisplay()
{
    switch(currentPage)
    {
        case PAGE_MENU: drawMenu();        break;
        case PAGE_A:    SceneA::display(); break;
        case PAGE_B:    SceneB::display(); break;
        case PAGE_C:    SceneC::display(); break;
        case PAGE_D:    SceneD::display(); break;
    }
}

void masterKeyboard(unsigned char key, int x, int y)
{
    if(key == 27) exit(0); // ESC always quits the app

    if(currentPage == PAGE_MENU)
    {
        if(key == '1') goToPage(PAGE_A);
        else if(key == '2') goToPage(PAGE_B);
        else if(key == '3') goToPage(PAGE_C);
        else if(key == '4') goToPage(PAGE_D);
        return;
    }

    if(key == 'm' || key == 'M') { goToPage(PAGE_MENU); return; } // back to menu from any scene

    // forward remaining keys to the active scene's own controls
    switch(currentPage)
    {
        case PAGE_A: SceneA::keyboard(key, x, y); break;
        case PAGE_C: SceneC::keyboard(key, x, y); break;
        case PAGE_D: SceneD::keyboard(key, x, y); break;
        default: break; // Scene B has no keyboard controls
    }
}

void masterSpecialKey(int key, int x, int y)
{
    if(currentPage == PAGE_D) SceneD::specialKey(key, x, y);
}

// Keeps redrawing the active page so per-frame animation (e.g. Scene D) keeps moving
void masterTimer(int value)
{
    glutPostRedisplay();
    glutTimerFunc(16, masterTimer, 0);
}

int main(int argc, char** argv)
{
    cout << "========================================" << endl;
    cout << " SMART GREEN VILLAGE: INTEGRATED RENEWABLE ENERGY ENVIRONMENT" << endl;
    cout << "========================================" << endl;
    cout << " Menu   : Press 1/2/3/4 to open a scene " << endl;
    cout << " Any scene -> Menu : press M            " << endl;
    cout << " Quit               : press ESC          " << endl;
    cout << "----------------------------------------" << endl;
    cout << " SCENE A  (River / Mountain / Boat)     " << endl;
    cout << "   L/l  -> Boat LEFT                    " << endl;
    cout << "   R/r  -> Boat RIGHT                   " << endl;
    cout << "   T/t  -> Turbine fan ON/OFF            " << endl;
    cout << "   C/c  -> Cloud ON/OFF                 " << endl;
    cout << "   B/b  -> Birds ON/OFF                 " << endl;
    cout << "----------------------------------------" << endl;
    cout << " SCENE C  (Smart Green Village)          " << endl;
    cout << "   D/d  -> Day                          " << endl;
    cout << "   N/n  -> Night                        " << endl;
    cout << "   R/r  -> Rain                         " << endl;
    cout << "----------------------------------------" << endl;
    cout << " SCENE D  (Road / Village)               " << endl;
    cout << "   C/c  -> Toggle car movement          " << endl;
    cout << "   T/t  -> Toggle truck movement        " << endl;
    cout << "   N/n  -> Toggle Day/Night             " << endl;
    cout << "   +/-  -> Speed up / slow down         " << endl;
    cout << "   LEFT/RIGHT arrows -> shift clouds    " << endl;
    cout << "========================================" << endl;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(winW, winH);
    glutInitWindowPosition(100, 50);
    glutCreateWindow("Smart Green Village: Integrated Renewable Energy Environment");

    goToPage(PAGE_MENU);

    glutDisplayFunc(masterDisplay);
    glutKeyboardFunc(masterKeyboard);
    glutSpecialFunc(masterSpecialKey);

    // background per-scene state updates (kept running so animation continues smoothly)
    glutTimerFunc(16, SceneA::update, 0);
    glutTimerFunc(16, SceneB::update, 0);
    glutTimerFunc(16, SceneC::update, 0);
    glutTimerFunc(16, masterTimer, 0);

    glutMainLoop();
    return 0;
}
