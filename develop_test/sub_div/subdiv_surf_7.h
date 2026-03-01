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




#ifndef GM_PARAMETRICS_SURFACES_SUBDIVSURF7_H
#define GM_PARAMETRICS_SURFACES_SUBDIVSURF7_H

// std includes+
#include <stdvector.h>
#include <algorithm>

// GMlib includes+
#include <scene/gmsceneobject.h>



namespace GMlib {


class SubDivSurfVisualizer;
class SubDivSurfNormalsVisualizer;


class SubDivSurf7 : public SubDivSurf {   //******** Modified Butterfly ********
  GM_SCENEOBJECT(SubDivSurf7)

  public:

  SubDivSurf7( const std::vector<int>& f, const std::vector<int>& idx,
               const std::vector<Point<float,3>>& p):SubDivSurf(f,idx,p)
             {_w = 0; prep(); init(f, idx, p); }

  SubDivSurf7( const SubDivSurf7& copy ):SubDivSurf(copy) {_w = copy._w;}
  virtual ~SubDivSurf7() {}

  void sample(int r) override;
  int  noTriangles() override;

protected:

  double _w;

  double _aa, _bb, _cc, _dd;
  double _mj[10][10];

  // For init-funksjonen
  void init( const std::vector<int>& f, const std::vector<int>& idx, const std::vector<Point<float,3>>& p) override;


  bool         isEdge(const Edge& edge, const std::vector<Edge>& e );
  Point<int,3> finnSort(Face& face);

  void         makeEdgeVertices();

