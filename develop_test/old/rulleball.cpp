
#include <iostream>
#include <fstream>
using namespace std;
//#include <GM_IO.h>
#include <GM_Stream.h>

#include <GM_OpenGL.h>
#include <GL/glut.h>

#include <GM_Point3D.h>
#include <Camera.h>
#include <Sun.h>
#include <pointlight_G.h>

#include "GM_BSplineSurf.h"
#include "GM_Ball.h"
#include "GM_PPlane.h"
#include "GM_Collision.h"
#include <GM_Texture.h>
#include <CoordinateSystem.h>

void GM_lib::swapBuffers(void) {glutSwapBuffers();}

GM_lib::Separator element_separator = GM_lib::Separator();//this separator is used between elements in a class. ex. Point where each parameter direction is separated.
GM_lib::Separator object_separator = GM_lib::Separator(); //this separator is used between objects in a class. ex. Array where each object in the array is separated.
GM_lib::Separator group_separator = GM_lib::Separator('\n'); //for now used in matrix where the row is grouped.

using namespace GM_lib;

Texture			texture; 
Camera*			kamera1;
Camera*			kamera2;
Camera*			aktiv;
Scene*			scene;
Sun				sol(Vector3D<float>(1,1,1));

BSplineSurf<GLfloat,3>* s;

void init(void)
{
	glClearColor(0.0,0.0,0.0,1.0);
	PointLight_G	*pointlight= new PointLight_G(Point3D<float>(0,0,-2));

	glLightModeli(GL_LIGHT_MODEL_TWO_SIDE,GL_TRUE);
	glShadeModel(GL_SMOOTH);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_LIGHTING);
	pointlight->setColor(GL_Color(1.0,0.0,0.0));
	pointlight->setAttenuation(1.0,0.45,0.449);
	pointlight->on();
	sol.scaleDayLight(1.0);
	sol.on();

	// Lager de objektene som skal inn i scenen
	ifstream inn1("C:/work/rulleball/data1.txt");
	ifstream inn4("C:/work/rulleball/data4.txt");
	ifstream inn5("C:/work/rulleball/data5.txt");
	ifstream inn6("C:/work/rulleball/data6.txt");
	ifstream inn7("C:/work/rulleball/data7.txt");

//	DVector<Point<GLfloat,3> > dummy;
	PSurf<GLfloat,3>* s1 =  new BSplineSurf<GLfloat,3>(inn1);

	PPlane<GLfloat,3>* p1 =  new PPlane<GLfloat,3>(inn7,s1);
	PPlane<GLfloat,3>* p2 =  new PPlane<GLfloat,3>(*p1);
	PPlane<GLfloat,3>* p3 =  new PPlane<GLfloat,3>(*p1);
	PPlane<GLfloat,3>* p4 =  new PPlane<GLfloat,3>(*p1);

	Ball<GLfloat,3>* s2 =  new Ball<GLfloat,3>(inn4,s1);
	Ball<GLfloat,3>* s3 =  new Ball<GLfloat,3>(inn5,s1);
	Ball<GLfloat,3>* s4 =  new Ball<GLfloat,3>(inn6,s1);
	Ball<GLfloat,3>* s5 =  new Ball<GLfloat,3>(*s2);
	Ball<GLfloat,3>* s6 =  new Ball<GLfloat,3>(*s3);
	Ball<GLfloat,3>* s7 =  new Ball<GLfloat,3>(*s4);
	Ball<GLfloat,3>* s8 =  new Ball<GLfloat,3>(*s3);
	Ball<GLfloat,3>* s9 =  new Ball<GLfloat,3>(Sphere<GLfloat,3>(Point3D<GLfloat>(0,0,0),0.3),s1);
