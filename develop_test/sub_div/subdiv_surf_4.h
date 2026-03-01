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




#ifndef GM_PARAMETRICS_SURFACES_SUBDIVSURF4_H
#define GM_PARAMETRICS_SURFACES_SUBDIVSURF4_H

// std includes+
#include <stdvector.h>

// GMlib includes+
#include <scene/gmsceneobject.h>



namespace GMlib {


class SubDivSurfVisualizer;
class SubDivSurfNormalsVisualizer;


// Loop


class SubDivSurf4 : public SubDivSurf {  //******** Loop ********
  GM_SCENEOBJECT(SubDivSurf4)

  public:


  SubDivSurf4( const std::vector<int>& f, const std::vector<int>& idx, const std::vector<Point<float,3>>& p, int n=0):SubDivSurf(f,idx,p)
             {_nd=n; init(f, idx, p);}
  SubDivSurf4( const SubDivSurf4& copy ):SubDivSurf(copy) {}
  virtual ~SubDivSurf4() {}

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

  }; // END class SubDivSurf4






int  SubDivSurf4::noTriangles() {

  return _f.size();
}



void SubDivSurf4::init( const std::vector<int>& f, const std::vector<int>& idx, const std::vector<Point<float,3>>& p) {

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

  std::vector<Point<float,3>> edge_point(_e.size());

  // Make new points (in R3) in the middle of each edge
  for(int i=0; i<_e.size(); i++){
    Point<int,2> ie = getNabo(_e[i]);
    edge_point[i] = (3.0/8)*(p[_e[i][0]] + p[_e[i][1]]) +
                    (1.0/8)*(p[ie[0]] + p[ie[1]]);
  }


  std::vector<Face>  f_;
  std::vector<Edge>  e_;
  f_.reserve(4*_f.size());
  e_.reserve(3*_f.size()+2*_e.size());
  _v.reserve(_nd+edge_point.size());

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
    _v.push_back(_alpha[n]*p[i] + ((1-_alpha[n])/n)*pt);
  }

  // Insert the new vertices.
  for(int i=0; i<edge_point.size(); i++)
    _v.push_back(edge_point[i]);

  // Make the new faces

  for(int i=0; i<_f.size(); i++){
    Face& fa = _f[i];
    Point<int,3> pi = finnSort(fa) + Point<int,3>(_nd);
    face[0] = fa[0];
    face[1] = pi[0];
    face[2] = pi[2];
    f_.push_back(face);
    face[0] = pi[0];
    face[1] = fa[1];
    face[2] = pi[1];
    f_.push_back(face);
    face[0] = pi[0];
    face[1] = pi[1];
    face[2] = pi[2];
    f_.push_back(face);
    face[0] = pi[2];
    face[1] = pi[1];
    face[2] = fa[2];
    f_.push_back(face);
  }

  makeEdges(f_, e_, _v.size());

  _e = e_;
  _f = f_;

  std::cout << "vertices: " << _v.size() << std::endl;
  std::cout << "edges: "    << _e.size() << std::endl;
  std::cout << "face: "     << _f.size() << std::endl;
}



void SubDivSurf4::sample(int r) {

  for(int k=0; k<r; k++){

    std::vector<Edge>      e_;
    std::vector<Face>      f_;
    _v.reserve(4*_v.size());
    e_.reserve(2*(_f.size() + _e.size() + _v.size()+2));
    f_.reserve(_f.size() + _e.size() + _v.size());

    std::vector<Point<float,3>> face_point;
    std::vector<Point<float,3>> edge_point;


    //*********************************************************

    int vn = _v.size(); // The number of old vertices

    // Make the new vertices in the middle of each edge
    for(int i=0; i<_e.size(); i++){
      Point<int,2> ie = getNabo(_e[i]);
      _v.push_back((3.0/8)*(_v[_e[i][0]] + _v[_e[i][1]]) +
                      (1.0/8)*(_v[ie[0]] + _v[ie[1]]));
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
      _v[i] = _alpha[n]*_v[i] + ((1-_alpha[n])/n)*pt;
    }

    // Make the new faces

    Face face(3);
    for(int i=0; i<_f.size(); i++){
      Face& fa = _f[i];
      Point<int,3> pi = finnSort(fa) + Point<int,3>(vn);
      face[0] = fa[0];
      face[1] = pi[0];
      face[2] = pi[2];
      f_.push_back(face);
      face[0] = pi[0];
      face[1] = fa[1];
      face[2] = pi[1];
      f_.push_back(face);
      face[0] = pi[0];
      face[1] = pi[1];
      face[2] = pi[2];
      f_.push_back(face);
      face[0] = pi[2];
      face[1] = pi[1];
      face[2] = fa[2];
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
Point<int,3> SubDivSurf4::finnSort(Face& face) {

  Point<int,3> ei;
  ei[0] = finnEdge(face[0], face[1]);
  ei[1] = finnEdge(face[1], face[2]);
  ei[2] = finnEdge(face[2], face[0]);
  return ei;
}




// To find out if this patch/face has this given edge

bool SubDivSurf4::isEdge(const Edge& edge, const std::vector<Edge>& e ) {

  for(int i=0; i<e.size(); i++)
    if( edge == e[i]) return true;
  return false;
}




Point<int,2> SubDivSurf4::getNabo(const Edge& e){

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




void SubDivSurf4::makeAlpha(){
  for (int i=2; i<8; i++)
    _alpha[i] = 3.0/8 + std::pow((3.0/8 + cos(M_2PI/i)/4), 2);
}



} // END namepace GMlib



#endif // GM_PARAMETRICS_SURFACES_SUBDIVSURF4_H

