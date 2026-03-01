#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <gmCoreModule>
#include <gmParametricsModule>

#include "side.h"
#include "RollingBall.h"
#include "CollisionObj.h"

#include <QImage>
//#include <QGLWidget>


template <typename T>
class Controller:public GMlib::SceneObject  {
  GM_SCENEOBJECT(Controller)
public:

  Controller(const GMlib::DMatrix<GMlib::Vector<T,3> >& c);

private:

  GMlib::PBSplineSurf<T>* surf;

  GMlib::Array<RollingBall<T>*> ball;
  GMlib::Array<Side<T>*> wall; QImage img;



  QImage gl_img;

  GMlib::GL::Texture tex;



  void makeWalls(const GMlib::DMatrix<GMlib::Vector<T,3> >& c);
  void InsertBalls(T r1, double mass, const GMlib::Point<T,3>& pos, const GMlib::Vector<T,3>& velosity);

  void collisionDetection(double dt);

  void computeCollision(double dt, CollisionObj<T>& cobj);
  void findBBcollision(double dt, double x, RollingBall<T>* b1, RollingBall<T>* b2, GMlib::Array<CollisionObj<T> >& co);
  void findBWcollision(double dt, double x, RollingBall<T>* b, Side<T>* w, GMlib::Array<CollisionObj<T> >& co);

protected:

  void localSimulate(double dt);
};



//*****************************************
// The following is the "included .c file.
//*****************************************


