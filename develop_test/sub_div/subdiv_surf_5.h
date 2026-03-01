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




#ifndef GM_PARAMETRICS_SURFACES_SUBDIVSURF5_H
#define GM_PARAMETRICS_SURFACES_SUBDIVSURF5_H

// std includes+
#include <stdvector.h>

// GMlib includes+
#include <scene/gmsceneobject.h>



namespace GMlib {


class SubDivSurfVisualizer;
class SubDivSurfNormalsVisualizer;


// Kobbelt sqrt(3)


class SubDivSurf5 : public SubDivSurf { //******** Sqrt(3)-Kobbelt ********
  GM_SCENEOBJECT(SubDivSurf5)

  public:

  SubDivSurf5( const std::vector<int>& f, const std::vector<int>& idx, const std::vector<Point<float,3>>& p, int n=0):SubDivSurf(f,idx,p)
             {_nd=n; init(f, idx, p);}
  SubDivSurf5( const SubDivSurf5& copy ):SubDivSurf(copy) {}
  virtual ~SubDivSurf5() {}

  void sample(int r) override;
  int  noTriangles() override;

protected:
  int    _nd;
  double _alpha[8];

  // For init-funksjonen
  void init( const std::vector<int>& f, const std::vector<int>& idx, const std::vector<Point<float,3>>& p) override;

  bool         isEdge(const Edge& v, const std::vector<Edge>& e );
  Point<int,3> finnSort(Face& face);

