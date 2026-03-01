/******************************************************************************
** Copyright (C) 1994 - 2025 UiT - The Arctic University of Norway
** Contact: online at -> <https://gmlib.online> or <https://gmlib.no>
**
** This file is part of the Geometric Modeling Library, GMlib.
**
** GMlib is free software: you can redistribute it and/or modify it
** under the terms of the GNU Lesser General Public License as published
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
******************************************************************************/





#ifndef GM_PARAMETRICS_SURFACES_SUBDIVSURF_H
#define GM_PARAMETRICS_SURFACES_SUBDIVSURF_H

// std includes+
#include <stdvector.h>

// GMlib includes+
#include <scene/gmsceneobject.h>



namespace GMlib {


class SubDivSurfVisualizer;
class SubDivSurfNormalsVisualizer;


class SubDivSurf : public SceneObject {

  public:

    struct Vertex : public Arrow<float, 3> { // Position and unit normal
      Vertex( const Point<float,3>& p );
      Vertex& operator=( const Point<float,3>& p ){this->setPos(p); return *this;}
    };


    struct Face: public DVector<int> {       // Vertex indices
      DVector<int> edge;
      Face(int d=4);
      Face(int a, int b, int c, int d);
      bool hasEdge(int a,int b) const;
      int  index(int a);
      int  prev(int i);
      int  next(int i);
      int  next2(int i);
      int  edgeIndex(int a);
      int  edgeOpposite(int e);
    };

    struct Edge: public Vector<int,2> {  // Vertex indices
      int face[2];
      Edge(int a = -1, int b = -1);
      bool operator==( const Edge& e ) const;
      int otherFace(int a);
    };


  SubDivSurf( const std::vector<int>& f, const std::vector<int>& idx, const std::vector<Point<float,3>>& p);
  SubDivSurf( const SubDivSurf& copy );

  virtual ~SubDivSurf();

  void replot();

  virtual void         sample(int r) = 0;
  virtual int          noTriangles() {return 0;}

  std::vector<Vertex>& getVertex() { return _v;}
  std::vector<Face>&   getFace()   { return _f;}
  bool                 toggleNormals(float lenght=0.2);

protected:

  // Protected data for the patch
  std::vector<Vertex>    _v;
  std::vector<Edge>      _e;
  std::vector<Face>      _f;

  mutable SubDivSurfVisualizer*        _default_visualizer;
  mutable SubDivSurfNormalsVisualizer* _vis_normal;


  std::vector<std::vector<int>> _u;


  // For init-funksjonen
  virtual void    init( const std::vector<int>& f, const std::vector<int>& idx, const std::vector<Point<float,3>>& p)=0;

  int             finnEdge(int s, int e);

  void            makeEdges(std::vector<Face>& f, std::vector<Edge>& e, int n);
  void            makeU(const std::vector<Face>& f, int n);
  void            makeNormals();
  Vector<float,3> compNormal(std::vector<int>& f, int j);
  void            initVisualizer();

