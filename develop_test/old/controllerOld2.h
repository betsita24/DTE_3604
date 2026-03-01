#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <gmParametricsModule>
#include <QGLWidget>

#include "side.h"
#include "RollingBall.h"
#include "CollisionObj.h"

template <typename T>
class Controller:public GMlib::PBezierSurf<T>  {
  GM_SCENEOBJECT(Controller)
public:
  Controller(const GMlib::DMatrix<GMlib::Vector<T,3> >& c);

  void rotate(Angle a, const Vector<T,3>& rot_axel)
    {DisplayObject::rotate( a, rot_axel); uG();}
  void rotate(Angle a, const Point<T,3>& p,const UnitVector<T,3>& d)
    {DisplayObject::rotate( a, p, d); uG();}
  void rotateGlobal(Angle a, const Vector<T,3>& rot_axel)
    {DisplayObject::rotateGlobal( a, rot_axel); uG();}
  void rotateGlobal(Angle a, const Point<T,3>& p,const UnitVector<T,3>& d)
    {DisplayObject::rotateGlobal( a, p, d); uG();}



protected:
  void localSimulate(double dt);

    GMlib::Vector<T,3> _g = {0,0,-9.81};
    void uG();

private:

  Array<RollingBall<T>*> ball;
  Array<Side<T>*> wall;

  void makeWalls(const GMlib::DMatrix<GMlib::Vector<T,3> >& c);
  void InsertBalls(float r1, const Vector<float,3>& pos);
  void collisionDetection(double dt);
  void computeCollision(double dt, Array<CollisionObj<T> >& cobj);
  void findBBcollision(double dt, double x, RollingBall<T>* b1, RollingBall<T>* b2, Array<CollisionObj<T> >& co);
  void findBWcollision(double dt, double x, RollingBall<T>* b, Side<T>* w, Array<CollisionObj<T> >& co);
};




//*****************************************
// The following is the "included .c file.
//*****************************************


template <typename T>
inline
Controller<T>::Controller(const GMlib::DMatrix<GMlib::Vector<T,3> >& c):GMlib::PBezierSurf<T>(c)
{
  makeWalls(c);
  InsertBalls(0.2, Vector<float,3>(2,2,0.2));

  _g = GMlib::Vector<T,3>(0,0,-9.81);
}

template <typename T>
void Controller<T>::makeWalls(const GMlib::DMatrix<GMlib::Vector<T,3> >& c)
{
  PSurfNormalsVisualizer<float,3>* nor_vis= new PSurfNormalsVisualizer<float,3>;

  Vector<T,3> h(0,0,0.5);

  DMatrix< Vector<T,3> > c1(2,c.getDim2());

  for(int i=0; i<c1.getDim2(); i++)
  {
    c1[1][i]= c(0)(i);
    c1[0][i]= c(0)(i) + h;
  }
  Side<T> *s1 = new Side<T>(c1);
//    PSurfTexVisualizer<float,3> *tex_visu = new PSurfTexVisualizer<float,3>;
//    QImage img = QImage("C:/ALA/GMlibDev/GMStudioDev/Plugins/plugin_1/002.jpg");
//    assert( !img.isNull() );

//    const QImage gl_img = QGLWidget::convertToGLFormat(img);

//    GL::Texture tex;
//    tex.create( GL_TEXTURE_2D );
//    tex.texImage2D( 0, GL_RGB32F, gl_img.width(), gl_img.height(), 0, GL_RGBA, GL_UNSIGNED_BYTE, gl_img.bits() );
//    tex.texParameteri( GL_TEXTURE_MIN_FILTER, GL_LINEAR );
//    tex.texParameteri( GL_TEXTURE_MAG_FILTER, GL_LINEAR );
//    tex.texParameterf( GL_TEXTURE_WRAP_S, GL_REPEAT);
//    tex.texParameterf( GL_TEXTURE_WRAP_T, GL_REPEAT);
//    tex_visu->setTexture(tex);

  s1->setMaterial(GMmaterial::BlackRubber);
  s1->toggleDefaultVisualizer();
//    s1->insertVisualizer(tex_visu);
  s1->replot(2, 2, 1, 1);
  this->insert(s1);
  wall += s1;

  for(int i=0; i<c1.getDim2(); i++)
  {
    c1[0][i]= c(c.getDim1()-1)(i);
    c1[1][i]= c(c.getDim1()-1)(i) + h;
  }
  Side<T> *s3 = new Side<T>(c1);
  s3->setMaterial(GMmaterial::Jade);
  s3->toggleDefaultVisualizer();
//    s1->insertVisualizer(tex_visu);
  s3->replot(20, 20, 1, 1);
  this->insert(s3);
  wall += s3;

  DMatrix< Vector<T,3> > c2(2,c.getDim1());

  for(int i=0; i<c2.getDim2(); i++)
  {
    c2[0][i]= c(i)(0);
    c2[1][i]= c(i)(0) + h;
  }
  Side<T> *s2 = new Side<T>(c2);
  s2->setMaterial(GMmaterial::Jade);
  s2->toggleDefaultVisualizer();
  //    s1->insertVisualizer(tex_visu);
  s2->replot(20, 20, 1, 1);
  this->insert(s2);
  wall += s2;

  for(int i=0; i<c2.getDim2(); i++)
  {
    c2[1][i]= c(i)(c.getDim2()-1);
    c2[0][i]= c(i)(c.getDim2()-1) + h;
  }
  Side<T> *s4 = new Side<T>(c2);
  s4->setMaterial(GMmaterial::Jade);
  s4->toggleDefaultVisualizer();
//   s4->insertVisualizer(nor_vis);
//    s1->insertVisualizer(tex_visu);
  s4->replot(20, 20, 1, 1);
  this->insert(s4);
  wall += s4;
}



