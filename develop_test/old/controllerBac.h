#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <sys/timeb.h>
#include <iostream>
#include <QImage>

#include <parametrics/surfaces/gmpbsplinesurf.h>
#include <parametrics/surfaces/gmpplane.h>
#include <scene/sceneobjects/gmpathtrack.h>
#include <core/utils/gmrandom.h>

#include "CollisionObj.h"


using namespace GMlib;

template <typename T>
class Controller : public PBSplineSurf<T>  {
  GM_SCENEOBJECT(Controller)
public:

  Controller( std::ifstream& in );

  void insertBallRandom(int n);
  void setPathTrack(int i, int n=500, int stride=10, Color co=GMcolor::white());
  void set(T rad_max=0.25, T rad_divergence=0.3, T density=1, bool compact=false);
  void setEnergyLevel(T level=3);

  void edit(int name) override;

private:

  Array<RollingBall<T>*> ball;
  Array<PPlane<T>*>      wall;

  Random<T> rand;
  T         enegy_level;
  T         r_max;
  T         r_divergence;
  T         density;
  bool      compact;

  double    dt_snitt;
  unsigned long int step = 0;

  void makeWalls();
  void insertBall(T r1, double mass, const Point<T,3>& pos, const Vector<T,3>& velosity);

  void collisionDetection(double dt);

  void computeCollision(double dt, CollisionObj<T>& cobj);
  void findBBcollision(double dt, double x, RollingBall<T>* b1, RollingBall<T>* b2, Array<CollisionObj<T> >& co);
  void findBWcollision(double dt, double x, RollingBall<T>* b, PPlane<T>* w, Array<CollisionObj<T> >& co);

  void genUnikPos(Array<Point<T,3>>& pt, int n);
  void insertNewBall(Point<T,3>& p);

  void sjekkInside(RollingBall<T>* b);

protected:

  Vector<T,3> _g = {0,0,-9.81f};

  void rotateG(Angle a, const Vector<float,3>& rot_axel);

  void rotate(Angle a, const Vector<float,3>& rot_axel, bool propagate = true ) override;
  void rotate(Angle a, const Point<float,3>& p,const UnitVector<float,3>& d, bool propagate = true ) override;
  void rotateParent(Angle a, const Vector<float,3>& rot_axel, bool propagate = true ) override;
  void rotateParent(Angle a, const Point<float,3>& p,const UnitVector<float,3>& d, bool propagate = true ) override;
  void rotateGlobal(Angle a, const Vector<float,3>& rot_axel, bool propagate = true ) override;
  void rotateGlobal(Angle a, const Point<float,3>& p,const UnitVector<float,3>& d, bool propagate = true ) override;
//  void scale(const Point<float,3>& scale_factor, bool propagate = true );
  void translate(const Vector<float,3>& trans_vector, bool propagate = true ) override;
  void translateParent(const Vector<float,3>& trans_vector, bool propagate = true ) override;
  void translateGlobal(const Vector<float,3>& trans_vector, bool propagate = true ) override;

  void localSimulate(double dt) override;
};





//*****************************************
// The following is the "included .c file.
//*****************************************


template <typename T>
inline
Controller<T>::Controller(std::ifstream& in) : PBSplineSurf<T>(in,1) {

  timeb tb;
  ftime(&tb);
  rand.setSeed(tb.time * 1000 + tb.millitm);

  makeWalls();
  set();
  setEnergyLevel();
  dt_snitt = 0.05;

  std::cout.precision(6);
}




template <typename T>
inline
void Controller<T>::insertBallRandom(int n) {

  Array<Point<T,3>> pt;
  genUnikPos(pt, n);

  for(int i=0; i<pt.size(); i++)
    insertNewBall(pt[i]);
}




template <typename T>
inline
void Controller<T>::set(T rad_max, T rad_divergence, T dens, bool compt) {

  r_max         = rad_max;
  r_divergence  = rad_divergence;
  density       = dens;
  compact       = compt;
}




template <typename T>
inline
void Controller<T>::setEnergyLevel(T level) {

  enegy_level  = level;
}



template <typename T>
inline
void Controller<T>::setPathTrack(int i, int n, int stride, Color color) {

  PathTrack* ptr =  new PathTrack(n, stride, color);
  ptr->setLineWidth(2);
  ball[i]->insert(ptr);
  ball[i]->setMaterial(GMmaterial::polishedGreen());

}




template <typename T>
inline
void Controller<T>::insertNewBall(Point<T,3>& p) {

  T rad  = (1 - r_divergence*rand.get())*r_max;
  T mass = M_PI*rad*rad*density;
  if(compact)
    mass *= 1.3333333;
  else
    mass *= 0.25;
  Vector<T,3> dir( rand.get()*enegy_level, rand.get()*enegy_level, 0);
  insertBall(rad, mass, p, dir);
}