  void         prep();
  int          finnFaceIndex(std::vector<int>& idx, int a, int next);
  void         finnSortIndex(const std::vector<int>& a, int b);

  }; // END class SubDivSurf7






int  SubDivSurf7::noTriangles() {

  return _f.size();
}



void SubDivSurf7::init( const std::vector<int>& f, const std::vector<int>& idx, const std::vector<Point<float,3>>& p) {

  // Make all faces that comes initially
  _f.reserve(f.size()-1);
  Face face(3);
  for(int i=0; i<f.size()-1; i++)
    for(int j = f[i]+1; j<f[i+1]-1; j++){
      face[0] = idx[f[i]];
      face[1] = idx[j];
      face[2] = idx[j+1];
      _f.push_back(face);
    }

  // Make all edges that comes initially
  for(int i=0; i<_f.size(); i++) {
    Edge edge(_f[i][2], _f[i][0]);
    if(!isEdge(edge, _e))
      _e.push_back(edge);
    edge =   {_f[i][0], _f[i][1]};
    if(!isEdge(edge, _e))
      _e.push_back(edge);
    edge =   {_f[i][1], _f[i][2]};
    if(!isEdge(edge, _e))
      _e.push_back(edge);
  }

  std::cout.precision(2);
  std::cout << "orginal vertices: " << p << std::endl;
  std::cout << "orginal edges: " << _e << std::endl;
  std::cout << "orginal face: " << _f << std::endl;

  std::vector<Face>  f_;
  std::vector<Edge>  e_;
  f_.reserve(4*_f.size());
  e_.reserve(3*_f.size() + 2*_e.size());
  _v.reserve(p.size()+_f.size());

  // Insert the old vertices

  for(int i=0; i<p.size(); i++)
    _v.push_back(p[i]);


  // Make and insert the new vertices, from in the middle of each edge

  makeEdgeVertices();


  // Make the new faces

  for(int i=0; i<_f.size(); i++){
    Face& f = _f[i];
    int e[3];
    e[0] = finnEdge(f[0], f[1])+p.size();
    e[1] = finnEdge(f[1], f[2])+p.size();
    e[2] = finnEdge(f[2], f[0])+p.size();
    face[0] =  f[0];
    face[1] =  e[0];
    face[2] =  e[2];
    f_.push_back(face);
    face[0] =  e[0];
    face[1] =  e[1];
    face[2] =  e[2];
    f_.push_back(face);
    face[0] =  e[0];
    face[1] =  f[1];
    face[2] =  e[1];
    f_.push_back(face);
    face[0] =  e[2];
    face[1] =  e[1];
    face[2] =  f[2];
    f_.push_back(face);
  }

  makeEdges(f_, e_, _v.size());

  _e = e_;
  _f = f_;

  std::cout << "vertices: " << _v.size() << std::endl;
  std::cout << "edges: "    << _e.size() << std::endl;
  std::cout << "face: "     << _f.size() << std::endl;
}



void SubDivSurf7::sample(int r) {

  for(int k=0; k<r; k++){  

    std::vector<Edge>      e_;
    std::vector<Face>      f_;
    f_.reserve(4*_f.size());
    e_.reserve(2*_e.size()+3*_f.size());
    _v.reserve(_v.size()+_e.size());


    //*********************************************************

    int vn = _v.size(); // The number of old vertices

    // Make and insert the new vertices, from in the middle of each edge

    makeEdgeVertices();

    // Make the new faces

    Face face(3);
    for(int i=0; i<_f.size(); i++){
      Face& f = _f[i];
      int e[3];
      e[0] = finnEdge(f[0], f[1])+vn;
      e[1] = finnEdge(f[1], f[2])+vn;
      e[2] = finnEdge(f[2], f[0])+vn;
      face[0] =  f[0];
      face[1] =  e[0];
      face[2] =  e[2];
      f_.push_back(face);
      face[0] =  e[0];
      face[1] =  e[1];
      face[2] =  e[2];
      f_.push_back(face);
      face[0] =  e[0];
      face[1] =  f[1];
      face[2] =  e[1];
      f_.push_back(face);
      face[0] =  e[2];
      face[1] =  e[1];
      face[2] =  f[2];
      f_.push_back(face);
    }

    makeEdges(f_, e_, _v.size());

    _e = e_;
    _f = f_;

    std::cout << "vertices: " << _v.size() << std::endl;
    std::cout << "edges: "    << _e.size() << std::endl;
    std::cout << "face: "     << _f.size() << std::endl;
  }

  makeNormals();
  initVisualizer();
}




inline
Point<int,3> SubDivSurf7::finnSort(Face& face) {

  Point<int,3> ei;
  ei[0] = finnEdge(face[0], face[1]);
  ei[1] = finnEdge(face[1], face[2]);
  ei[2] = finnEdge(face[2], face[0]);
  return ei;
}




// To find out if this patch/face has this given edge

bool SubDivSurf7::isEdge(const Edge& edge, const std::vector<Edge>& e ) {

  for(int i=0; i<e.size(); i++)
    if( edge == e[i]) return true;
  return false;
}





void SubDivSurf7::makeEdgeVertices(){

  // First, find all vertex conections
  std::vector<std::vector<int>>  ev(_v.size());

  for(int i=0; i<_f.size(); i++)
    for(int j=0; j<3; j++)
      ev[_f[i][j]].push_back(i);

//  std::cout << "ev = " << ev << std::endl;

  // Sort them
  for(int i=0; i<ev.size(); i++) {
    std::vector<int>& e = ev[i];
    int prev = e[0];
    int next;
    if(_f[prev][0] == i) {
      e[0] = _f[prev][1];
      next = _f[prev][2];
    } else if(_f[prev][1] == i) {
      e[0] = _f[prev][2];
      next = _f[prev][0];
    } else {
      e[0] = _f[prev][0];
      next = _f[prev][1];
    }

    for(int j=1; j<e.size()-1; j++){
      int id = finnFaceIndex( e, j, next);
      e[j] = next;
      next = id;
    }
    e.back() = next;
  }
//  std::cout << "sort ev = " << ev << std::endl;

  // Make the new vertices

  for(int i=0; i<_e.size(); i++) {
    int a = _e[i][0];
    int b = _e[i][1];
    std::vector<int>& ad = ev[a];
    std::vector<int>& bd = ev[b];

    if(ad.size() == 6 && bd.size() == 6){
      int ia = finnIndex(ad, b);
      int ib = finnIndex(bd, a);
      int add[6], bdd[6], q=0;
      for(int k=ia; k<6; k++)
        add[q++] = ad[k];
      for(int k=0; k<ia; k++)
        add[q++] = ad[k];
      q=0;
      for(int k=ib; k<6; k++)
        bdd[q++] = bd[k];
      for(int k=0; k<ib; k++)
        bdd[q++] = bd[k];

//      std::cout << "e[0] = " << a << "e[1] = " << b << " ad = " << ad << " add = " << add[0] << ", "
//                << add[1] << ", " << add[2] << ", " << add[3] << ", " << add[4] << ", " << add[5] <<
//                   " bd = " << bd <<  " bdd = " << bdd[0] << ", "
//                << bdd[1] << ", " << bdd[2] << ", " << bdd[3] << ", " << bdd[4] << ", " << bdd[5] << std::endl;

      _v.push_back(_aa*(_v[a].getPos() + _v[b].getPos()) +
                   _bb*(_v[add[1]].getPos() + _v[bdd[1]].getPos()) +
                   _cc*(_v[add[2]].getPos() + _v[add[4]].getPos() + _v[bdd[2]].getPos() + _v[bdd[4]].getPos()) +
                   _dd*(_v[add[3]].getPos() + _v[bdd[3]].getPos()));
    }
    else {
      Point<float,3> p1 = 0.75*_v[a].getPos();
      Point<float,3> p2 = 0.75*_v[b].getPos();

      if(ad.size() != 6) {
        int ia = finnIndex(ad, b);
        int add[10], q=0;
        for(int k=ia; k<ad.size(); k++)
          add[q++] = ad[k];
        for(int k=0; k<ia; k++)
          add[q++] = ad[k];
        for(int j=0; j<ad.size(); j++)
          p1 += _mj[j][ad.size()]*_v[add[j]].getPos();
      }
      if(bd.size() != 6) {
        int ib = finnIndex(bd, a);
        int bdd[10], q=0;
        for(int k=ib; k<bd.size(); k++)
          bdd[q++] = bd[k];
        for(int k=0; k<ib; k++)
          bdd[q++] = bd[k];
        for(int j=0; j<bd.size(); j++)
          p2 += _mj[j][bd.size()]*_v[bdd[j]].getPos();
      }
      if(ad.size() == 6)
        _v.push_back(p2);
      else if(bd.size() == 6)
        _v.push_back(p1);
      else
        _v.push_back((p1+p2)/2);
    }
  }
}




int SubDivSurf7::finnFaceIndex(std::vector<int>& e, int a, int next){

  for(int i=a; i<e.size(); i++){
    Face& f = _f[e[i]];
    if(f[0] == next) {
      if(i>a) std::swap(e[i], e[a]);
      return f[1];
    }
    if(f[1] == next) {
      if(i>a) std::swap(e[i], e[a]);
      return f[2];
    }
    if(f[2] == next) {
      if(i>a) std::swap(e[i], e[a]);
      return f[0];
    }
  }
  return -1;
}




void SubDivSurf7::prep(){

  _aa = 1.0/2 - _w;
  _bb = 1.0/8 + 2*_w;
  _cc = -1.0/16 - _w;
  _dd = _w;

  _mj[0][3] = 5.0/12; _mj[1][3] = -1.0/12; _mj[2][3] = -1.0/12;
  _mj[0][4] = 3.0/8; _mj[1][4] = 0; _mj[2][4] = -1.0/8;  _mj[3][4] = 0;
  for(int n=5; n< 10; n++)
    for(int j=0; j< n; j++)
      _mj[j][n] = (0.25 + cos(j*M_2PI/n) + 0.5*cos(2.0*j*M_2PI/n))/n;
}



} // END namepace GMlib



#endif // GM_PARAMETRICS_SURFACES_SUBDIVSURF7_H