template <typename T>
void Controller<T>::InsertBalls(float r1, const Vector<float,3>& p1)
{
  PSurfTexVisualizer<T,3> *tex_visu = new PSurfTexVisualizer<T,3>;
  QImage img = QImage("C:/ALA/GMlibDev/GMStudioDev/Plugins/plugin_1/001.jpg");
  assert( !img.isNull() );
  const QImage gl_img = QGLWidget::convertToGLFormat(img);
  GL::Texture tex;
  tex.create( GL_TEXTURE_2D );
  tex.texImage2D( 0, GL_RGB32F, gl_img.width(), gl_img.height(), 0, GL_RGBA, GL_UNSIGNED_BYTE, gl_img.bits() );
  tex.texParameteri( GL_TEXTURE_MIN_FILTER, GL_LINEAR );
  tex.texParameteri( GL_TEXTURE_MAG_FILTER, GL_LINEAR );
  tex.texParameterf( GL_TEXTURE_WRAP_S, GL_REPEAT);
  tex.texParameterf( GL_TEXTURE_WRAP_T, GL_REPEAT);
  tex_visu->setTexture(tex);

//    T u=0,v=0;
  RollingBall<T>* b1= new RollingBall<T>(_g, this, r1);
//    this->getClosestPoint(p1,u,v);
//    DMatrix<Vector<float,3> > m = this->evaluate(u,v,1,1);
//    b1->translate(m[0][0]+r1*UnitVector<float,3>(m[1][0]^m[0][1]));
//    b1->setMaterial(GMmaterial::Gold);
//    b1->toggleDefaultVisualizer();
  b1->setPosition(p1);
  b1->insertVisualizer(tex_visu);
  b1->replot(20, 20, 1, 1);
  this->insert(b1);
  ball += b1;
}



template <typename T>
void Controller<T>::collisionDetection(double dt)
{
  Array<CollisionObj<T> > cobj;

  // Find alle collisions
  for(int i=0; i<ball.size(); i++)
  {
    for(int j=i+1; j<ball.size(); j++)
      findBBcollision(dt,0,ball[i],ball[j],cobj);
    for(int j=0; j<wall.size(); j++)
      findBWcollision(dt,0,ball[i],wall[j],cobj);
  }

  while(cobj.getSize()>0)
  {
    std::cout << "I-Antallet er:"  << cobj.getSize() << std::endl;

    cobj.sort();
    cobj.makeUnique();
    computeCollision(dt, cobj);
  }

}