/**/
	CollisionController<GLfloat,3>* coll = new CollisionController<GLfloat,3>(s1);

	p2->scale(Vector3D<GLfloat>(9.0/6,1,1));
	p3->translate(Vector3D<GLfloat>(0,9,0));
	p2->rotate(Angle(90),Vector3D<GLfloat>(0,0,1));

	p4->scale(Vector3D<GLfloat>(9.0/6,1,1));
	p4->rotate(Angle(90),Vector3D<GLfloat>(0,0,1));
	p4->translate(Vector3D<GLfloat>(6,0,0));

	Vector<GLfloat,3> v((*s1)(1.05,3.05)+s2->radius()*s1->normal(1.05,3.05));
	s2->translate(v);

	v = (*s1)(1.95,2.05)+s3->radius()*s1->normal(1.95,2.05);
	s3->translate(v);
	cout << "initpos:" << s3->position() << endl;

	v = (*s1)(1.95,0.55)+s4->radius()*s1->normal(1.95,0.55);
	s4->translate(v);
	cout << "initpos:" << s4->position() << endl;

	v = (*s1)(2.95,1.95)+s5->radius()*s1->normal(2.95,1.95);
	s5->translate(v);
	cout << "initpos:" << s5->position() << endl;

	v = (*s1)(3.05,2.95)+s6->radius()*s1->normal(3.05,2.95);
	s6->translate(v);
	cout << "initpos:" << s6->position() << endl;

	v = (*s1)(3.45,1.95)+s7->radius()*s1->normal(3.45,1.95);
	s7->translate(v);
	cout << "initpos:" << s7->position() << endl;

	v = (*s1)(4.05,2.95)+s8->radius()*s1->normal(4.05,2.95);
	s8->translate(v);
	cout << "initpos:" << s8->position() << endl;

	v = (*s1)(5.05,1.95)+s9->radius()*s1->normal(5.05,1.95);
	s9->translate(v);
	cout << "initpos:" << s9->position() << endl;
/**/
	// Kamera posisjon og orientering

	Point3D<GLfloat>  pos1(10,0,10);
	Point3D<GLfloat>  tar1(0,0,0);
	Vector3D<GLfloat> up1(0,0,1);

	Point3D<GLfloat>  pos2(0,-10,5);
	Point3D<GLfloat>  tar2(0,0,0);
	Vector3D<GLfloat> up2(0,0,1);

	scene  = new Scene();
	scene->insert(new CoordinateSystem());
//	scene->setTimeScale(0.3);
	coll->insert(s2);
	coll->insert(s3);
	coll->insert(s4);
	coll->insert(s5);
	coll->insert(s6);
	coll->insert(s7);
	coll->insert(s8);
	coll->insert(s9);

	coll->insert(p1);
	coll->insert(p2);
	coll->insert(p3);
	coll->insert(p4);
/**/
	scene->insert(s1);

	s1->insert(p1);
	s1->insert(p2);
	s1->insert(p3);
	s1->insert(p4);

	s1->insert(s2);
	s1->insert(s3);
/*	s1->insert(s4);
	s1->insert(s5);
	s1->insert(s6);
	s1->insert(s7);
	s1->insert(s8);
	s1->insert(s9);
*/
	scene->prepare();
	cout << "initpos:" << s2->position() << endl;

	scene->insert(&sol);
	s5->insert(pointlight);

	kamera1	= new Camera(pos1,tar1-pos1,up1);
	kamera1->changeScene(scene);
	kamera1->setCutPlane(1.0, 50.0);
//	s2->insert(kamera1);

	kamera2	= new Camera(scene);
	kamera2->set(pos2, tar2-pos2, up2);
	kamera2->setCutPlane(1.0, 1500.0);
//	s4->insert(kamera2);

	aktiv = kamera1;
	scene->startTime();
}


void display(void)
{
	aktiv->go();
}


void idle(void)
{
	glutPostRedisplay();
}


void reshape(int w, int h)
{
	aktiv->reshape(w,h);
}


static bool _rot=false;
static int  _x=0, _y=0;
static DisplayObject* _rot_obj=0;

