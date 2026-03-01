#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <sys/timeb.h>
#include <iostream>

#include <parametrics/surfaces/gmpbsplinesurf.h>
#include <parametrics/surfaces/gmpplane.h>
#include <core/utils/gmrandom.h>

#include "CollisionObj.h"

#include <QImage>

using namespace GMlib;

template <typename T>
class Controller : public PBSplineSurf<T>  {
  GM_SCENEOBJECT(Controller)
public:

  Controller( std::ifstream& in );

  void insertBallRandom(int n);

private:

  QImage img;
  QImage gl_img;

  GL::Texture tex;

  Array<RollingBall<T>*> ball;
  Array<PPlane<T>*>      wall;

  Random<T> rand;

  void makeWalls();
  void insertBall(T r1, double mass, const Point<T,3>& pos, const Vector<T,3>& velosity);

  void collisionDetection(double dt);

  void computeCollision(double dt, CollisionObj<T>& cobj);
  void findBBcollision(double dt, double x, RollingBall<T>* b1, RollingBall<T>* b2, Array<CollisionObj<T> >& co);
  void findBWcollision(double dt, double x, RollingBall<T>* b, PPlane<T>* w, Array<CollisionObj<T> >& co);

  void genUnikPos(Array<Point<T,3>>& pt, int n);
  void insertNewBall(Point<T,3>& p);

protected:

  void localSimulate(double dt);
};





//void test2(std::istream & in)
//{
//    DVector<Point<float,3> > dummy;
////    float                   shininess = 4;
////    GLuint                  texname;

//    int is_file;
//    in >> is_file;
//        std::cout << "fil?: " << is_file << std::endl;
//    if(is_file)
//    {
//        std::string file;
//        GL::Texture texture;
//        in >> file;
//        std::cout << "fil: " << file << std::endl;
//        //glGenTextures(1,&texname);
// //       texname = texture.LoadGLSphereMap(file);
//    }
//    int sam1, sam2;
//    in >> sam1 >> sam2;
//    std::cout << "Sampling: " << sam1 << ", " << sam2 << std::endl;
//    Color			amb;
//    Color			dif;
//    Color			spc;
//    in >> amb >> dif >> spc;
//    std::cout << "Farge: " << amb << " -- " << dif <<  " -- " << spc <<std::endl;
//    int d1, d2;

//    DVector<float> u,v;
//    DMatrix<Point<float,3>> c;

//    in >> u >> v;
//    std::cout << "u-knots: " << u <<  std::endl;
//    std::cout << "v-knots: " << v <<  std::endl;

//    in >> c;
//    d1 = u.getDim()-c.getDim1()-1;
//    d2 = v.getDim()-c.getDim2()-1;
//    std::cout << "points: " << c <<  std::endl;
//    std::cout << "grad: " << d1 << ", " << d2 << std::endl;
////    __ctrl_poly=false;
////    __material.set(amb,dif,spc,shininess,texname);
//}

//*****************************************
// The following is the "included .c file.
//*****************************************


template <typename T>
inline
Controller<T>::Controller(std::ifstream& in) : PBSplineSurf<T>(in,1)
{

  timeb tb;
  ftime(&tb);
  rand.setSeed(tb.time * 1000 + tb.millitm);

  makeWalls();

  Array<Point<T,3>> pt;
  int n = 200;
  genUnikPos(pt, n);

  for(int i=0; i<n; i++ )
    insertNewBall(pt[i]);
}



template <typename T>
void Controller<T>::insertNewBall(Point<T,3>& p) {

  T rad  = 0.17 + 0.07*rand.get();
  T mass = 0.5 + rand.get();
  Vector<T,3> dir( rand.get()*5 - 2.5, rand.get()*5 - 2.5 , 0);
  insertBall(rad, mass, p, dir);
}



template <typename T>
void Controller<T>::genUnikPos(Array<Point<T,3>>& pt, int n) {

  for(int k=0; k<n; k++){
    Point<T,3> p;
    bool to_close;

    do {
      to_close = false;
      T u = getParStartU() + 0.2 + rand.get()*(getParDeltaU()-0.4);
      T v = getParStartV() + 0.2 + rand.get()*(getParDeltaV()-0.4);
      p = getPosition(u,v)+ Vector<T,3>(0,0,0.3);
      for(int i=0; i< pt.size(); i++)
        if((p-pt[i]).getLength()<0.44) {
          to_close=true;
          break;
        }
    } while( to_close );
    pt += p;
    std::cout << pt.size() << std::endl;
  }
}