template <typename T>
void Controller<T>::computeCollision(double dt, Array<CollisionObj<T> >& cobj)
{
  CollisionObj<T> co = cobj[0];
  cobj.removeFront();

  if(co.getX() > T(0))
    for(int i=0; i < ball.getSize(); i++)
      ball[i]->move(co.getX(),dt);

  if(co.getType()==1)
  {
    RollingBall<T>* rb = co.getBall(0);
    Side<T>*        sd = co.getSide();
    GMlib::Vector<T,3> n = sd->getN();

    rb->turn1(dt, n);

    int k1 = ball.getIndex(rb);
    int k2 = wall.getIndex(sd);
    for(int i=0; i<ball.size(); i++)

      {
        if(i != k1) findBBcollision(dt,co.getX(),ball[i],rb,cobj);
        if(i != k2) findBWcollision(dt,co.getX(),ball[i],sd,cobj);
      }
  }
  else if(co.getType()==2)
  {
    RollingBall<T>* rb = co.getBall(0);
    RollingBall<T>* sd = co.getBall(1);
    GMlib::Vector<T,3> n = rb->getPos();

//    rb->turn1(dt, n);

    int k1 = ball.getIndex(rb);
    int k2 = ball.getIndex(sd);
    for(int i=0; i<ball.size(); i++)

      {
//        if(i != k1) findBBcollision(dt,co.getX(),ball[i],rb,cobj);
//        if(i != k2) findBWcollision(dt,co.getX(),ball[i],sd,cobj);
      }

  }
}


template <typename T>
void Controller<T>::findBBcollision(double dt, double min_x, RollingBall<T>* b1, RollingBall<T>* b2, Array<CollisionObj<T> >& co)
{
  double r = b1->getRadius()+b2->getRadius();
  GMlib::Vector<T,3> p = b1->getPos() - b2->getPos();
  GMlib::Vector<T,3> s = b1->getdS() - b2->getdS();
  double a = 2*(s*s);
  double b = 2*(p*s);
  double c = p*p-r*r;
  double d = b*b-2*a*c;
std::cout << "getpos:"  << b1->getPos() << std::endl;
std::cout << "getlop:"  << b1->getMatrix()[0] << std::endl;
  if(a<1e-5)
  {
    if (abs(c)<1e-5)
    {
      co.insertAlways(CollisionObj<T>(b1,b2,min_x));
      std::cout << "BB-hitt:"  << std::endl;
    }
  }
  else if(d>0)
  {
    double x = -(b+sqrt(d))/a;
    if(x > min_x && x <= 1)
    {
      co.insertAlways(CollisionObj<T>(b1,b2,x));
//      std::cout << "BB2-hitt:"  << std::endl;
    }
  }
}



template <typename T>
void Controller<T>::findBWcollision(double dt, double min_x, RollingBall<T>* b, Side<T>* w, Array<CollisionObj<T> >& co)
{
  double r = b->getRadius();
//  GMlib::Vector<T,3> d = b->getPos() - w->getP();
  GMlib::Vector<T,3> d = Vector<T,3>(b->getMatrix().getCol(3)) - w->getP();
  GMlib::Vector<T,3> N = w->getN();
  double a = r - d*N;
  double c = N*b->getdS();
//  std::cout << "getpos:"  << b->getPos() << std::endl;
//  std::cout << "getlop:"  << Vector<T,3>(b->getMatrix().getCol(3)) << std::endl;
  if(c>-1e-6 && c<0)
  {
    if(abs(a)<1e-6)
    {
      co.insertAlways(CollisionObj<T>(b,w,min_x));
      std::cout << "BS-hitt:"  << std::endl;
    }
  }
  else
  {
    double x = a/c;
    if(x > min_x && x <= 1)
    {
      co.insertAlways(CollisionObj<T>(b,w,x));
      std::cout << "BS2-hitt:"  << x << std::endl;
    }
  }
}


template <typename T>
void Controller<T>::uG()
{
    _g = this->getMatrix()*GMlib::Vector<T,3>(0,0,-9.81);
}

template <typename T>
void Controller<T>::localSimulate(double dt)
{
  for(int i=0; i < ball.getSize(); i++)
    ball[i]->makeDs(dt);
  collisionDetection(dt);
}

#endif // CONTROLLER_H
