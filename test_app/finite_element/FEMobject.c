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


/*! \file FEMobject.c
 *  \brief FEMobject class function implementations
 */


// stl
//#include <cmath>
//#include "omp.h"


namespace GMlib {


template <typename T>
inline
void   Node<T>::setHight(T z)
{
  _vt->setZ(z);
}



template <typename T>
inline
bool   Node<T>::isThis(TSVertex<T>* vt)
{
  return vt == _vt;
}



template <typename T>
TSEdge<T>*  Node<T>::isNeighbor(Node& n)
{
  auto  edg = _vt->getEdges();

  for(int i=0; i< edg.size(); i++)
    if(n.isThis(edg[i]->getOtherVertex(*_vt)))
      return edg[i];

  return NULL;
}



template <typename T>
inline
Array<TSTriangle<T>*>   Node<T>::getTriangles()
{
  return _vt->getTriangles();
}



template <typename T>
void FEMobject<T>::prepareComputation()
{
  this->triangulateDelaunay();
  std::cout << "triangulation done" << std::endl;
  this->findNodes();
  std::cout << "All nodes are made" << std::endl;
  this->createStiffnessMatrix();
  std::cout << "Stifness matrix is made" << std::endl;
  this->createLoadVector();
  std::cout << "Load vector is made" << std::endl;
  this->invertStiffnessMatrix();
}



template <typename T>
inline
void   FEMobject<T>::uppdateHight(T f)
{
  auto   x = _A*(f*_b);

  for(int i=0; i<_nodes.size(); i++)
    _nodes[i].setHight(x[i]);
}



template <typename T>
inline
void FEMobject<T>::findNodes()
{
  for(int i=0; i< this->size(); i++)
  {
    if((*this)[i].boundary())
      (*this)[i].setZ(T(0));
    else
      _nodes += Node<T>((*this)[i]);
  }
}



template <typename T>
void FEMobject<T>::createStiffnessMatrix()
{
  _A.setDim(_nodes.size(),_nodes.size());
  TSEdge<T> *edg;

  for(int i=0; i<_nodes.size(); i++)
  {
    for(int j=0; j<i; j++)
      if((edg = _nodes[i].isNeighbor(_nodes[j])) != NULL)
      {
        auto d = findVectors(edg);
        T dd = 1/(d[0]*d[0]);

        T ar1 = std::abs(d[0]^d[1]);
        T dh1 = (d[1]*d[0])*dd;
        T h1  = dh1*(1-dh1)/(ar1*ar1*dd);

        T ar2 = std::abs(d[2]^d[0]);
        T dh2 = (d[2]*d[0])*dd;
        T h2  = dh2*(1-dh2)/(ar2*ar2*dd);

        _A[i][j] = _A[j][i] = ((h1-dd)*ar1+(h2-dd)*ar2)/2;
      } else
        _A[i][j] = _A[j][i] = T(0);

    // Diagonal elements, i == j
    _A[i][i] = T(0);
    auto tri = _nodes[i].getTriangles();
    for(int k=0; k<tri.size(); k++)
    {
      auto d = findVectors(tri[k], _nodes[i]);
      _A[i][i] += (d[2]*d[2])/(2.0*std::abs(d[1]^d[0]));
    }
  }
}



template <typename T>
void FEMobject<T>::createLoadVector()
{
  _b.setDim(_nodes.size());

  for(int i=0; i<_nodes.size(); i++)
  {
    auto tri = _nodes[i].getTriangles();

    _b[i] = tri[0]->getArea2D()/3;
    for(int j=1; j<tri.size(); j++)
      _b[i] += tri[j]->getArea2D()/3;
  }
}



template <typename T>
inline
void  FEMobject<T>::invertStiffnessMatrix() {
  _A.invert();
}



template <typename T>
Vector<Vector<T,2>,3> FEMobject<T>::findVectors(TSEdge<T>* edg) {

  auto  tr = edg->getTriangle();
  auto  v1 = tr[0]->getVertices();
  auto  v2 = tr[1]->getVertices();

  Point<T,2> p0, p1, p2, p3;
  p0 = edg->getFirstVertex()->getParameter();
  p1 = edg->getLastVertex()->getParameter();

  for(int i=0; i< 3; i++)
  {
    if(v1[i] != edg->getFirstVertex() && v1[i] != edg->getLastVertex())
      p2 = v1[i]->getParameter();
    if(v2[i] != edg->getFirstVertex() && v2[i] != edg->getLastVertex())
      p3 = v2[i]->getParameter();
  }

  Vector<Vector<T,2>,3> d;
  d[0] = p1-p0;
  d[1] = p2-p0;
  d[2] = p3-p0;

  return d;
}



template <typename T>
inline
Vector<Vector<T,2>,3> FEMobject<T>::findVectors(TSTriangle<T>* tri, Node<T>& s) {

  auto  v = tri->getVertices();

  if(s.isThis(v[1])){ std::swap(v[0],v[1]); std::swap(v[1],v[2]); }
  if(s.isThis(v[2])){ std::swap(v[0],v[2]); std::swap(v[1],v[2]); }

  auto p0 = v[0]->getParameter();
  auto p1 = v[1]->getParameter();
  auto p2 = v[2]->getParameter();

  Vector<Vector<T,2>,3> d;
  d[0] = p2-p0;
  d[1] = p1-p0;
  d[2] = p2-p1;

  return d;
}



template <typename T>
inline
void  FEMobject<T>::setSpeed(double s) {
  _speed = s;
}



template <typename T>
inline
void  FEMobject<T>::setHight(double h) {
  _hight = h;
}



template <typename T>
void FEMobject<T>::localSimulate(double dt) {
  if(dt>0){
    dt *= _speed;

    if(_h >  _hight) _up = false;
    if(_h < -_hight) _up = true;

    if(_up) _h += dt;
    else    _h -= dt;

    this->uppdateHight(T(_h));
    this->computeNormals();
    this->setEditDone(true);
  }
}

} // END namespace GMlib