  void         makeAlpha();
  Point<int,2> getNabo(const Edge& e);

  }; // END class SubDivSurf5






int  SubDivSurf5::noTriangles() {

  return _f.size();
}



void SubDivSurf5::init( const std::vector<int>& f, const std::vector<int>& idx, const std::vector<Point<float,3>>& p) {

  if(_nd==0) _nd = p.size();
  makeAlpha();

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

std::cout << "alpha = " << _alpha[2] << ", " << _alpha[3] << ", " << _alpha[4] << ", " << _alpha[5] << ", " << _alpha[6] << ", " << _alpha[7] << std::endl;

  std::vector<Point<float,3>> face_point(_f.size());

  // Make new points (in R3) in the middle of each face
  for(int i=0; i<_f.size(); i++)
    face_point[i] = (p[_f[i][0]] + p[_f[i][1]] + p[_f[i][2]])/3;


  std::vector<Face>  f_;
  std::vector<Edge>  e_;
  f_.reserve(_e.size());
  e_.reserve(3*_f.size());
  _v.reserve(_nd+face_point.size());

  // Update the old vertices
  std::vector< std::vector<int> > pe(_nd);
  for(int i=0; i<_e.size(); i++){
    pe[_e[i][0]].push_back(_e[i][1]);
    pe[_e[i][1]].push_back(_e[i][0]);
  }

  for(int i=0; i<_nd; i++){
    int n = pe[i].size();
    Point<float,3> pt = p[pe[i][0]];
    for(int j=1; j<n; j++)
      pt += p[pe[i][j]];
    _v.push_back((1-_alpha[n])*p[i] + (_alpha[n]/n)*pt);
  }

  // Insert the new vertices.
  for(int i=0; i<face_point.size(); i++)
    _v.push_back(face_point[i]);

  // Make the new faces

  for(int i=0; i<_e.size(); i++){
    Edge& ei = _e[i];
    int ix[2];
    for(int k=0, j=0; j<_f.size(); j++)
      if (_f[j].hasEdge(ei[0], ei[1]))
        ix[k++] = j;
    Face& f1 = _f[ix[0]];

    if((f1[0] == ei[0] && f1[1] == ei[1]) ||
       (f1[1] == ei[0] && f1[2] == ei[1]) ||
       (f1[2] == ei[0] && f1[0] == ei[1])){
      face[0] = ei[0];
      face[1] = ix[1] + _nd;
      face[2] = ix[0] + _nd;
      f_.push_back(face);
      face[0] = ei[1];
      face[1] = ix[0] + _nd;
      face[2] = ix[1] + _nd;
      f_.push_back(face);
    } else {
      face[0] = ei[0];
      face[1] = ix[0] + _nd;
      face[2] = ix[1] + _nd;
      f_.push_back(face);
      face[0] = ei[1];
      face[1] = ix[1] + _nd;
      face[2] = ix[0] + _nd;
      f_.push_back(face);
    }
  }

  makeEdges(f_, e_, _v.size());

  _e = e_;
  _f = f_;

  std::cout << "vertices: " << _v.size() << std::endl;
  std::cout << "edges: "    << _e.size() << std::endl;
  std::cout << "face: "     << _f.size() << std::endl;
}



void SubDivSurf5::sample(int r) {

  for(int k=0; k<r; k++){  

    std::vector<Edge>      e_;
    std::vector<Face>      f_;
    f_.reserve(_e.size());
    e_.reserve(3*_f.size());
    _v.reserve(_v.size()+_f.size());


    //*********************************************************

    int vn = _v.size(); // The number of old vertices

    // Make the new vertices in the middle of each face
    for(int i=0; i<_f.size(); i++){
      _v.push_back((_v[_f[i][0]] + _v[_f[i][1]] + _v[_f[i][2]])/3);
    }

    // Uppdate the old vertices.

    std::vector<std::vector<int>> pe(vn);
    for(int i=0; i<_e.size(); i++){
      pe[_e[i][0]].push_back(_e[i][1]);
      pe[_e[i][1]].push_back(_e[i][0]);
    }

    for(int i=0; i<vn; i++){
      int n = pe[i].size();
      Point<float,3> pt = _v[pe[i][0]];
      for(int j=1; j<n; j++)
        pt += _v[pe[i][j]];
      _v[i] = (1-_alpha[n])*_v[i] + (_alpha[n]/n)*pt;
    }


    // Make the new faces

    Face face(3);
    for(int i=0; i<_e.size(); i++){
      Edge& ei = _e[i];
      int ix[2];
      for(int k=0, j=0; j<_f.size(); j++)
        if (_f[j].hasEdge(ei[0], ei[1]))
          ix[k++] = j;
      Face& f1 = _f[ix[0]];

      if((f1[0] == ei[0] && f1[1] == ei[1]) ||
         (f1[1] == ei[0] && f1[2] == ei[1]) ||
         (f1[2] == ei[0] && f1[0] == ei[1])){
        face[0] = ei[0];
        face[1] = ix[1] + vn;
        face[2] = ix[0] + vn;
        f_.push_back(face);
        face[0] = ei[1];
        face[1] = ix[0] + vn;
        face[2] = ix[1] + vn;
        f_.push_back(face);
      } else {
        face[0] = ei[0];
        face[1] = ix[0] + vn;
        face[2] = ix[1] + vn;
        f_.push_back(face);
        face[0] = ei[1];
        face[1] = ix[1] + vn;
        face[2] = ix[0] + vn;
        f_.push_back(face);
      }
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
Point<int,3> SubDivSurf5::finnSort(Face& face) {

  Point<int,3> ei;
  ei[0] = finnEdge(face[0], face[1]);
  ei[1] = finnEdge(face[1], face[2]);
  ei[2] = finnEdge(face[2], face[0]);
  return ei;
}




// To find out if this patch/face has this given edge

bool SubDivSurf5::isEdge(const Edge& edge, const std::vector<Edge>& e ) {

  for(int i=0; i<e.size(); i++)
    if( edge == e[i]) return true;
  return false;
}




Point<int,2> SubDivSurf5::getNabo(const Edge& e){

  std::vector<int> first;
  std::vector<int> second;
  std::vector<int> common;
  for(int i=0; i<_e.size(); i++)
    if(!(e[0] == _e[i][0] && e[1] == _e[i][1])){
      if(e[0] == _e[i][0]) first.push_back(_e[i][1]);
      else if(e[0] == _e[i][1]) first.push_back(_e[i][0]);
      else if(e[1] == _e[i][0]) second.push_back(_e[i][1]);
      else if(e[1] == _e[i][1]) second.push_back(_e[i][0]);
    }

  for(int i=0; i<first.size(); i++)
    for(int j=0; j<second.size(); j++)
      if(first[i] == second[j])
        common.push_back(first[i]);

  return {common[0], common[1]};
}




void SubDivSurf5::makeAlpha(){
  for (int i=2; i<8; i++)
    _alpha[i] = (4.0 - 2.0*cos(M_2PI/i))/9.0;
}



} // END namepace GMlib



#endif // GM_PARAMETRICS_SURFACES_SUBDIVSURF5_H

