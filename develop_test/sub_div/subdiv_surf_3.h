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




#ifndef GM_PARAMETRICS_SURFACES_SUBDIVSURF3_H
#define GM_PARAMETRICS_SURFACES_SUBDIVSURF3_H

// std includes+
#include <stdvector.h>

// GMlib includes+
#include <scene/gmsceneobject.h>



namespace GMlib {


class SubDivSurf3Visualizer;
class SubDivSurf3NormalsVisualizer;


// Midt-edge

class SubDivSurf3 : public SubDivSurf {  //******** Midt-Edge ********
  GM_SCENEOBJECT(SubDivSurf3)

  public:

    struct PointI4 : public Point<int,4> {
      PointI4(int i1, int i2, int i3, int i4){
        (*this)[0]= i1; (*this)[1]= i2; (*this)[3]= i3; (*this)[4]= i4;
      }
    };


  SubDivSurf3( const std::vector<int>& f, const std::vector<int>& idx, const std::vector<Point<float,3>>& p, int n=0):SubDivSurf(f,idx,p)
             {_nd=n; init(f, idx, p);}
  SubDivSurf3( const SubDivSurf3& copy ):SubDivSurf(copy) {}
  virtual ~SubDivSurf3() {}

  void sample(int r) override;
  int  noTriangles() override;

protected:
  int    _nd;

  // For init-funksjonen
  void init( const std::vector<int>& f, const std::vector<int>& idx, const std::vector<Point<float,3>>& p) override;

  bool isEdge(const Edge& v, const std::vector<Edge>& e );
  void finnSort(int i_p, std::vector<PointI4>& fe_i);

  }; // END class SubDivSurf3






int  SubDivSurf3::noTriangles() {
  int n=0;
  for(int i=0; i<_f.size(); i++)
    n += _f[i].getDim()-2;
  return n;
}



void SubDivSurf3::init( const std::vector<int>& f, const std::vector<int>& idx, const std::vector<Point<float,3>>& p) {

  if(_nd==0) _nd = p.size();
  // Make all faces that comes initially
  _f.reserve(f.size()-1);
  Face face;
  for(int i=0; i<f.size()-1; i++){
    face.setDim(f[i+1]-f[i]);
    for(int j = f[i]; j<f[i+1]; j++)
      face[j-f[i]] = idx[j];
    _f.push_back(face);
  }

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
      if(reg)  reg = false;
      else     _e.push_back(edg);
    }
  }

  std::cout.precision(2);
  std::cout << "orginal vertices: " << p << std::endl;
  std::cout << "orginal edges: " << _e << std::endl;
  std::cout << "orginal face: " << _f << std::endl;


  _v.reserve(_e.size());

  // Make the new vertices (in R3) in the middle of each edge
  for(int i=0; i<_e.size(); i++)
    _v.push_back((p[_e[i][0]] + p[_e[i][1]])/2.0);

  //*********************************************************


  // Compute the new faces inside the old one

  std::vector<Face>  f_;
  std::vector<Edge>  e_;

  for(int i=0; i<_f.size(); i++){
    Face& fa = _f[i];
    (fa.getDim());
    for(int j=0; j<fa.getDim()-1; j++)
      face[j] = finnEdge(fa[j], fa[j+1]);
    face.back() = finnEdge(fa.back(), fa.front());
    f_.push_back(face);
  }

  // Compute the new faces around each old vertex

  std::vector<PointI4>  f_i;

  for(int i=0; i<_nd; i++){
    f_i.clear();
    finnSort(i, f_i);
    face.setDim(f_i.size());

    // Finne edgene fra vertexen p[i]
    for(int j=0; j< f_i.size(); j++){
      int& n = f_i[j][2]; // indeksen til edgen til hoyre
      face[face.getDim()-1-j] = n;
     }
     f_.push_back(face);
   }

  makeEdges(f_, e_, _v.size());

  _e = e_;
  _f = f_;

  std::cout << "vertices: " << _v.size() << std::endl;
  std::cout << "edges: "    << _e.size() << std::endl;
  std::cout << "face: "     << _f.size() << std::endl;
}



void SubDivSurf3::sample(int r) {

  for(int k=0; k<r; k++){

    std::vector<Vertex>    v_;
    std::vector<Edge>      e_;
    std::vector<Face>      f_;
    v_.reserve(4*_v.size());
    e_.reserve(2*(_f.size() + _e.size() + _v.size()+2));
    f_.reserve(_f.size() + _e.size() + _v.size());

    std::vector<Point<float,3>> face_point;
    std::vector<Point<float,3>> edge_point;

    // Make the vertices in the middle of each edge
    for(int i=0; i<_e.size(); i++)
      v_.push_back((_v[_e[i][0]] + _v[_e[i][1]])/2.0);

    //*********************************************************

    // Compute the new faces inside the old one

    for(int i=0; i<_f.size(); i++){
      Face& f = _f[i];
      Face face(f.getDim());
      for(int j=0; j<f.getDim()-1; j++)
        face[j] = finnEdge(f[j], f[j+1]);
      face.back() = finnEdge(f.back(), f.front());
      f_.push_back(face);
    }

    // Compute the new faces around each old vertices

    std::vector<PointI4>  f_i;

    for(int i=0; i<_v.size(); i++){
      f_i.clear();
      finnSort(i, f_i);
      Face face(f_i.size());

      // Finne edgene fra vertexen p[i]
      for(int j=0; j< f_i.size(); j++){
        int& n = f_i[j][2]; // indeksen til edgen til hoyre
        face[face.getDim()-1-j] = n;
       }
       f_.push_back(face);
     }

    makeEdges(f_, e_, v_.size());


    _v = v_;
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
void SubDivSurf3::finnSort(int i_p, std::vector<PointI4>& fe_i) {
  for(int i = 0; i < _f.size(); i++)
    for(int k = 0; k < _f[i].getDim(); k++)
      if(_f[i][k] == i_p) {
        fe_i.push_back({i,k,0,0});
        break;
      }
  int n = fe_i.size();
  std::vector<Point<int,2>> ab(n);
  for(int i = 0; i < n; i++){
    PointI4& c = fe_i[i];
    int a = c[1] == 0 ? _f[c[0]].back() : _f[c[0]][c[1]-1];
    int b = c[1] == _f[c[0]].getDim()-1 ? _f[c[0]][0] : _f[c[0]][c[1]+1];
    ab[i] = {a, b};
  }
  for(int i = 1; i < n; i++){
    if(ab[i][0] == ab[i-1][1]) continue;
    for(int j= i+1; j<n;j++)
      if(ab[j][0] == ab[i-1][1]) {
        swap(fe_i[i], fe_i[j]);
        swap(ab[i], ab[j]); break;
      }
  }

  for(int i = 0; i < n; i++){
    int e = finnEdge(i_p, ab[i][0]);
    fe_i[i][2] = e;
    fe_i[i][3] = _e[e][0] == i_p ? 0 : 1;
  }
}




// To find out if this patch/face has this given edge

bool SubDivSurf3::isEdge(const Edge& edge, const std::vector<Edge>& e ) {

  for(int i=0; i<e.size(); i++)
    if( edge == e[i]) return true;
  return false;
}

} // END namepace GMlib



#endif // GM_PARAMETRICS_SURFACES_SUBDIVSURF3_H