template <typename T>
inline
Controller<T>::Controller(const GMlib::DMatrix<GMlib::Vector<T,3> >& c):GMlib::PBezierSurf<T>(c)
{
  makeWalls(c);
  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(1.5,1,0), GMlib::Vector<T,3>(2,2,0));
  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(1,0.5,0), GMlib::Vector<T,3>(2,2,0));
  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(1,1,0), GMlib::Vector<T,3>(2,2,0));
  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(1,1.5,0), GMlib::Vector<T,3>(2,2,0));
  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(1,2,0), GMlib::Vector<T,3>(2,2,0));
  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(1,2.5,0), GMlib::Vector<T,3>(2,2,0));
  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(1,3,0), GMlib::Vector<T,3>(2,2,0));
  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(1,3.5,0), GMlib::Vector<T,3>(2,2,0));
  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(1,4,0), GMlib::Vector<T,3>(2,2,0));
  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(1,4.5,0), GMlib::Vector<T,3>(2,2,0));
  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(1.5,0.5,0), GMlib::Vector<T,3>(2,2,0));
  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(1.5,1,0), GMlib::Vector<T,3>(2,2,0));
  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(1.5,1.5,0), GMlib::Vector<T,3>(2,2,0));
  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(1.5,2,0), GMlib::Vector<T,3>(2,2,0));
  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(1.5,2.5,0), GMlib::Vector<T,3>(2,2,0));
  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(1.5,3,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(1.5,3.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(1.5,4,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(1.5,4.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(2,0.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(2,1,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(2,1.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(2,2,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(2,2.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(2,3,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(2,3.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(2,4,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(2,4.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(2.5,0.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(2.5,1,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(2.5,1.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(2.5,2,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(2.5,2.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(2.5,3,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(2.5,3.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(2.5,4,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(2.5,4.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(3,0.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(3,1,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(3,1.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(3,2,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(3,2.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(3,3,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(3,3.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(3,4,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(3,4.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(3.5,0.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(3.5,1,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(3.5,1.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(3.5,2,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(3.5,2.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(3.5,3,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(3.5,3.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(3.5,4,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(3.5,4.5,0), GMlib::Vector<T,3>(2,2,0));

//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(4,0.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(4,1,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(4,1.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(4,2,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(4,2.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(4,3,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(4,3.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(4,4,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(4,4.5,0), GMlib::Vector<T,3>(2,2,0));

//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(4.5,0.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(4.5,1,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(4.5,1.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(4.5,2,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(4.5,2.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(4.5,3,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(4.5,3.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(4.5,4,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(4.5,4.5,0), GMlib::Vector<T,3>(2,2,0));

//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(5,0.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(5,1,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(5,1.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(5,2,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(5,2.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(5,3,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(5,3.5,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(5,4,0), GMlib::Vector<T,3>(2,2,0));
//  InsertBalls(0.2, 1.0, GMlib::Point<float,3>(5,4.5,0), GMlib::Vector<T,3>(2,2,0));


//    InsertBalls(0.4, 1.3, GMlib::Point<T,3>(2,2,0), GMlib::Vector<T,3>(2,2,0));
//    InsertBalls(0.4, 1.3, GMlib::Point<T,3>(5,1,0), GMlib::Vector<T,3>(1,1,0));
//    InsertBalls(0.4, 1.3, GMlib::Point<T,3>(1,4,0), GMlib::Vector<T,3>(-2,1,0));
//    InsertBalls(0.4, 1.3, GMlib::Point<T,3>(3,2,0), GMlib::Vector<T,3>(2,1,0));
//    InsertBalls(0.4, 1.3, GMlib::Point<T,3>(3,1,0), GMlib::Vector<T,3>(4,-1,0));
//    InsertBalls(0.5, 1.5, GMlib::Point<T,3>(5,3,0), GMlib::Vector<T,3>(2,1,0));
//    InsertBalls(0.3, 1.0, GMlib::Point<T,3>(4,2,0), GMlib::Vector<T,3>(-1,1,0));
//    InsertBalls(0.3, 1.0, GMlib::Point<T,3>(1,1,0), GMlib::Vector<T,3>(5,1,0));
//    InsertBalls(0.5, 1.5, GMlib::Point<T,3>(5,4,0), GMlib::Vector<T,3>(1,-1,0));
}

template <typename T>
void Controller<T>::makeWalls(const GMlib::DMatrix<GMlib::Vector<T,3> >& c)
{
//  GMlib::PSurfNormalsVisualizer<float,3>* nor_vis= new GMlib::PSurfNormalsVisualizer<float,3>;

  GMlib::Vector<T,3> h(0,0,0.5);

  GMlib::DMatrix< GMlib::Vector<T,3> > c1(2,c.getDim2());

  for(int i=0; i<c1.getDim2(); i++)
  {
    c1[1][i]= c(0)(i);
    c1[0][i]= c(0)(i) + h;
  }
  Side<T> *s1 = new Side<T>(c1);
  s1->setMaterial(GMlib::GMmaterial::blackRubber());
  s1->toggleDefaultVisualizer();
  s1->replot(2, 2, 1, 1);
  this->insert(s1);
  wall += s1;

  GMlib::DMatrix< GMlib::Vector<T,3> > m=s1->evaluate(0,0,1,1);
  GMlib::UnitVector<T,3> n = s1->getNormal();

  for(int i=0; i<c1.getDim2(); i++)
  {
    c1[0][i]= c(c.getDim1()-1)(i);
    c1[1][i]= c(c.getDim1()-1)(i) + h;
  }
  Side<T> *s3 = new Side<T>(c1);
  s3->setMaterial(GMlib::GMmaterial::jade());
  s3->toggleDefaultVisualizer();
  s3->replot(20, 20, 1, 1);
  this->insert(s3);
  wall += s3;

  m=s3->evaluate(0,0,1,1);
  n = s3->getNormal();

  GMlib::DMatrix< GMlib::Vector<T,3> > c2(2,c.getDim1());

  for(int i=0; i<c2.getDim2(); i++)
  {
    c2[0][i]= c(i)(0);
    c2[1][i]= c(i)(0) + h;
  }
  Side<T> *s2 = new Side<T>(c2);
  s2->setMaterial(GMlib::GMmaterial::jade());
  s2->toggleDefaultVisualizer();
  s2->replot(20, 20, 1, 1);
  this->insert(s2);
  wall += s2;

  m=s2->evaluate(0,0,1,1);
  n = s2->getNormal();

  for(int i=0; i<c2.getDim2(); i++)
  {
    c2[1][i]= c(i)(c.getDim2()-1);
    c2[0][i]= c(i)(c.getDim2()-1) + h;
  }
  Side<T> *s4 = new Side<T>(c2);
  s4->setMaterial(GMlib::GMmaterial::jade());
  s4->toggleDefaultVisualizer();
  s4->replot(20, 20, 1, 1);
  this->insert(s4);
  wall += s4;

  m=s4->evaluate(0,0,1,1);
  n = s4->getNormal();

}



template <typename T>
void Controller<T>::InsertBalls(T r1, double mass, const GMlib::Point<T,3>& pos, const GMlib::Vector<T,3>& velocity)
{
  RollingBall<T>* b1= new RollingBall<T>(dynamic_cast<GMlib::PSurf<T,3>*>(this) , mass, r1);
  b1->enableDefaultVisualizer();
  b1->getDefaultVisualizer()->toggleDisplayMode();
  b1->replot(10, 10, 1, 1);

  b1->setPosition(pos);
  b1->setVelocity(velocity);

  this->insert(b1);
  ball += b1;

//  std::cout << "Ball[" << ball.getSize()-1 << "] har navnet: " << b1->getName() << std::endl;
}



template <typename T>
void Controller<T>::collisionDetection(double dt)
{
  GMlib::Array<CollisionObj<T> > cobj;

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
    rb1->turn1(dt, co.getSide()->getN());
    rb1->makeDs(dt);
  }
  else if(co.getType()==2) // BB -- Ball/Ball collision
  {
//      std::cout << "BB-";
    RollingBall<T>* rb2 = co.getBall(1);
    rb2->move(co.getX(),dt);

    GMlib::Vector<T,3> d = rb1->getPos( )- rb2->getPos();
    double dd = d*d;
    GMlib::Vector<T,3> v1 = rb1->getVelocity();
    GMlib::Vector<T,3> vd1 = ((v1*d)/dd)*d;
//    GMlib::Vector<T,3> vn1 = v1-vd1;

    GMlib::Vector<T,3> v2 = rb2->getVelocity();
    GMlib::Vector<T,3> vd2 = ((v2*d)/dd)*d;
//    GMlib::Vector<T,3> vn2 = v2-vd2;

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
void Controller<T>::findBBcollision(double dt, double min_x, RollingBall<T>* b1, RollingBall<T>* b2, GMlib::Array<CollisionObj<T> >& co)
{
  double r = b1->getRadius()+b2->getRadius();
  GMlib::Vector<T,3> s1 = b1->getdS()/(1-b1->getX());
  GMlib::Vector<T,3> s2 = b2->getdS()/(1-b2->getX());
  GMlib::Vector<T,3> s = s1 - s2;
  GMlib::Vector<T,3> p = b1->getPos() - b2->getPos() + b2->getX()*s2 - b1->getX()*s1;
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
void Controller<T>::findBWcollision(double dt, double min_x, RollingBall<T>* b, Side<T>* w, GMlib::Array<CollisionObj<T> >& co)
{
//    bool ttt=false;
  double r = b->getRadius();
  GMlib::Vector<T,3> ds = b->getdS()/(1-b->getX());
  GMlib::Vector<T,3> d  = w->getP() - b->getPos();
  GMlib::Vector<T,3> n  = w->getN();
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
//double energy=0;
//for(int i=0; i<ball.getSize(); i++) energy += ball[i]->getEnergy();
//  std::cout << " \t Tid:" << dt << " \t Energi=" << energy ;

}

#endif // CONTROLLER_H
