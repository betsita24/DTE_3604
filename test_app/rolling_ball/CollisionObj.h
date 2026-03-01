#ifndef COLLISIONOBJ_H
#define COLLISIONOBJ_H

#include <parametrics/surfaces/gmpplane.h>

#include "RollingBall.h"

using namespace GMlib;

template <class T>
class CollisionObj
{
private:

  RollingBall<T>* _ball[2];
  PPlane<T>*      _side;
  T               _x;
  int             _type;	//1 - ball with plane , 2 - ball with ball.

public:

  CollisionObj() { _x = 0; _type = 0; }
  CollisionObj(RollingBall<T>* ball, PPlane<T>* side, T x)
                 { _ball[0] = ball; _side    = side;  _x = x; _type = 1; }
  CollisionObj(RollingBall<T>* ball, RollingBall<T>* other, T x)
                 { _ball[0] = ball; _ball[1] = other; _x = x; _type = 2; }

  bool operator<(const CollisionObj<T>& c) const  { return _x < c._x; }
  bool operator>(const CollisionObj<T>& c) const  { return c._x < _x; }
  bool operator<=(const CollisionObj<T>& c) const { return !operator>(c); }
  bool operator>=(const CollisionObj<T>& c) const { return !operator<(c); }
  bool operator==(const CollisionObj<T>& c) const;

  RollingBall<T>* getBall(int i)  { return _ball[i]; }
  PPlane<T>*      getSide()       { return _side; }
  int             getType()       { return _type; }
  T               getX()          { return _x; }
};


template <class T>
inline
bool CollisionObj<T>::operator==(const CollisionObj<T>& c)const {

  for(int i=0; i<_type; i++)
    for(int j=0; j<c._type; j++)
      if(_ball[i] == c._ball[j]) return true;
  return false;
}

#endif // COLLISIONOBJ_H
