#ifndef ROLLINGBALL_H
#define ROLLINGBALL_H

#include <parametrics/surfaces/gmpsphere.h>

using namespace GMlib;

template <typename T>
class RollingBall:public PSphere<T>  {
  GM_SCENEOBJECT(RollingBall)
public:
  RollingBall(Vector<T,3>& _g, PSurf<T,3>* s = NULL, double mass = 1, T radius = T(1));

  void   setPosition( const Point<T,3>& p );
  void   setVelocity( const Vector<T,3>& v );
  void   setDs( const Vector<T,3>& ds);

  void   move( double x, double dt);
  void   turn( double dt, const Vector<T,3>& n);
  void   makeDs( double dt);
  void   makeDsOrtogonal(const Vector<T,3>& n);

  const  Vector<T,3>& getdS() const;
  const  Vector<T,3>& getVelocity() const;
  const  Point<T,2>&  par() const {return _par;}

  double getX() const;
  double getEnergy() const;
  double getMass() const;
  const
  Point<T,3>& getPosL() const;

  void   setParEstimate(const Vector<T,2>& e);

  void   translateParentL(const Vector<T,3>& trans_vector);
  void   translateParent(const Vector<float,3>& trans_vector, bool propagate = true ) override;

protected:

  PSurf<T,3> *      _s;

  Vector<T,3>       _v;
  Vector<T,3>       _ds;
  Point<T,3>        _pos_;
  Point<T,2>        _par;
  UnitVector<T,3>   _n;

  double            _mom_in;
  double            _mass;

  double            _energi;
  double            _x;

  int               _state; // 0 = lying still, 1 = rolling on one surface, 2 = rolling on two surfaces, 3 = flying
  Vector<T,2>       _par_estimate;

  const Vector<T,3>& _g;

private:
  void showSlowSpeed();
  void makeDsLocal( double dt);
  void reLocate();

  void localSimulate(double dt) override;
};





//*****************************************
// The following is the "included .c file.
//*****************************************

template <typename T>
inline
RollingBall<T>::RollingBall(Vector<T,3>& g, PSurf<T,3>* s, double mass, T radius):PSphere<T>(radius), _g(g){
  _x  = 0.0;
  _s  = s;
  _mass = mass;
  _mom_in = 2/3.3 * 1/2.0; // Ball med skall med litt tykkelse
  _v  = Vector<T,3>(T(0));
  _ds = Vector<T,3>(T(0));
  _pos_ = Point<T,3>(0.0);
  _state = 1; // Rolling on bottom surface
}



template <typename T>
inline
void RollingBall<T>::setPosition(const Point<T,3>& p){
  T u,v;
  _s->estimateClpPar( p, u, v );
  _s->getClosestPointLocal( p, u, v);
  DMatrix<Vector<T,3> >& m = _s->evaluate(u,v,1,1);
  _n = m[1][0]^m[0][1];
  this->translateParentL(m[0][0]+this->getRadius()*_n);
  _par = {u, v};
}



template <typename T>
inline
void RollingBall<T>::makeDs(double dt){

  makeDsLocal((1-_x)*dt);
}



template <typename T>
inline
void RollingBall<T>::move(double x, double dt){

  double          dx = (x-_x);
  Vector<T,3>     ds = dx*_ds;
  UnitVector<T,3> rv = _n^_ds;
  double          vv = _v*_v;
  double          gh = 2*(_g*ds);

  double          gp = 2*(_g*getPosL());
  double energi = vv - gp;

  if(vv + gh < 0) { // ballen må stopper opp når vv == gh
    double y = -vv/gh; // her er: |gh| > vv, og vi må ha gh = -vv/y = 2*(_g*ds) : vv = -2*(_g*(y*ds))
    this->translateParentL(y*ds);
    this->rotateParent(Angle(y*ds.getLength()/this->getRadius()), rv);
    _v = Vector<T,3>(0.0);
    dx *= (1-y);
    makeDsLocal(dx*dt);
    ds = _ds;
    _ds /= dx;
    gh = 2*(_g*ds);
    std::cout << "Ballen har stoppet!!!" << std::endl;
  }

  // Move and rotate
  translateParentL(ds);
  rotateParent(Angle(ds.getLength()/this->getRadius()), rv);

  // Update velocity
//  T   gv = _v.getLength();
  _v += (dx*dt)*_g;
  _v -= (_v*_n)*_n;


//  if(vv+gh > 0) {   // Juster hastigheten slik at energien bevares
//    _v.setLength(std::sqrt(vv+gh));
//  } else {
//    _v = Vector<T,3>(0.0);
//    std::cout << "UNORMAL ENERGI  - vv = " << vv <<  " - og ps = " << -gh << std::endl;
//  }

  double ggp = 2*(_g*getPosL());

  if(vv+gh > 0) {   // Juster hastigheten slik at energien bevares
    _v.setLength(std::sqrt(vv+gh));
//    std::cout << "NORMAL ENERGI  - vv = " << std::sqrt(vv-gh) <<  " - og ps = " << gh << std::endl;
  } else {
    _v.setLength(0.0);
//    std::cout << "UNORMAL ENERGI  - vv = " << std::sqrt(vv+gh) <<  " - og ps = " << gh << std::endl;
  }

//  double vvv = _v*_v;
//  double energi_2 = vvv - ggp;
//  std::cout << "vv = " <<  vv << "\t vvv = " << vvv << "\t gp = " << gp <<
//               "\t ggp = " << ggp << "\t gh = 2*g*ds = " << gh <<
//               "  \t Energi balanse: " << (energi_2 - energi) << " \t speed = " << _v.getLength() << std::endl;


  _x = x;


//  showSlowSpeed();
}



