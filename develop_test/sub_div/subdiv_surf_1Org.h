/**********************************************************************************
**
** Copyright (C) 1994 Narvik University College
** Contact: GMlib Online Portal at http://episteme.hin.no
**
** This file is part of the Geometric Modeling Library, GMlib.
**
** GMlib is free software: you can redistribute it and/or modify
** it under the terms of the GNU Lesser General Public License as published by
** the Free Software Foundation, either version 3 of the License, or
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
**********************************************************************************/




#ifndef GM_PARAMETRICS_SURFACES_SUBDIVSURF1_H
#define GM_PARAMETRICS_SURFACES_SUBDIVSURF1_H

// std includes+
#include <stdvector.h>
// GMlib includes+
#include <scene/gmsceneobject.h>



namespace GMlib {


class SubDivSurfVisualizer;
class SubDivSurfNormalsVisualizer;


class SubDivSurf1 : public SceneObject {
  GM_SCENEOBJECT(SubDivSurf1)

  public:
    struct Vertex : public Arrow<float, 3> { // Position and unit normal
      Vertex(const Point<float,3>& p) {this->setPos(p);}
      Vertex& operator=(const Point<float,3>& p) {this->setPos(p);}
    };

    struct Face: public DVector<int> {       // Vertex indices
      Face(int d=4) {this->setDim(d); }
      Face(int a=-1, int b=-1, int c=-1, int d=-1) { this->setDim(4);
        (*this)[0]=a; (*this)[1]=b; (*this)[2]=c; (*this)[3]=d; }
      bool hasEdge(int a,int b) const {
        for(int i=0; i< this->getDim()-1; i++)
          if(((*this)[i] == a && (*this)[i+1] == b) || ((*this)[i] == b && (*this)[i+1] == a)) return true;
        if(((*this)[0] == a && this->back() == b) || ((*this)[0] == b && this->back() == a)) return true;
        return false; }
    };

//  struct Face: public Vector<int, 4> { // Vertex indices
//      Face(int a=-1, int b=-1, int c=-1, int d=-1) {
//        (*this)[0]=a; (*this)[1]=b; (*this)[2]=c; (*this)[3]=d; }
//      bool hasEdge(int a,int b) {
//        if( (*this)[0] == a ) { if( (*this)[1] == b || (*this)[2] == b || (*this)[3] == b ) return true; }
//        if( (*this)[1] == a ) { if( (*this)[0] == b || (*this)[2] == b || (*this)[3] == b ) return true; }
//        if( (*this)[2] == a ) { if( (*this)[1] == b || (*this)[0] == b || (*this)[3] == b ) return true; }
//        if( (*this)[3] == a ) { if( (*this)[1] == b || (*this)[2] == b || (*this)[0] == b ) return true; }
//        return false; }
//    };

    struct Edge: public Vector<int,2> {  // Vertex indices
      Edge(int a = -1, int b = -1) {(*this)[0] = a; (*this)[1] = b;}
      bool operator==( const Edge& e ) const{
        return ((*this)[0] == e[0] && (*this)[1] == e[1]) || ((*this)[0] == e[1] && (*this)[1] == e[0]);
      }
    };


  SubDivSurf1( const std::vector<int>& f, const std::vector<int>& idx, const std::vector<Point<float,3>>& p);

  SubDivSurf1( const SubDivSurf1& copy );

  virtual ~SubDivSurf1();

  void sample(int r);
  void replot();

  std::vector<Vertex>& getVertex() { return _v;}
  std::vector<Face>&   getFace()   { return _f;}

protected:

  // Protected data for the patch
  std::vector<Vertex>    _v;
  std::vector<Edge>      _e;
  std::vector<Face>      _f;

  SubDivSurfVisualizer* _default_visualizer;
  SubDivSurfNormalsVisualizer* _vis_normal;

  // For init-funksjonen
  void init( const std::vector<int>& f, const std::vector<int>& idx, const std::vector<Point<float,3>>& p);
  void finnEp(std::vector<int>& ep, int i);
  void finnFp(std::vector<int>& fp, int i, const std::vector<int>& f, const std::vector<int>& idx);

  int  finnEdge(int s, int e);
  void finnEdge(Face& f, std::vector<int>& e_i);
  void finnEdge(std::vector<int>& e,int i);
  void finnFace(std::vector<int>& f,int i);
  Point<int,2> finnFace(int a,int b);
  bool isFace(const Edge& v, const std::vector<int>& idx, int start, int end);