  int             finnIndex(const std::vector<int>& a, int i);

  }; // END class SubDivSurf




inline
std::ostream& operator<<(std::ostream& out, const SubDivSurf::Edge& e) {
  out << e[0] << " " << e[1] << "  " << e.face[0] << " " << e.face[1] << "  " ;
  return out;
}

inline
std::ostream& operator<<(std::ostream& out, const SubDivSurf::Face& f) {
  for(int i=0; i< f.getDim(); i++)   out << f[i] << " ";
  out  << " ";
  for(int i=0; i< f.edge.getDim(); i++)   out << f.edge[i] << " ";
  out <<  " ";
  return out;
}


//*****************************************
// Constructors and destructor           **
//*****************************************

inline
SubDivSurf::SubDivSurf(const std::vector<int>& f, const std::vector<int>& idx, const std::vector<Point<float,3>>& p) {

  _default_visualizer = nullptr;
  _vis_normal = nullptr;
}



inline
SubDivSurf::SubDivSurf( const SubDivSurf& copy ) {

  _default_visualizer = nullptr;
  _vis_normal = nullptr;
  _v = copy._v;
  _e = copy._e;
  _f = copy._f;
}



SubDivSurf::~SubDivSurf() {}




inline
int SubDivSurf::finnEdge(int s, int e) {
  for(String::size_type i=0; i<_e.size(); i++)
    if((_e[i][0]==s && _e[i][1]==e) || (_e[i][1]==s && _e[i][0]==e))
      return i;
  return -1;
}




Vector<float,3> SubDivSurf::compNormal(std::vector<int>& f, int j) {

  Vector<float,3> n(0.0f);
  for(int i=0; i<f.size(); i++) {
    int a,b;
    Face& face =  _f[f[i]];
    for(int k=0; k<face.getDim(); k++)
      if(face[k] == j) {
        if(k==0)                    {a=face[1];   b=face.back();}
        else if(k==face.getDim()-1) {a=face[0];   b=face[face.getDim()-2];}
        else                        {a=face[k+1]; b=face[k-1];}
        break;
      }
    Vector<float,3>  d1 = _v[a].getPos()-_v[j].getPos();
    Vector<float,3>  d2 = _v[b].getPos()-_v[j].getPos();
     n += d2^d1;
  }
  return n.getNormalized();
}





inline
void   SubDivSurf:: makeU(const std::vector<Face>& f, int n) {
// _u er en liste hvor hvert element _u[i] (koblet til _v[i]) er en liste av indekser til vertexer
  _u.clear();
  _u.resize(n);
  for(int i=0; i<f.size(); i++)
    for(int j=0; j<f[i].getDim(); j++)
      _u[f[i][j]].push_back(i);
}





inline
void   SubDivSurf:: makeNormals() {

  makeU(_f, _v.size());
  for(int i=0; i<_u.size(); i++)
    _v[i].setDir(compNormal(_u[i], i));
}





inline
void   SubDivSurf::makeEdges(std::vector<Face>& f, std::vector<Edge>& e, int n) {

  // En vektor hvor
  std::vector<std::vector<Point<int,2>>> u(n);

  for(int i=0; i<f.size(); i++) {
    Face& face = f[i];
    Edge edge(face.back(), face[0]);      // Lager forste edgen fra face
    for(int j=0; j<face.getDim(); j++) {
      std::vector<Point<int,2>>& g = u[edge[0]];
      bool ny = true;
      int k;
      for(k=0; k<g.size(); k++)
        if(g[k][0] == edge[1]){
          ny = false;
          break;
        }
      if(ny) {
        face.edge[j] = e.size();
        edge.face[0] = i;
        Point<int,2> es(edge[0], e.size());
        u[edge[1]].push_back(es);
        e.push_back(edge);
      } else{
        e[g[k][1]].face[1] = i;
        face.edge[j] = g[k][1];
      }
      if(j<face.getDim()-1)
        edge = {face[j],face[j+1]};       // Lager resten av edgene fra face
    }
  }
}


inline
int  SubDivSurf::finnIndex(const std::vector<int>& a, int j){

  for(int i=0; i<a.size(); i++)
      if(a[i] == j) return i;
  return -1;
}



//*******************************
//     Vertex - members
//*******************************

inline
SubDivSurf::Vertex::Vertex(const Point<float,3>& p) {
  this->setPos(p);
}


//inline
//Vertex& SubDivSurf::Vertex::operator=(const Point<float, 3> &p) {
//  this->setPos(p);
//  return *this;
//}





//*******************************
//     Vertex - members
//*******************************

inline
SubDivSurf::Edge::Edge(int a, int b) {
  (*this)[0] = a;
  (*this)[1] = b;
}


inline
bool SubDivSurf::Edge::operator==( const Edge& e ) const{
  return ((*this)[0] == e[0] && (*this)[1] == e[1]) ||
         ((*this)[0] == e[1] && (*this)[1] == e[0]);
}


inline
int SubDivSurf::Edge::otherFace(int a) {
  if(face[0] == a)
    return face[1];
  else if(face[1] == a)
    return face[0]; else
    return -1;
}





//*******************************
//     Face - members
//*******************************

inline
SubDivSurf::Face::Face(int d) {
  this->setDim(d);
  edge.setDim(d);
}


inline
SubDivSurf::Face::Face(int a, int b, int c, int d) {
  this->setDim(4);
  edge.setDim(4);
  (*this)[0]=a;
  (*this)[1]=b;
  (*this)[2]=c;
  (*this)[3]=d;
}


inline
bool SubDivSurf::Face::hasEdge(int a,int b) const {
  for(int i=0; i< this->getDim()-1; i++)
    if(((*this)[i] == a && (*this)[i+1] == b) || ((*this)[i] == b && (*this)[i+1] == a))
      return true;
  if(((*this)[0] == a && this->back() == b) || ((*this)[0] == b && this->back() == a))
    return true;
  return false;
}


inline
int SubDivSurf::Face::index(int a) {
  for(int i=0; i<this->getDim(); i++)
    if(a == (*this)[i])
      return i;
  return -1;
}


inline
int SubDivSurf::Face::prev(int i) {
  if(i == 0)
    return this->back();
  return (*this)[i-1];
}


inline
int SubDivSurf::Face::next(int i) {
  if(i == this->getDim()-1)
    return (*this)[0];
  return (*this)[i+1];
}


inline
int SubDivSurf::Face::next2(int i) {
  if(i == this->getDim()-2)
    return (*this)[0];
  if(i == this->getDim()-1)
    return (*this)[1];
  return (*this)[i+2];
}


inline
int SubDivSurf::Face::edgeIndex(int e) {
  for(int i=0; i<this->getDim(); i++)
    if(e == edge[i]) return i;
  return -1;
}

inline
int SubDivSurf::Face::edgeOpposite(int e) {
  int i = edgeIndex(e);
  if(i == this->getDim()-2)
    return edge[0];
  if(i == this->getDim()-1)
    return edge[1];
  return edge[i+2];
}







} // END namepace GMlib




//***************************
// Visualizers and plotting
//***************************


#include "subdiv1defaultvisualizer.h"
#include "sub_div1normalvisualizer.h"

namespace GMlib {

void SubDivSurf::initVisualizer() {
  _default_visualizer = new SubDivSurfDefaultVisualizer();
  insertVisualizer( _default_visualizer );
  replot();
}


bool SubDivSurf::toggleNormals(float length) {

  if(_vis_normal){
    removeVisualizer(_vis_normal);
    delete _vis_normal;
    _vis_normal = nullptr;
    replot();
    return false;
  } else {
    _vis_normal = new SubDivSurfNormalsVisualizer();
    _vis_normal->setSize(length);
    insertVisualizer( _vis_normal );
    replot();
    return true;
  }
}


void SubDivSurf::replot() {
  Sphere<float,3> s( _v[0].getPos() );
  for( int j = 1; j < _v.size(); j++ )
    s+= _v[j].getPos();
  setSurroundingSphere(s);

  // Replot Visaulizers
  if(_default_visualizer)
    _default_visualizer->replot( this );
  if(_vis_normal)
    _vis_normal->replot( this );
}


template<typename T>
bool isIn(const std::vector<T>& v, const T& a){
  for(int i=0; i<v.size(); i++)
    if(v[i]==a) return true;
  return false;
}

} // END namepace GMlib

#endif // GM_PARAMETRICS_SURFACES_SUBDIVSURF_H

