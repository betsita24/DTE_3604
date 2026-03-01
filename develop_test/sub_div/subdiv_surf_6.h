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




#ifndef GM_PARAMETRICS_SURFACES_SUBDIVSURF6_H
#define GM_PARAMETRICS_SURFACES_SUBDIVSURF6_H

// std includes+
#include <stdvector.h>

// GMlib includes+
#include <scene/gmsceneobject.h>



namespace GMlib {


class SubDivSurfVisualizer;
class SubDivSurfNormalsVisualizer;


class SubDivSurf6 : public SubDivSurf {   //******** Butterfly ********
  GM_SCENEOBJECT(SubDivSurf6)

  public:

  SubDivSurf6( const std::vector<int>& f, const std::vector<int>& idx, const std::vector<Point<float,3>>& p):SubDivSurf(f,idx,p)
             {_w = 0.125; init(f, idx, p); }
  SubDivSurf6( const SubDivSurf6& copy ):SubDivSurf(copy) {_w = copy._w;}
  virtual ~SubDivSurf6() {}

  void sample(int r) override;
  int  noTriangles() override;

protected:

  double _w;

  // For init-funksjonen
  void init( const std::vector<int>& f, const std::vector<int>& idx, const std::vector<Point<float,3>>& p) override;

  Point<int,8> finn8Point(const Edge& edge);
  bool         isEdge(const Edge& edge, const std::vector<Edge>& e );
  Point<int,3> finnSort(Face& face);

  Point<int,2> getNabo(const Edge& e);

  }; // END class SubDivSurf6






int  SubDivSurf6::noTriangles() {

  return _f.size();
}



void SubDivSurf6::init( const std::vector<int>& f, const std::vector<int>& idx, const std::vector<Point<float,3>>& p) {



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
  f_.reserve(3*_f.size());
  e_.reserve(3*_f.size() + 2*_e.size());
  _v.reserve(p.size()+_e.size());

  // Insert the old vertices

  for(int i=0; i<p.size(); i++)
    _v.push_back(p[i]);

  // Make and insert the new vertices, from in the middle of each edge
  for(int i=0; i<_e.size(); i++) {
    Point<int,8> pi = finn8Point(_e[i]);
    _v.push_back((p[pi[0]] + p[pi[1]])/2 + _w*(p[pi[2]] + p[pi[3]]) -
        (_w/2)*(p[pi[4]] + p[pi[5]] + p[pi[6]] + p[pi[7]]));
  }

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



void SubDivSurf6::sample(int r) {

  for(int k=0; k<r; k++){  

    std::vector<Edge>      e_;
    std::vector<Face>      f_;
    f_.reserve(_e.size());
    e_.reserve(3*_f.size());
    _v.reserve(_v.size()+_f.size());


    //*********************************************************

    int vn = _v.size(); // The number of old vertices

    // Make and insert the new vertices, from in the middle of each edge
    for(int i=0; i<_e.size(); i++) {
      Point<int,8> pi = finn8Point(_e[i]);
      _v.push_back((_v[pi[0]] + _v[pi[1]])/2 + _w*(_v[pi[2]] + _v[pi[3]]) -
          (_w/2)*(_v[pi[4]] + _v[pi[5]] + _v[pi[6]] + _v[pi[7]]));
    }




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
Point<int,3> SubDivSurf6::finnSort(Face& face) {

  Point<int,3> ei;
  ei[0] = finnEdge(face[0], face[1]);
  ei[1] = finnEdge(face[1], face[2]);
  ei[2] = finnEdge(face[2], face[0]);
  return ei;
}




// To find out if this patch/face has this given edge

bool SubDivSurf6::isEdge(const Edge& edge, const std::vector<Edge>& e ) {

  for(int i=0; i<e.size(); i++)
    if( edge == e[i]) return true;
  return false;
}




Point<int,2> SubDivSurf6::getNabo(const Edge& e){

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



Point<int,8> SubDivSurf6::finn8Point(const Edge& e){

  Point<int,8> r;
  r[0] = e[0];
  r[1] = e[1];

  std::vector<int> a1, a2;
  for(int i=0; i<_e.size(); i++) {
    Edge& a = _e[i];
    if(e[0] == a[0] && e[1] == a[1]) continue;

    if(e[0] == a[0])      a1.push_back(a[1]);
    else if(e[0] == a[1]) a1.push_back(a[0]);
    else if(e[1] == a[0]) a2.push_back(a[1]);
    else if(e[1] == a[1]) a2.push_back(a[0]);
  }

  std::vector<Point<int,2>> ij;

  for(int i=0; i<a1.size(); i++)
    for(int j=0; j<a2.size(); j++)
      if(a1[i] == a2[j]) ij.push_back({i,j});

  if(ij.size() != 2) {
    std::cerr << "Error in topology 12"<< std::endl;
    return r;
  }
  r[2] = a1[ij[0][0]];
  r[3] = a1[ij[1][0]];
  if(ij[0][0]<ij[1][0]){
    a1.erase(a1.begin()+ij[1][0]);
    a1.erase(a1.begin()+ij[0][0]);
  } else {
    a1.erase(a1.begin()+ij[0][0]);
    a1.erase(a1.begin()+ij[1][0]);
  }
  if(ij[0][1]<ij[1][1]){
    a2.erase(a2.begin()+ij[1][1]);
    a2.erase(a2.begin()+ij[0][1]);
  } else {
    a2.erase(a2.begin()+ij[0][1]);
    a2.erase(a2.begin()+ij[1][1]);
  }

  std::vector<int> i1, i2;
  for(int i=0; i<_e.size(); i++) {
    Edge& a = _e[i];
    if(a[0]==r[2] && a[1]!=r[0] && a[1]!=r[1]) i1.push_back(a[1]);
    if(a[1]==r[2] && a[0]!=r[0] && a[0]!=r[1]) i1.push_back(a[0]);
    if(a[0]==r[3] && a[1]!=r[0] && a[1]!=r[1]) i2.push_back(a[1]);
    if(a[1]==r[3] && a[0]!=r[0] && a[0]!=r[1]) i2.push_back(a[0]);
  }
  int k=4;
  for(int i=0; i<i1.size(); i++)
    if(isIn(a1,i1[i]))
      r[k++] = i1[i];
    else if(isIn(a2,i1[i]))
      r[k++] = i1[i];
  for(int i=0; i<i2.size(); i++)
    if(isIn(a1,i2[i]))
      r[k++] = i2[i];
    else if(isIn(a2,i2[i]))
      r[k++] = i2[i];

//  std::cout << "r = " << r << std::endl;
  return r;
}

} // END namepace GMlib



#endif // GM_PARAMETRICS_SURFACES_SUBDIVSURF6_H