  void            makeNormals();
  Vector<float,3> compNormal(std::vector<int>& f, int j);
  Point<int,3>    compSize(int v, int e, int f, int r);
  void            UppdateEdgePoint(Point<float,3>& ep, const Edge& e, const std::vector<Point<float,3>>& fp);

  void initVisualizer();
  }; // END class SubDivSurf1






//*****************************************
// Constructors and destructor           **
//*****************************************

inline
SubDivSurf1::SubDivSurf1(const std::vector<int>& f, const std::vector<int>& idx, const std::vector<Point<float,3>>& p) {

  _default_visualizer = nullptr;
  _vis_normal = nullptr;
  init(f, idx, p);
}



inline
SubDivSurf1::SubDivSurf1( const SubDivSurf1& copy ) {

  _default_visualizer = nullptr;
  _vis_normal = nullptr;
  _v = copy._v;
  _e = copy._e;
  _f = copy._f;
}



SubDivSurf1::~SubDivSurf1() {}





void SubDivSurf1::init( const std::vector<int>& f, const std::vector<int>& idx, const std::vector<Point<float,3>>& p) {

  // Make all edges that comes initially
  _e.reserve(8*f.size());
  Edge edg;
  bool reg = false;
  for(int i=0; i<f.size()-1; i++){
    edg[0] = idx[f[i+1]-1];
    for(int j = f[i]; j<f[i+1]; j++, edg[0] = edg[1]){
      edg[1] = idx[j];
       for(int k=0; k<_e.size(); k++)
         if(edg == _e[k]){
           reg = true;
           break;
         }
       if(reg)
         reg = false;
       else
         _e.push_back(edg);
    }
  }

  std::vector<Point<float,3>> face_point;
  std::vector<Point<float,3>> edge_point;

  // Make the face points (in R3), in the center of each face
  for(int i=0; i<f.size()-1; i++){
    Point<float,3> q = p[idx[f[i]]];
    for(int j = f[i]+1; j<f[i+1]; j++)
      q += p[idx[j]];
    face_point.push_back(q/(f[i+1]-f[i]));
  }


  // Make the edge points  (in R3) in the middle of each edge
  int n_e = _e.size();
  for(int i=0; i<n_e; i++)
    edge_point.push_back((p[_e[i][0]] + p[_e[i][1]])/2.0);

  //*********************************************************

  // Uppdating the old vertices, formula -- ((n-3)p + 2e + f)/n
  _v.reserve(p.size() + edge_point.size() + face_point.size());
  std::vector<int> ep;
  std::vector<int> fp;

  for(int i=0; i<p.size(); i++){
    ep.clear();
    finnEp(ep, i);
    Point<float,3> qe = edge_point[ep[0]];
    for(int j = 1; j<ep.size(); j++)
      qe += edge_point[ep[j]];
    qe /= ep.size();

    fp.clear();
    finnFp(fp, i, f, idx);
    Point<float,3> qf = face_point[fp[0]];
    for(int j = 1; j<fp.size(); j++)
      qf += face_point[fp[j]];
    qf /= fp.size();

    Vertex a = ((ep.size()-3)*p[i] + 2*qe + qf)/ep.size();
    _v.push_back(a);
  }

  // Uppdating the edge points with the nearest face points, formula -- (e1+e2+f1+f2)/4
  int ne = _v.size();
  for(int i=0; i<edge_point.size(); i++ ){
    Point<float,3> pt(0.0f);
    for(int j=0; j<f.size()-1; j++)
      if(isFace(_e[i], idx, f[j], f[j+1]))
        pt += face_point[j];
    _v.push_back((edge_point[i]+(pt/2))/2);
  }

  int nf = _v.size();
  for(int i=0; i<face_point.size(); i++ )
    _v.push_back(face_point[i]);

  _f.reserve(5*f.size());
  for(int i=0; i< f.size()-1; i++) {
    ep.clear();
    for(int k1=idx[f[i+1]-1], j=f[i]; j<f[i+1]; k1=idx[j++])
      ep.push_back(finnEdge(k1, idx[j]));                       // Number 1
    ep.push_back(ep[0]);
    for(int j=0; j<ep.size()-1; j++){
      _f.push_back({nf+i, ne+ep[j], idx[f[i]+j], ne+ep[j+1]});
      _e.push_back({nf+i, ne+ep[j]});
    }
  }


  for(int i=0; i<n_e; i++) {
    _e.push_back({ne+i, _e[i][1]});
    _e[i][1] = ne+i;
  }

  std::cout.precision(2);
//  std::cout << "face_point: " << face_point << std::endl;
//  std::cout << "edge_point: " << edge_point << std::endl;
//  std::cout << "edges: " << _e << std::endl;
//  std::cout << "vertices: " << _v << std::endl;
//  std::cout << "face: " << _f << std::endl;
}



void SubDivSurf1::sample(int r) {

  Point<int,3> s = compSize(_v.size(), _e.size(), _f.size(), r);
  _v.reserve(s[0]);
  _e.reserve(s[1]);
  _f.reserve(s[2]);

  for(int k=0; k<r; k++){

    std::vector<Point<float,3>> face_point;
    std::vector<Point<float,3>> edge_point;
    face_point.reserve(_f.size());
    edge_point.reserve(_e.size());

    // Make a center point in each face
    for(int i=0; i< _f.size(); i++)
      face_point.push_back((_v[_f[i][0]] + _v[_f[i][1]] + _v[_f[i][2]] + _v[_f[i][3]])/4);

    // Make a center point at each edge
    for(int i=0; i< _e.size(); i++)
      edge_point.push_back((_v[_e[i][0]] + _v[_e[i][1]])/2);

    // For each old vertex, uppdate the value
    std::vector<int> e_i;
    std::vector<int> f_i;
    for(int i=0; i< _v.size(); i++) {
       finnEdge(e_i, i);                                          // Number 3
       finnFace(f_i, i);
       // Finn indeksene til edgene som omringer vertexen
       Point<float,3> qe = edge_point[e_i[0]];
        for(int j = 1; j<e_i.size(); j++)
         qe += edge_point[e_i[j]];
       qe /= e_i.size();
       // Finn indeksene til facene som omringer vertexen
       Point<float,3> qf = face_point[f_i[0]];
        for(int j = 1; j<f_i.size(); j++)
         qf += face_point[f_i[j]];
       qf /= f_i.size();

       _v[i].setPos(((e_i.size()-3)*_v[i].getPos() + 2*qe + qf)/e_i.size()); //done

       e_i.clear();
       f_i.clear();
    }

    // Insert the new face points
    int nf = _v.size();
    for(int i=0; i< face_point.size(); i++)
      _v.push_back(face_point[i]);

    // Insert the new edge points
    int ne = _v.size();
    for(int i=0; i< edge_point.size(); i++) {
      UppdateEdgePoint(edge_point[i], _e[i], face_point);
      _v.push_back(edge_point[i]);
    }

    // Split each face in 4, make 4 faces and 4 edges
    for(int i=0; i< face_point.size(); i++) {
      e_i.clear();
      finnEdge(_f[i], e_i);                                     // Nummer 1
      _f.push_back({nf+i, ne+e_i[1], _f[i][1], ne+e_i[2]});
      _f.push_back({nf+i, ne+e_i[2], _f[i][2], ne+e_i[3]});
      _f.push_back({nf+i, ne+e_i[3], _f[i][3], ne+e_i[0]});
      _f[i][1] = ne+e_i[1]; _f[i][2] = nf+i; _f[i][3] = ne+e_i[0];
      _e.push_back({nf+i, ne+e_i[0]});
      _e.push_back({nf+i, ne+e_i[1]});
      _e.push_back({nf+i, ne+e_i[2]});
      _e.push_back({nf+i, ne+e_i[3]});
     }

    // Split the old edges in two
    for(int i=0; i< edge_point.size(); i++) {
      Edge edg(ne+i, _e[i][1]);
      _e[i][1] = ne+i;
      _e.push_back(edg);
    }
//    std::cout << "_v: " << _v << std::endl;
//    std::cout << "_e: " << _e << std::endl;
//    std::cout << "_f: " << _f << std::endl;
  }
   makeNormals();

   initVisualizer();
}



inline
void SubDivSurf1::finnEdge(Face& f, std::vector<int>& e_i) {
  int i = f[3];
  for(int j=0; j<4; i=f[j++])
    e_i.push_back(finnEdge(f[j], i));
}




inline
void SubDivSurf1::finnEp(std::vector<int>& ep,  int j) {
  for(int i=0; i< _e.size(); i++)
    if(_e[i][0] == j || _e[i][1] == j)
      ep.push_back(i);
}



inline
void SubDivSurf1::finnFp(std::vector<int>& fp,  int j, const std::vector<int>& f, const std::vector<int>& idx) {
  for(int i=0; i< f.size()-1; i++)
    for(int k=f[i]; k<f[i+1]; k++ )
      if(idx[k] == j) {
        fp.push_back(i);
        break;
      }
}



inline
int SubDivSurf1::finnEdge(int s, int e) {
  for(int i=0; i<_e.size(); i++)
    if((_e[i][0]==s && _e[i][1]==e) || (_e[i][1]==s && _e[i][0]==e))
      return i;
  return -1;
}



inline
void SubDivSurf1::finnEdge(std::vector<int>& e, int j) {
  for(int i=0; i<_e.size(); i++)
    if(_e[i][0]==j || _e[i][1]==j)
      e.push_back(i);
}



inline
void SubDivSurf1::finnFace(std::vector<int>& f, int j) {
  for(int i=0; i<_f.size(); i++)
    if(_f[i][0]==j || _f[i][1]==j || _f[i][2]==j || _f[i][3]==j)
      f.push_back(i);
}



inline
Point<int,2> SubDivSurf1::finnFace(int a,int b) {

  Point<int,2> r;
  for(int j=0, i=0; i< _f.size(); i++){
    if(_f[i].hasEdge(a,b)) r[j++] = i;
    if(j>1) break;
  }
  return r;
}




inline
void   SubDivSurf1:: makeNormals() {

  std::vector<int> f;
  for(int i=0; i<_v.size(); i++){
    f.clear();
    finnFace(f, i);
    _v[i].setDir(compNormal(f, i));

  }
}



inline
Vector<float,3> SubDivSurf1::compNormal(std::vector<int>& f, int j) {

  Vector<float,3> n(0.0f);
  for(int i=0; i<f.size(); i++) {
    int a,b;
    Face& face =  _f[f[i]];
    for(int k=0; k<4; k++)
      if(face[k] == j) {
        if(k==0)      {a=face[1];   b=face[3];}
        else if(k==3) {a=face[0];   b=face[2];}
        else          {a=face[k+1]; b=face[k-1];}
      }
    Vector<float,3>  d1 = _v[a].getPos()-_v[j].getPos();
    Vector<float,3>  d2 = _v[b].getPos()-_v[j].getPos();
     n += d1^d2;
  }
  return n.getNormalized();
}




inline
void  SubDivSurf1::UppdateEdgePoint(Point<float,3>& ep, const Edge& e, const std::vector<Point<float,3>>& fp) {
  Point<int,2> a = finnFace(e[0],e[1]);
  ep += (fp[a[0]] + fp[a[1]])/2;
  ep /=2;
}



// To find out if this patch/face has this given edge

bool SubDivSurf1::isFace(const Edge& v, const std::vector<int>& idx, int start, int end){
  bool a = false;
  bool b = false;
  for(int i=start; i<end; i++)
    if(idx[i] == v[0])      a = true;
    else if(idx[i] == v[1]) b = true;
  return a && b;
}


// Recursive function to calculate the finite size of the three main vectors

inline
Point<int,3> SubDivSurf1::compSize(int v, int e, int f, int r) {

  if(r>1) return compSize(v+f+e, 2*e+4*f, 4*f, r-1);
  else    return {v+f+e, 2*e+4*f, 4*f};
}

} // END namepace GMlib




//***************************
// Visualizers and plotting
//***************************


#include "subdiv1defaultvisualizer.h"
#include "sub_div1normalvisualizer.h"

namespace GMlib {

void SubDivSurf1::initVisualizer() {
  _default_visualizer = new SubDivSurfDefaultVisualizer();
  insertVisualizer( _default_visualizer );

  _vis_normal = new SubDivSurfNormalsVisualizer();
  _vis_normal->setSize(0.2);
  insertVisualizer( _vis_normal );

  replot();
}

void SubDivSurf1::replot() {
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

} // END namepace GMlib

#endif // GM_PARAMETRICS_SURFACES_SUBDIVSURF1_H

