#ifndef SIDE_H
#define SIDE_H

#include <parametrics/surfaces/gmpbeziersurf.h>

template <typename T>
class Side:public GMlib::PBezierSurf<T>  {
  GM_SCENEOBJECT(Side)
public:

  Side(const GMlib::DMatrix<GMlib::Vector<T,3> >& c);

  const GMlib::Point<T,3>&  getP();
  const GMlib::Vector<T,3>& getN();

  void rotate(GMlib::Angle a, const GMlib::Vector<float,3>& rot_axel, bool propagate = true ) override;
  void rotateParent(GMlib::Angle a, const GMlib::Vector<float,3>& rot_axel, bool propagate = true ) override;
  void rotateGlobal(GMlib::Angle a, const GMlib::Vector<float,3>& rot_axel, bool propagate = true ) override;
  void rotate(GMlib::Angle a, const GMlib::Point<float,3>& p,const GMlib::UnitVector<float,3>& d, bool propagate = true ) override;
  void rotateParent(GMlib::Angle a, const GMlib::Point<float,3>& p,const GMlib::UnitVector<float,3>& d, bool propagate = true ) override;
  void rotateGlobal(GMlib::Angle a, const GMlib::Point<float,3>& p,const GMlib::UnitVector<float,3>& d, bool propagate = true ) override;

  void translate(const GMlib::Vector<float,3>& trans_vector, bool propagate = true ) override;
  void translateParent(const GMlib::Vector<float,3>& trans_vector, bool propagate = true ) override;
  void translateGlobal(const GMlib::Vector<float,3>& trans_vector, bool propagate = true ) override;

private:
  GMlib::Point<T,3>  pos;
  GMlib::UnitVector<T,3> nor;
  bool _valid;

  void cpPN();

protected:
  void localSimulate(double dt) {}
};


//*****************************************************************
// *.c file
//*****************************************************************


template <typename T>
Side<T>::Side(const GMlib::DMatrix<GMlib::Vector<T,3> >& c):GMlib::PBezierSurf<T>(c)
{
  _valid = false;
}


template <typename T>
inline
const GMlib::Point<T,3>&  Side<T>::getP()
{
    if(!_valid) cpPN(); return pos;
}


template <typename T>
inline
const GMlib::Vector<T,3>& Side<T>::getN()
{
    if(!_valid) cpPN(); return nor;
}


template <typename T>
void Side<T>::cpPN()
{
  GMlib::DMatrix<GMlib::Vector<T,3> > mm = this->evaluateGlobal(0.5,0.5,1,1);
  pos = mm[0][0];
  nor = mm[1][0]^mm[0][1];
  _valid = true;
}


template <typename T>
void Side<T>::rotate(GMlib::Angle a, const GMlib::Vector<float,3>& rot_axel, bool propagate)
{
  GMlib::SceneObject::rotate( a, rot_axel,propagate);
  cpPN();
}

template <typename T>
void Side<T>::rotateParent(GMlib::Angle a, const GMlib::Vector<float,3>& rot_axel, bool propagate)
{
  GMlib::SceneObject::rotateParent( a, rot_axel);
  cpPN();
}

template <typename T>
void Side<T>::rotateGlobal(GMlib::Angle a, const GMlib::Vector<float,3>& rot_axel, bool propagate )
{
  GMlib::SceneObject::rotateGlobal( a, rot_axel);
  cpPN();
}

template <typename T>
void Side<T>::rotate(GMlib::Angle a, const GMlib::Point<float,3>& p,const GMlib::UnitVector<float,3>& d, bool propagate)
{
  GMlib::SceneObject::rotate( a, p, d);
  cpPN();
}

template <typename T>
void Side<T>::rotateParent(GMlib::Angle a, const GMlib::Point<float,3>& p,const GMlib::UnitVector<float,3>& d, bool propagate)
{
  GMlib::SceneObject::rotateParent( a, p, d);
  cpPN();
}

template <typename T>
void Side<T>::rotateGlobal(GMlib::Angle a, const GMlib::Point<float,3>& p,const GMlib::UnitVector<float,3>& d, bool propagate)
{
  GMlib::SceneObject::rotateGlobal( a, p, d);
  cpPN();
}

template <typename T>
void Side<T>::translate(const GMlib::Vector<float,3>& trans_vector, bool propagate)
{
  GMlib::SceneObject::translate( trans_vector);
  cpPN();
}

template <typename T>
void Side<T>::translateParent(const GMlib::Vector<float,3>& trans_vector, bool propagate)
{
  GMlib::SceneObject::translateParent( trans_vector);
  cpPN();
}

template <typename T>
void Side<T>::translateGlobal(const GMlib::Vector<float,3>& trans_vector, bool propagate)
{
  GMlib::SceneObject::translateGlobal( trans_vector);
  cpPN();
}

#endif // SIDE_H