void mouse(int button, int state, int x, int y)
{
	if(button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) cout << "Venstre knapp ned\n";
	if(button == GLUT_LEFT_BUTTON && state == GLUT_UP) cout << "Venstre knapp opp\n";

	if(button == GLUT_MIDDLE_BUTTON && state == GLUT_DOWN)
	{
		_rot_obj = aktiv->lockAtTargetW(x,y);
		if(_rot_obj)
		{
			_x=x; _y=y;
			cout << "Laast for å rotere:" << _rot_obj->identity() << "-" << _rot_obj->getName() << endl;
			scene->stopTime();
		}
	}
	if(button == GLUT_MIDDLE_BUTTON && state == GLUT_UP)
	{
		if(_rot_obj)
		{
			cout << "Loesner:" << _rot_obj->identity() << "-" << _rot_obj->getName() << endl;
			_rot_obj = 0;
			scene->startTime();
		}
	}

	if(button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) cout << "Høyre knapp ned\n";
	if(button == GLUT_RIGHT_BUTTON && state == GLUT_UP) cout << "Høyre knapp opp\n";
	
	if(button == GLUT_LEFT_BUTTON && state == GLUT_DOWN){	_rot = true; _x=x; _y=y;}
	if(button == GLUT_LEFT_BUTTON && state == GLUT_UP)		_rot = false;

	if(button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN)
	{
		DisplayObject* target = aktiv->lockAtTargetW(x,y);

		if(target)
		{
			cout << "Laast paa maalet!" << target->identity() << "-" << target->getName() << endl;
			cout << "Avstand til maalet: " << aktiv->distanceToObject(target) << endl;
			s=(BSplineSurf<GLfloat,3>*)target;
		}
	}
}

void mouseMotion(int x, int y)
{
	static 	  GLint viewport[4];
	static	  GLfloat scale=20;
	if(_rot)
	{
		glGetIntegerv(GL_VIEWPORT, viewport);		
		aktiv->move(Vector2D<GLfloat>(scale*GLfloat(x-_x)/GLfloat(viewport[2]-viewport[0]),
									  scale*GLfloat(y-_y)/GLfloat(viewport[3]-viewport[1])));
		_x=x; _y=y;
	}
	else if(_rot_obj)
	{
		glGetIntegerv(GL_VIEWPORT, viewport);
		float dd = aktiv->distanceToObject(_rot_obj);
		UnitVector3D<float> rot_v = float(x-_x)*aktiv->getUp()-float(y-_y)*aktiv->getSide();
		_rot_obj->rotate(Angle(sqrt(pow(double(x-_x)/(viewport[2]-viewport[0]),2)+pow(double(y-_y)/(viewport[3]-viewport[1]),2))),rot_v);
		_x=x; _y=y;
	}
}


