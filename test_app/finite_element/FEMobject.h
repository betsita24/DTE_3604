/***************************************************************************
**
** Copyright (C) 1994 Narvik University College
** Contact: GMlib Online Portal at http://episteme.hin.no
**
** This file is part of the Geometric Modeling Library, GMlib.
**
** GMlib is free software: you can redistribute it and/or modify
** it under the terms of the GNU Lesser General Public License as published
** by the Free Software Foundation, either version 3 of the License, or
** (at your option) any later version.
**
** GMlib is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
** GNU Lesser General Public License for more details.
**
** You should have received a copy of the GNU Lesser General Public License
** along with GMlib.  If not, see <http://www.gnu.org/licenses/>.
**
***************************************************************************/



/*! \file FEMobject.h
 *
 *  The finite element solver classes.
 */



#ifndef __FEMOBJECT_H__
#define __FEMOBJECT_H__



// gmlib
#include <trianglesystem/gmtrianglesystem.h>


namespace GMlib {

  template <typename T>
  class Node;

  template <typename T>
  class FEMobject;


  /** \class Node FEMobject.h
   *  \brief The Node class
   *
   *  The class for nodes and finite element basisfunctions
   */
  template <typename T>
  class Node {
  public:

    Node()                {_vt=NULL;}
    Node(TSVertex<T>& vt) {_vt=&vt;}

    void                  setHight(T z);

    bool                  isThis(TSVertex<T>* vt);
    TSEdge<T>*            isNeighbor(Node& n);

    Array<TSTriangle<T>*> getTriangles();

  private:

    TSVertex<T> *_vt;
  };



  /** \class  FEMobject FEMobject.h
   *  \brief  The FEMobject class for finite element solver
   *
   *  This is the finite element solver class.
   */
  template <typename T>
  class  FEMobject : public TriangleFacets<T> {
    GM_SCENEOBJECT(FEMobject)
  public:

    FEMobject( int d = 0 ):TriangleFacets<T>(d),_speed(1.0){}
    FEMobject( const ArrayLX<TSVertex<T> >& v):TriangleFacets<T>(v),_speed(1.0){}
   ~FEMobject(){}

    void                   prepareComputation();
    void                   uppdateHight(T f);

    void                   setSpeed(double s);
    void                   setHight(double h);

  protected:
    void                   findNodes();
    void                   createStiffnessMatrix();
    void                   createLoadVector();
    void                   invertStiffnessMatrix();

    Vector<Vector<T,2>,3>  findVectors(TSEdge<T>* edg);
    Vector<Vector<T,2>,3>  findVectors(TSTriangle<T>* tri, Node<T>& s);

    void                   localSimulate(double dt);

    double                 _speed;

  private:
    ArrayLX<Node<T> >      _nodes;
    DMatrix<T>             _A;
    DVector<T>             _b;

    double _hight  = 0.6;
    double _h      = 0;
    bool   _up     = true;
  };


} // end namespace

// Include implementations
#include "FEMobject.c"

#endif // __FEMOBJECT_H__