template <typename T>
void Controller<T>::genUnikPos(Array<Point<T,3>>& pt, int n) {

  int m = ball.size();
  for(int i=0; i<m; i++)
    pt += ball[i]->getPos();

  for(int k=0; k<n; k++){
    Point<T,3> p;
    bool to_close;
    do {
      to_close = false;
      T u = getParStartU() + rand.get()*getParDeltaU();
      T v = getParStartV() + rand.get()*getParDeltaV();
      p = getPosition(u,v);
      for(int i=0; i<wall.size(); i++)
        if((p-wall[i]->getP())*wall[i]->getNormal() < r_max) {
          to_close = true;
          break;
        }
      if(!to_close)
        for(int i=0; i< pt.size(); i++)
          if((p-pt[i]).getLength()<2*r_max) {
            to_close = true;
            break;
          }
    } while( to_close );
    pt += p;
    std::cout << k << std::endl;
  }



  for(int i=0; i<m; i++)
    pt.pop_front();
}



template <typename T>
void Controller<T>::makeWalls() {

  Point<T,3> p1 = getPosition( getParStartU(), getParStartV());
  Point<T,3> p2 = getPosition( getParEndU(),   getParStartV());
  Point<T,3> p3 = getPosition( getParEndU(),   getParEndV());
  Point<T,3> p4 = getPosition( getParStartU(), getParEndV());
  Vector<T,3> v1 = p2 - p1;
  Vector<T,3> v2 = p3 - p2;
  Vector<T,3> v3 = p4 - p3;
  Vector<T,3> v4 = p1 - p4;
  Vector<T,3> n = v1^v2;
  n.setLength(0.6);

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
void Controller<T>::insertBall(T r1, double mass, const Point<T,3>& pos, const Vector<T,3>& velocity) {

  RollingBall<T>* b1= new RollingBall<T>(_g, dynamic_cast<PSurf<T,3>*>(this) , mass, r1);

  T du = r1/(_c[_c.getDim1()-1][0][0] -_c[0][0][0]);
  T dv = r1/(_c[0][_c.getDim2()-1][1] -_c[0][0][1]);
  Vector<T,2> em(du*getParDeltaU()+0.00001, dv*getParDeltaV()+0.00001);

  auto p_line_viz = new PSurfParamLinesVisualizer<T,3>(13,13);
  b1->insertVisualizer(p_line_viz);

  b1->sample(21, 8, 1, 1);
  b1->setMaterial(GMmaterial::polishedRed());

  b1->setPosition(pos);
  b1->setVelocity(velocity);
  b1->setParEstimate(em);

  this->insert(b1);
  ball += b1;
}



template <typename T>
void Controller<T>::collisionDetection(double dt) {

  Array<CollisionObj<T> > cobj;

  // Find all collisions initially
  for(int i=0; i<ball.size(); i++) {
    for(int j=i+1; j<ball.size(); j++)
      findBBcollision(dt, 0, ball[i], ball[j], cobj);

    for(int j=0; j<wall.size(); j++)
      findBWcollision(dt, 0, ball[i], wall[j], cobj);
  }
//  std::cout << (cobj.size()<10 ? " " : "") << cobj.size() << " ";

  while(cobj.size()>0) {
    cobj.sort();
    cobj.makeUnique();
//    std::cout << cobj.size() << ", ";// << cobj[0].getX() << ",";

    CollisionObj<T> co = cobj[0];
    cobj.removeFront();
    computeCollision(dt, co);  // Treat the collisions

    // Update the collisions
    for(int i=0; i<ball.size(); i++)
      if(co.getBall(0) != ball[i] && co.getBall(1) != ball[i]) {
        findBBcollision(dt, co.getX(), ball[i], co.getBall(0), cobj);
        if(co.getType() == 2)
          findBBcollision(dt, co.getX(), ball[i], co.getBall(1), cobj);
      }
    for(int i=0; i<wall.size(); i++) {
      if(co.getSide() != wall[i])
        findBWcollision(dt, co.getX(), co.getBall(0), wall[i], cobj);
      if(co.getType()==2)
        findBWcollision(dt, co.getX(), co.getBall(1), wall[i], cobj);
    }
  }
//  std::cout << std::endl;
}



template <typename T>
void Controller<T>::computeCollision(double dt, CollisionObj<T>& co) {

  RollingBall<T>* rb1 = co.getBall(0);
  rb1->move(co.getX(),dt);
//sjekkInside(rb1);
  if(co.getType()==1) {             // BW -- Ball/Wall collision
//      std::cout << "BW-";
    rb1->turn(dt, co.getSide()->getNormal());
    rb1->makeDs(dt);
  } else if(co.getType()==2) {      // BB -- Ball/Ball collision
//      std::cout << "BB-";
    RollingBall<T>* rb2 = co.getBall(1);
    rb2->move(co.getX(),dt);
//sjekkInside(rb2);

    Vector<T,3> d = rb1->getPos() - rb2->getPos();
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
    mm /=   mp;
    mp  = 2/mp;

    v1 += (m2*mp)*vd2 + (mm-1)*vd1;
    v2 += (m1*mp)*vd1 - (mm+1)*vd2;

    rb1->setVelocity(v1);
    rb2->setVelocity(v2);

    rb1->makeDs(dt);
    rb2->makeDs(dt);
  }
}



template <typename T>
void Controller<T>::findBBcollision(double dt, double min_x, RollingBall<T>* b1, RollingBall<T>* b2, Array<CollisionObj<T> >& co) {

  double        r = b1->getRadius() + b2->getRadius();
  Vector<T,3> ds1 = b1->getdS()/(1-b1->getX()); // lager vektoren som om x = 0
  Vector<T,3> ds2 = b2->getdS()/(1-b2->getX()); // lager vektoren som om x = 0
  Vector<T,3>  ds = ds1 - ds2;
  Vector<T,3>   p = b1->getPos() - b1->getX()*ds1 - (b2->getPos() - b2->getX()*ds2); // flytter punktene som om x = 0
  double a = ds*ds;
  double b = p*ds;
  double c = p*p - r*r;
  double d = b*b - a*c;

  if(d > 0.0) {  // Vi har reelle løsninger, ellers har vi bare (korteste avstand > r)
    if (std::abs(a)>1e-6) { // De vil eller har kollidere en eller annen gang
      double x = -(b+sqrt(d))/a;
      if(x > min_x && x <= 1) {  // ** De kolliderer i det aktuelle tidsrommet !! **
        co.insertAlways(CollisionObj<T>(b1,b2,x));
      }
    } else {  // Ballene beveger seg med samme hastighet og retning
      b2->setDs((1-b2->getX())*ds1);
    }
  }
}


template <typename T>
inline
void Controller<T>::sjekkInside(RollingBall<T>* b) {

  T x = b->getPos()[0];
  T y = b->getPos()[1];
  T r = b->getRadius();
  if(x-r < -4)
    std::cout << "Ball nr: " << b->getName() << " er utfor ved x-min : " << x-r << std::endl;
  if(x+r >  4)
    std::cout << "Ball nr: " << b->getName() << " er utfor ved x-max : " << x+r << std::endl;
  if(y-r < -4)
    std::cout << "Ball nr: " << b->getName() << " er utfor ved y-min : " << y-r << std::endl;
  if(y+r >  6)
    std::cout << "Ball nr: " << b->getName() << " er utfor ved y-max : " << y+r << std::endl;
}


template <typename T>
void Controller<T>::findBWcollision(double dt, double min_x, RollingBall<T>* b, PPlane<T>* w, Array<CollisionObj<T> >& co) {

//  sjekkInside(b);
  Vector<T,3> ds = b->getdS()/(1-b->getX()); // Forflyttningsvektoren, lager vektoren som om x = 0
  Vector<T,3> d  = w->getP() - (b->getPos() - b->getX()*ds);  // Vektor FRA sentrum av ballen TIL punktet på veggen
  Vector<T,3> n  = w->getNormal();
  double  r = b->getRadius();
  double  a = n*d;
  double  c = n*ds;
  double ar = a+r;
  if(ar > 0 ) {  // && (c*(1-b->getX())) < ar
//std::cout << step << "\t nr: " << b->getName() << "\t radius = " << r <<
//             " \t hastighet: " << (b->getVelocity()).getLength() << "\t avstanden utfor = " << ar <<
//             "\t korrigering = " << (c < 1e-6 ? (1.1*ar/c)*ds : (1.1*ar)*n) <<
//             "\t Blir flyttet: " << (c < 1e-6 ? -(1.1*ar/c)*ds.getLength() : (1.1*ar)) <<
//             "\t c = " << c*(1-b->getX()) << std::endl;
    if(c < -1e-8){
      std::cout << "Flyttes: " << (1.1*ar/c)*ds << std::endl;
      b->translate((1.1*ar/c)*ds);
    } else {
      b->translate((1.1*ar)*n);
//      std::cout << "Flyttes: " << (1.1*ar)*n << "\t med c = " << c << std::endl;
    }
    ar -= (1.1*ar);
  }
//  if(std::abs(c) < 1e-13)// && std::abs(a+r)>1e-14)
//  {
//      b->makeDsOrtogonal(n); // paralell to the wall
//      //     std::cout << "PARALELL: " << a+r << std::endl;
//  }

  double x = ar/c;// - b->getX();

  if(x > min_x && x <= 1) {
      co.insertAlways(CollisionObj<T>(b,w,x));
//      std::cout << " B-W Collisjon - x=" << x << std::endl;
  }

}


template <typename T>
void Controller<T>::edit(int name) { // relocate ball - "name"

  Vector<T,3> velocity(rand.get()*enegy_level, rand.get()*enegy_level, 0);

  int k;
  Array<Point<T,3>> pt;
  for(int i=0; i<ball.size(); i++)
    if(int(ball[i]->getName()) == name)
      k=i;
    else
      pt += ball[i]->getPos();

  Point<T,3> p;
  bool to_close;
  do {
    to_close = false;
    T u = getParStartU() + rand.get()*getParDeltaU();
    T v = getParStartV() + rand.get()*getParDeltaV();
    p = getPosition(u,v);
    for(int i=0; i<wall.size(); i++)
      if((p-wall[i]->getP())*wall[i]->getNormal() < r_max) {
        to_close = true;
        break;
      }
    if(!to_close)
      for(int i=0; i< pt.size(); i++)
        if((p-pt[i]).getLength() < 2*r_max) {
          to_close = true;
          break;
        }
  } while( to_close );

  ball[k]->setPosition(p);
  ball[k]->setVelocity(velocity);
  ball[k]->setDs(Vector<T,3>(0.0));
}




//*************************************************************


template <typename T>
void Controller<T>::rotateG(Angle a, const Vector<float,3>& rot_axel) {

  HqMatrix<float,3> m(-a, rot_axel);
  Vector<float,3> g = _g;
  g = m*g;
  _g = g;
}

template <typename T>
void Controller<T>::rotate(Angle a, const Vector<float,3>& rot_axel, bool /*propagate*/) {

  SceneObject::rotate(a, rot_axel, false);
  rotateG(a, rot_axel);
}

template <typename T>
void Controller<T>::rotate(Angle a, const Point<float,3>& p,const UnitVector<float,3>& d, bool /*propagate*/) {

  SceneObject::rotate(a, p, d, false);
  rotateG(a, d);
}


template <typename T>
void Controller<T>::rotateParent(Angle a, const Vector<float,3>& rot_axel, bool /*propagate*/) {

  SceneObject::rotateParent(a, rot_axel, false);
  rotateG(a, rot_axel);
}

template <typename T>
void Controller<T>::rotateParent(Angle a, const Point<float,3>& p,const UnitVector<float,3>& d, bool /*propagate*/) {

  SceneObject::rotateParent(a, p, d, false);
  rotateG(a, d);
}




template <typename T>
void Controller<T>::rotateGlobal(Angle a, const Vector<float,3>& rot_axel, bool /*propagate*/) {

  SceneObject::rotateGlobal(a, rot_axel, false);
  rotateG(a, rot_axel);
}

template <typename T>
void Controller<T>::rotateGlobal(Angle a, const Point<float,3>& p,const UnitVector<float,3>& d, bool /*propagate*/) {

  SceneObject::rotateGlobal(a, p, d, false);
  rotateG(a, d);
}


template <typename T>
void Controller<T>::translate(const Vector<float,3>& trans_vector, bool /*propagate*/) {

  SceneObject::translate(trans_vector, false);
}

template <typename T>
void Controller<T>::translateParent(const Vector<float,3>& trans_vector, bool /*propagate*/) {

  SceneObject::translateParent(trans_vector, false);
}

template <typename T>
void Controller<T>::translateGlobal(const Vector<float,3>& trans_vector, bool /*propagate*/) {

  SceneObject::translateGlobal(trans_vector, false);
}






template <typename T>
void Controller<T>::localSimulate(double dt) {

  if(dt>2*dt_snitt) dt = 2*dt_snitt;

  for(int i=0; i < ball.getSize(); i++)
    ball[i]->makeDs(dt);

  collisionDetection(dt);

  step++;
  int      frekvens = 1000;
  static int    ttt = 0;
  static double dtt = 0;
  if(ttt==frekvens) {
    double    energy = 0;
    double     speed = 0;
    double max_speed = 0;
    for(int i=0; i<ball.getSize(); i++){
      double spd = (ball[i]->getVelocity()).getLength();
      energy += ball[i]->getEnergy();
      speed  += spd;
      if(spd > max_speed) max_speed = spd;
    }
    std::cout << " \t Tid:" << dtt/frekvens << "\t averege speed: " << speed/ball.getSize() <<
                 "\t max speed: " << max_speed << "\t Energi=" << energy << std::endl;
    ttt = 0;
    dt_snitt = dtt/frekvens;
    dtt = 0;
  } else {
    ttt++;
    dtt += dt;
  }
}

#endif // CONTROLLER_H