void keyboard (unsigned char key, int x, int y)
{
   static GLfloat nn=1.0;

   switch (key) {
      case '+':
		 cout << "zoomer opp \n";
         aktiv->zoom(1.2);
         glutPostRedisplay();
         break;
      case '-':
 		 cout << "zoomer ned \n";
         aktiv->zoom(1/1.2);
         glutPostRedisplay();
         break;
     case 't':
 		 cout << "turn hoyre \n";
		 aktiv->turn(Angle(5));
         glutPostRedisplay();
         break;
	 case 'T':
 		 cout << "turn venstre \n";
		 aktiv->turn(Angle(-5));
         glutPostRedisplay();
         break;
     case 'r':
 		 cout << "roll hoyre \n";
		 aktiv->roll(Angle(5));
         glutPostRedisplay();
         break;
	 case 'R':
 		 cout << "roll venstre \n";
		 aktiv->roll(Angle(-5));
         glutPostRedisplay();
         break;
     case 'i':
 		 cout << "tilt ned \n";
		 aktiv->tilt(Angle(5));
         glutPostRedisplay();
         break;
	 case 'I':
 		 cout << "tilt opp \n";
		 aktiv->tilt(Angle(-5));
         glutPostRedisplay();
         break;
     case 'm':
 		 cout << "move forover \n";
		 aktiv->move(0.2);
         glutPostRedisplay();
         break;
	 case 'M':
 		 cout << "move bakover \n";
		 aktiv->move(-0.2);
         glutPostRedisplay();
         break;
     case 'o':
 		 cout << "move opp \n";
		 aktiv->move('u',0.4);
         glutPostRedisplay();
         break;
	 case 'n':
 		 cout << "move ned \n";
		 aktiv->move('d', 0.4);
         glutPostRedisplay();
         break;
     case 'h':
 		 cout << "move hoyre \n";
		 aktiv->move('r', 0.4);
         glutPostRedisplay();
         break;
	 case 'v':
 		 cout << "move venstre \n";
		 aktiv->move('l', 0.4);
         glutPostRedisplay();
         break;
	 case 'l':
		 cout << "laast \n";
		 aktiv->lockAtTarget(10.0);
		 break;
	 case 'L':
		 cout << "ulaast \n";
		 aktiv->unLockTarget();
		 break;
	 case 'w':
		 cout << "switch lys \n";
		 if(sol.isOn())
			 sol.off();
		 else
			 sol.on();
		 break;
	 case 's':
		 if(aktiv->stereoToggle())	cout << "stereo på\n";
		 else						cout << "stereo av\n";
		 break;
	 case 'q':
		 cout << "switch kamera \n";
		 if(aktiv == kamera1)
			 aktiv = kamera2;
		 else
			 aktiv = kamera1;
		 aktiv->reset();
		 break;
	 case 'X':
	 cout << "switch near-plan \n";
		 if(nn < 10) nn += 1.0;
		 else nn = 1.0;
		 aktiv->setCutPlane(nn, 1000.0);
				
	/*	 {
			cout << "closest point, gi punkt: \n";
			GLfloat x,y,z;
			cin >> x >> y >> z;
			Point3D<GLfloat> p(x,y,z);
			GLfloat u=3*x/5, v=2*y/3;
			s->closestPoint(p,u,v);

			cout << (*s)(u,v) << endl;

		 } */
/*			 {
			int nr;
			cout << " Angi antall for sisl test:";
			cin >> nr;
			s->testEval2(nr);
		 }
*/		 

		 break;
	 case 'S':
		 if(scene->isStopped())
		 {
			 cout << "Start timer \n";
			 scene->startTime();
		 }
		 else
		 {
			 cout << "Stop timer\n";
			 scene->stopTime();
		 }
		 break;
	 case 'Q':
		 cout << "Start timer: " << scene->timeLogg() << "sekunder\n";
		 break;
		 
	 case '0':		 s->setDisplayMode(1);  break;
	 case '1':		 s->setDisplayMode(2);  break;
	 case '2':		 s->setDisplayMode(3);  break;
	 case '3':		 s->setDisplayMode(4);  break;
	 case '4':		 s->setDisplayMode(5);  break;
	 case '5':		 s->setDisplayMode(6);  break;
	 case '6':		 s->setDisplayMode(7);  break;
	 case '7':		 s->setDisplayMode(8);  break;
	 case '8':		 s->setDisplayMode(9);  break;
	 case '9':		 s->setDisplayMode(10); break;
	 case '"':		 s->setDisplayMode(0); break;
	 case '#':		 s->displayCtrlPolygon();break;
	
	 case 'b':		cout << "Dumping screen to BMP.\n"; texture.ScreenDumpBMP("screendump.bmp"); break;

	 default:
         break;
   }
}


void main(int argc,char** argv)
{
	glutInit(&argc,argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
	glutInitWindowSize(1000,700);
	glutInitWindowPosition(200,200);
	glutCreateWindow("Prøv dette");
	init();
	glutDisplayFunc(display);
	glutReshapeFunc(reshape);
	glutMouseFunc(mouse);
	glutMotionFunc(mouseMotion);
	glutKeyboardFunc(keyboard);
	glutIdleFunc(idle);
	glutMainLoop();
}