template <typename T>
inline
void RollingBall<T>::setVelocity(const Vector<T,3>& v){
    _v = v;
//    showSlowSpeed();
}



template <typename T>
inline
void RollingBall<T>::setDs(const Vector<T,3>& ds){
  if(ds.getLength()>1)
    std::cout << "x=" << _x << " \t ds = " << ds << std::endl;
  _ds = ds;
}



template <typename T>
inline
void RollingBall<T>::turn(double dt, const Vector<T,3>& n){
  double y = _v*_v;
  _v -= (2*(_v*n))*n;
  _v -= (_v*_n)*_n;
  double x = _v*_v;
  if(x>0.0000001)
    _v *= sqrt(y/x);
//  showSlowSpeed();
}




template <typename T>
inline
void RollingBall<T>::makeDsOrtogonal(const Vector<T,3>& n){
    _ds -= (_ds*n)*n;
    std::cout << "makeDsOrtogonal" << std::endl;
}



template <typename T>
inline
const Vector<T,3>& RollingBall<T>::getdS() const{
  return _ds;
}



template <typename T>
inline
const Vector<T,3>& RollingBall<T>::getVelocity() const{
  return _v;
}




template <typename T>
inline
double RollingBall<T>::getEnergy() const{
  T vv = _v*_v;
  T p2 = _g*getPosL();
if(p2 != p2)
  std::cout << "Unormal p2: " << getPosL() << std::endl;
if(vv != vv)
  std::cout << "stor vv: " << vv << std::endl;
    return _mass*(0.5*vv - p2);
}



template <typename T>
inline
double RollingBall<T>::getMass() const{
    return _mass;
}



template <typename T>
inline
double RollingBall<T>::getX() const{
    return _x;
}



template <typename T>
inline
const Point<T,3>& RollingBall<T>::getPosL() const{
    return _pos_;
}



template <typename T>
inline
void RollingBall<T>::setParEstimate(const Vector<T,2>& e) {
  _par_estimate = e;
}




//*************************************************************


template <typename T>
void RollingBall<T>::translateParentL(const Vector<T,3>& trans_vector) {

  _pos_ += trans_vector;
  SceneObject::translateParent(trans_vector, false);
//  std::cout << "XX - Lokal pos : " << _pos_ << " og pos: " << getPosL() << std::endl;
  if(trans_vector.getLength()>10)
    std::cout << "feil - trans vektor = " << trans_vector.getLength() << std::endl;
}



template <typename T>
void RollingBall<T>::translateParent(const Vector<float,3>& trans_vector, bool /*propagate*/) {

  _pos_ += trans_vector;
  SceneObject::translateParent(trans_vector, false);
  std::cout << "XX - Lokal pos : " << _pos_ << " og pos: " << getPosL() << std::endl;
  if(trans_vector.getLength()>10)
    std::cout << "feil - trans vektor = " << trans_vector.getLength() << std::endl;
}


//*************************************************************


template <typename T>
inline
void RollingBall<T>::showSlowSpeed(){
//  static int ant=0;
//    double vv = _v.getLength();
//    if(vv<0.01)
//    {
//      ant++;
//      std::cout << "VVVVVVVVVVVVVVel length= " << vv << " antall= " << ant << std::endl;
//    }
}





template <typename T>
inline
void RollingBall<T>::makeDsLocal(double dt){

  static const Point<int,2> a(1,1);

  Vector<T,3>  ds = dt*_v + (0.5*dt*dt)*_g;
  Point<T,3>   pt = this->getPosL() + ds;

  if(!_s->getClosestPointLocal(pt, _par)) {
    std::cout << "cp-feil-" << getName() << " r=" << getRadius() << "\t Pos: " << this->getPosL() << "\t ds: " << ds  << "\t lengde = " << ds.getLength()<<
                 "\t speed=" << _v.getLength() << "\t par = " << _par << "\t pt = " << pt;
    if(_par != _par) {
      std::cout << "NÅ ER VI UTE Å KJOERE !!!" << std::endl;
      reLocate(); return;
    } else {
//      if(_par[0] == _s->getParStartU()) _par[0] += _par_estimate[0];
//      else if(_par[0] == _s->getParEndU()) _par[0] -= _par_estimate[0];
//      if(_par[1] == _s->getParStartV()) _par[1] += _par_estimate[1];
//      else if(_par[1] == _s->getParEndV()) _par[1] -= _par_estimate[1];

      ds -= (ds*_n)*_n;

      std::cout << "\t korrigert ds: " << ds << "\t korrigert lengde = " << ds.getLength() << std::endl;
    }
  } else {
    DMatrix<Vector<T,3> > m = _s->evaluate(_par, a);
    _n  = m[1][0]^m[0][1];
    _ds = m[0][0] + this->getRadius()*_n - this->getPosL();
  }
}



template <typename T>
void RollingBall<T>::reLocate() {


  _s->edit(int(getName()));
}


//*****************************************************************************


template <typename T>
void RollingBall<T>::localSimulate(double dt){
  if(_s) move(1,dt);
  _x = 0;

//  static Point<T,3> cpt(3,2.5,0);
//  Vector<T,3> mve = this->getPosL()-cpt;
//  if(mve.getLength()>3.8)
//  {
//    std::cout << "Vi er utafor = " << mve.getLength();
//    std::cout << " Energi = " << getEnergy() << std::endl;
//  }
//  std::cout << "Denne" << this->getName() << " Energi = " << getEnergy() << std::endl;
}

#endif // ROLLINGBALL_H