template <typename T>
void Controller<T>::makeWalls()
{
  Point<T,3> p1 = getPosition( getParStartU(), getParStartV());
  Point<T,3> p2 = getPosition( getParEndU(),   getParStartV());
  Point<T,3> p3 = getPosition( getParEndU(),   getParEndV());
  Point<T,3> p4 = getPosition( getParStartU(), getParEndV());
  Vector<T,3> v1 = p2 - p1;
  Vector<T,3> v2 = p3 - p2;
  Vector<T,3> v3 = p4 - p3;
  Vector<T,3> v4 = p1 - p4;
  UnitVector<T,3> n = v1^v2;

  wall += new PPlane<T>(p1, n, v1);
  wall += new PPlane<T>(p2, n, v2);
  wall += new PPlane<T>(p3, n, v3);
  wall += new PPlane<T>(p4, n, v4);

  for(int i=0; i<wall.size(); i++) {
    wall[i]->setMaterial(GMmaterial::gold());
    wall[i]->toggleDefaultVisualizer();
    wall[i]->sample(2, 2, 1, 1);
    this->insert(wall[i]);
  }
}



template <typename T>
void Controller<T>::insertBall(T r1, double mass, const Point<T,3>& pos, const Vector<T,3>& velocity)
{
  RollingBall<T>* b1= new RollingBall<T>(dynamic_cast<PSurf<T,3>*>(this) , mass, r1);

//  b1->enableDefaultVisualizer();
//  b1->getDefaultVisualizer()->toggleDisplayMode();

  auto p_line_viz = new PSurfParamLinesVisualizer<float,3>(13,13);
  b1->insertVisualizer(p_line_viz);

  b1->sample(21, 8, 1, 1);
  b1->setMaterial(GMmaterial::polishedRed());


  b1->setPosition(pos);
  b1->setVelocity(velocity);

  this->insert(b1);
  ball += b1;

//  std::cout << "Ball[" << ball.getSize()-1 << "] har navnet: " << b1->getName() << std::endl;
}



template <typename T>
void Controller<T>::collisionDetection(double dt)
{
  Array<CollisionObj<T> > cobj;

  // Find all collisions initially
  for(int i=0; i<ball.size(); i++)
  {
    for(int j=i+1; j<ball.size(); j++)
      findBBcollision(dt,0,ball[i],ball[j],cobj);

    for(int j=0; j<wall.size(); j++)
      findBWcollision(dt,0,ball[i],wall[j],cobj);
  }
//  std::cout << " Antall: " ;
  while(cobj.size()>0)
  {
    cobj.sort();
    cobj.makeUnique();

//    std::cout << cobj.size() << ", ";// << cobj[0].getX() << ",";

    CollisionObj<T> co = cobj[0];
    cobj.removeFront();

    computeCollision(dt, co);  // Treat the collisions

    // Update the collisions
    for(int i=0; i<ball.size(); i++)
      if(co.getBall(0) != ball[i] && co.getBall(1) != ball[i])
      {
        findBBcollision(dt,co.getX(),ball[i],co.getBall(0),cobj);
        if(co.getType() == 2)
          findBBcollision(dt,co.getX(),ball[i],co.getBall(1),cobj);
      }
    for(int i=0; i<wall.size(); i++)
    {
      if(co.getSide() != wall[i])
        findBWcollision(dt,co.getX(),co.getBall(0),wall[i],cobj);
      if(co.getType()==2)
        findBWcollision(dt,co.getX(),co.getBall(1),wall[i],cobj);
    }
  }
//  std::cout << std::endl;
}



template <typename T>
void Controller<T>::computeCollision(double dt, CollisionObj<T>& co)
{
  RollingBall<T>* rb1 = co.getBall(0);
  rb1->move(co.getX(),dt);

  if(co.getType()==1)  // BW -- Ball/Wall collision
  {
//      std::cout << "BW-";
    rb1->turn1(dt, co.getSide()->getNormal());
    rb1->makeDs(dt);
  }
  else if(co.getType()==2) // BB -- Ball/Ball collision
  {
//      std::cout << "BB-";
    RollingBall<T>* rb2 = co.getBall(1);
    rb2->move(co.getX(),dt);

    Vector<T,3> d = rb1->getPos( )- rb2->getPos();
    double dd = d*d;
    Vector<T,3> v1 = rb1->getVelocity();
    Vector<T,3> vd1 = ((v1*d)/dd)*d;
//    Vector<T,3> vn1 = v1-vd1;

    Vector<T,3> v2 = rb2->getVelocity();
    Vector<T,3> vd2 = ((v2*d)/dd)*d;
//    Vector<T,3> vn2 = v2-vd2;

    double m1 = rb1->getMass();
    double m2 = rb2->getMass();
    double mm = m1-m2;
    double mp = m1+m2;
    mm /= mp;
    mp = 2/mp;

    v1 += (m2*mp)*vd2 + (mm-1)*vd1;
    v2 += (m1*mp)*vd1 - (mm+1)*vd2;

    rb1->setVelocity(v1);
    rb2->setVelocity(v2);

    rb1->makeDs(dt);
    rb2->makeDs(dt);
  }
}



template <typename T>
void Controller<T>::findBBcollision(double dt, double min_x, RollingBall<T>* b1, RollingBall<T>* b2, Array<CollisionObj<T> >& co)
{
  double r = b1->getRadius()+b2->getRadius();
  Vector<T,3> s1 = b1->getdS()/(1-b1->getX());
  Vector<T,3> s2 = b2->getdS()/(1-b2->getX());
  Vector<T,3> s = s1 - s2;
  Vector<T,3> p = b1->getPos() - b2->getPos() + b2->getX()*s2 - b1->getX()*s1;
  double a = (s*s);
  double b = (p*s);
  double c = p*p-r*r;
  double d = b*b-a*c;

  if(d > 0.0)
  {
    if (std::abs(a)>1e-6)
    {
      double x = -(b+sqrt(d))/a;
      if(x > min_x && x <= 1)
      {
        co.insertAlways(CollisionObj<T>(b1,b2,x));
      }
    } else
    {
      b2->setDs((1-b2->getX())*s1);
    }
  }

}



template <typename T>
void Controller<T>::findBWcollision(double dt, double min_x, RollingBall<T>* b, PPlane<T>* w, Array<CollisionObj<T> >& co)
{
//    bool ttt=false;
  double r = b->getRadius();
  Vector<T,3> ds = b->getdS()/(1-b->getX());
  Vector<T,3> d  = w->getP() - b->getPos();
  Vector<T,3> n  = w->getNormal();
  double a = d*n;
  double c = n*ds;
  if(r > -a)
  {
      //     std::cout << "INNAFOR: " << r+a << std::endl;     ttt = true;
      b->translateParent(2*(r+a)*n);
      a -= 2*(r+a);
  }
//  if(std::abs(c) < 1e-13)// && std::abs(a+r)>1e-14)
//  {
//      b->makeDsOrtogonal(n); // paralell to the wall
//      //      std::cout << "PARALELL: " << c << std::endl;
//   //   return;
//  }

  double x = (a+r)/c - b->getX();
  if(x > min_x && x <= 1)
  {
      co.insertAlways(CollisionObj<T>(b,w,x));
      //          if(ttt) std::cout << " Collisjon - x=" << x << std::endl;
  }

}


template <typename T>
void Controller<T>::localSimulate(double dt)
{
  for(int i=0; i < ball.getSize(); i++)
    ball[i]->makeDs(dt);

  collisionDetection(dt);

//  static int ttt=0;
//  static double dtt=0;
//  if(ttt==100) {
//    double energy=0;
//    for(int i=0; i<ball.getSize(); i++) energy += ball[i]->getEnergy();
//    std::cout << " \t Tid:" << dtt/100 << " \t Energi=" << energy << std::endl;
//    ttt = 0;
//    dtt = 0;
//  } else {
//    ttt++;
//    dtt += dt;
//  }
}

#endif // CONTROLLER_H
