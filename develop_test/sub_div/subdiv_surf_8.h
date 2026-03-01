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




#ifndef GM_PARAMETRICS_SURFACES_SUBDIVSURF8_H
#define GM_PARAMETRICS_SURFACES_SUBDIVSURF8_H

// std includes+
#include <stdvector.h>

#include "subdiv_surf.h"
#include <core/utils/gmtimer.h>



namespace GMlib {

// Catmull-Clark

class SubDivSurf8 : public SubDivSurf {     //******** Kobbelt Quad-interpolation ********
  GM_SCENEOBJECT(SubDivSurf8)

  public:

  SubDivSurf8( const std::vector<int>& f, const std::vector<int>& idx,
               const std::vector<Point<float,3>>& p, int n=0):SubDivSurf(f,idx,p)
             {_w = 1.0/16; _nd = n; init(f, idx, p);}
  SubDivSurf8( const SubDivSurf8& copy ):SubDivSurf(copy) {}

  virtual ~SubDivSurf8() {}

  int     noTriangles() override;
  void    sample(int r) override;

protected:

  double _w;
  int    _nd;

  GMTimer tiden;

  // For init-funksjonen
  void init( const std::vector<int>& f, const std::vector<int>& idx, const std::vector<Point<float,3>>& p) override;
  void    findSortFaces(std::vector<std::vector<int>>& vf);
  void    makeFacePoint(std::vector<Face>& f, int n);
  int     findPrevNextV_index(int i, bool start);

  Point<float,3>  compVpoint3( Edge& e, std::vector<int>& fv, int s);
  Point<float,3>  compVpoint5( Edge& e, std::vector<int>& fv, int s, int i);
  }; // END class SubDivSurf8





int  SubDivSurf8::noTriangles() {
  int n=0;
  for(int i=0; i<_f.size(); i++)
    n += _f[i].getDim()-2;
  return n;
}



void SubDivSurf8::init( const std::vector<int>& f, const std::vector<int>& idx, const std::vector<Point<float,3>>& p) {

  tiden.getMilli(true);

  // Make all vertices that comes initially
  if(_nd==0) _nd = p.size();
  _v.reserve(p.size());
  for(int i=0; i<_nd; i++)
      _v.push_back(p[i]);

  // Make all faces that comes initially
  _f.reserve(f.size()-1);
  Face face(4);
  for(int i=0; i<f.size()-1; i++) {
      face[0] = idx[f[i]];
      face[1] = idx[f[i]+1];
      face[2] = idx[f[i]+2];
      face[3] = idx[f[i]+3];
      _f.push_back(face);
    }

  // Make all edges that comes initially
  makeEdges(_f, _e, _v.size());

  std::cout.precision(2);
  std::cout << "orginal vertices: " << p << std::endl;
  std::cout << "orginal edges: " << _e << std::endl;
  std::cout << "orginal face: " << _f << std::endl;

  std::cout << "tiden er:" << tiden.getMilli() << std::endl;

}






void SubDivSurf8::sample(int r) {

  std::vector<Face> f_;

  for(int k=0; k<r; k++){

    int vn = _v.size();
    f_.clear();
    f_.reserve(4*_f.size());
    _v.reserve(_v.size()+_e.size()+_f.size());
    _e.reserve(2*_e.size()+4*_f.size());

    // For each vertex, we find all faces connected to each vertex
    std::vector<std::vector<int>> vf(_v.size());
    findSortFaces(vf);

    // For all edge, make a new middle point
    //**************************************
    for(int i=0; i<_e.size(); i++) {

      Edge& e = _e[i];

      int n1 = vf[e[0]].size();
      int n2 = vf[e[1]].size();

      Point<float, 3> p[4];
      p[1] = _v[e[0]].getPos();
      p[2] = _v[e[1]].getPos();

      // Vi ser på starten av edgen e, dvs vertex e[0]
      if(n1 == 4)
        p[0] = _v[findPrevNextV_index(i, true)].getPos();
      else if(n1 == 3)
        p[0] = compVpoint3(e, vf[e[0]], 0);
      else if(n1 == 5)
        p[0] = compVpoint5(e, vf[e[0]], 0, i);

      // Vi ser på enden av edgen e, dvs vertex e[1]
      if(n2 == 4)
        p[3] = _v[findPrevNextV_index(i, false)].getPos();
      else if(n2 == 3)
        p[3] = compVpoint3(e, vf[e[1]], 1);
      else if(n2 == 5)
        p[3] = compVpoint5(e, vf[e[1]], 1, i);

      _v.push_back((0.5+_w)*(p[1]+p[2]) - _w*(p[0]+p[3]));
    }

    // For all faces, make the center point
    makeFacePoint(f_, vn);
    _f = f_;

    // Make all edges
    _e.clear();
    makeEdges(_f, _e, _v.size());

    std::cout << "vertices: " << _v.size() << std::endl;
    std::cout << "edges: "    << _e.size() << std::endl;
    std::cout << "face: "     << _f.size() << std::endl;

    std::cout << "tiden er:" << tiden.getMilli() << std::endl;
  }


   makeNormals();
   initVisualizer();
   std::cout << "tiden er:" << tiden.getMilli() << std::endl;
}




void SubDivSurf8::findSortFaces(std::vector<std::vector<int>>& vf){

  for(int i=0; i<_f.size(); i++){
    Face& f = _f[i];
    vf[f[0]].push_back(i);
    vf[f[1]].push_back(i);
    vf[f[2]].push_back(i);
    vf[f[3]].push_back(i);
  }
  for(int i=0; i<vf.size(); i++){   // Sorting conter clockweis - TESTED OK !!
    std::vector<int>& fv = vf[i];
    std::vector<int> ix(fv.size());
    for(int j=0; j<fv.size(); j++)
      ix[j] = _f[fv[j]].index(i);
    for(int j=1; j<fv.size()-1; j++)
      if(_f[fv[j-1]].prev(ix[j-1]) != _f[fv[j]].next(ix[j]))
        for(int k=j+1; k<fv.size(); k++)
          if(_f[fv[j-1]].prev(ix[j-1]) == _f[fv[k]].next(ix[k])) {
            std::swap(fv[j], fv[k]);
            std::swap(ix[j], ix[k]);
            break;
          }
  }
}




int SubDivSurf8::findPrevNextV_index(int i, bool start) {

  Edge& e = _e[i];
  Face& f = _f[e.face[0]];

  if(start){
    Edge& e0 = _e[f.edge[f.index(e[0])]];
    Face& f0 = _f[e0.otherFace(e.face[0])];
    return f0.prev(f0.index(e[0]));
  } else { // end
    int k = f.index(e[1])+1;
    if(k == 4) k = 0;
    Edge& e1 = _e[f.edge[k]];
    Face& f1 = _f[e1.otherFace(e.face[0])];
    return f1.next(f1.index(e[1]));
  }
  return -1;
}




Point<float,3> SubDivSurf8::compVpoint3(Edge& e, std::vector<int>& fv, int s) {

  // Finn indeksen til facen som vender bort fra edgen - e
  int if0 = 0, if1 = 1, if2 = 2;
  if(_f[fv[1]].index(e[1-s]) < 0)       { if0 = 1;  if1 = 2;  if2 = 0; }
  else if(_f[fv[2]].index(e[1-s]) < 0)  { if0 = 2;  if1 = 0;  if2 = 1; }

  Face& f0 = _f[fv[if0]]; // Facen som vender bort fra e (bare 1 for n=3)
  Face& f1 = _f[fv[if1]];
  Face& f2 = _f[fv[if2]];

  int i0 = f0.index(e[s]);
  int i1 = f1.index(e[s]);
  int i2 = f2.index(e[s]);

  Point<float,3> q0 = (_v[f0.next(i0)].getPos()
                     + _v[f1.next(i1)].getPos()
                     + _v[f2.next(i2)].getPos())/3;

//  q0 = 2*q0 - _v[e[1-s]].getPos();

  Point<float,3> q = (-2*_v[f0.next2(i0)].getPos()
                       + _v[f1.next2(i1)].getPos()
                       + _v[f2.next2(i2)].getPos())/3.0;

  return q0 - (_w/(0.5+_w))*q;
}




Point<float,3> SubDivSurf8::compVpoint5(Edge& e, std::vector<int>& fv, int s, int k) {

  int i;
  for(i=0; i< fv.size(); i++)
    if(_f[fv[i]].edgeIndex(k) > -1) break;

  // Finn indeksen til facen som er til venstre for edgen - e
  if(i == 0) {
    if(_f[fv.back()].edgeIndex(k) > -1)
      i = fv.size()-1;
  } else if(_f[i-1].edgeIndex(k) > -1)
    i--;

  // Finn indeksen til facene med start fra facen til venstre for edgen - e
  int if0 = i, if1 = i+1, if2 = i+2, if3 = i+3, if4 = i+4;
  if(if1 >= fv.size()) if1 -= fv.size();
  if(if2 >= fv.size()) if2 -= fv.size();
  if(if3 >= fv.size()) if3 -= fv.size();
  if(if4 >= fv.size()) if4 -= fv.size();

  Face& f0 = _f[fv[if0]];
  Face& f1 = _f[fv[if1]];
  Face& f2 = _f[fv[if2]];
  Face& f3 = _f[fv[if3]];
  Face& f4 = _f[fv[if4]];

  int i0 = f0.index(e[s]);
  int i1 = f1.index(e[s]);
  int i2 = f2.index(e[s]);
  int i3 = f3.index(e[s]);
  int i4 = f4.index(e[s]);

  Point<float,3> q0 = _v[f3.next(i3)].getPos()
                   +  _v[f4.next(i4)].getPos()
                   - (_v[f0.next(i0)].getPos()
                    + _v[f1.next(i1)].getPos()
                    + _v[f2.next(i2)].getPos()
                    + _v[f3.next(i3)].getPos()
                    + _v[f4.next(i4)].getPos())/5.0;
  Point<float,3>  q = _v[f3.next2(i3)].getPos()
                   - (_v[f0.next2(i0)].getPos()
                    + _v[f1.next2(i1)].getPos()
                    + _v[f2.next2(i2)].getPos()
                    + _v[f3.next2(i3)].getPos()
                    + _v[f4.next2(i4)].getPos())/5.0;

  return q0 - (_w/(0.5+_w))*q;
}




void SubDivSurf8::makeFacePoint(std::vector<Face>& f, int n){

  for(int i=0; i<_f.size(); i++) {
    Face& face  = _f[i];

    int e0 = face.edge[0];
    int e1 = face.edge[1];
    int e2 = face.edge[2];
    int e3 = face.edge[3];

    int f0 = _e[e0].otherFace(i);
    int f2 = _e[e2].otherFace(i);

    int e00 = _f[f0].edgeOpposite(e0) + n;
    int e20 = _f[f2].edgeOpposite(e2) + n;

    e0 += n;
    e1 += n;
    e2 += n;
    e3 += n;

    f.push_back(Face(_v.size(), e0, face[0], e1));
    f.push_back(Face(_v.size(), e1, face[1], e2));
    f.push_back(Face(_v.size(), e2, face[2], e3));
    f.push_back(Face(_v.size(), e3, face[3], e0));

    _v.push_back((0.5+_w)*(_v[e0].getPos() + _v[e2].getPos()) - _w*(_v[e00].getPos() + _v[e20].getPos()));



  }
}



} // END namepace GMlib



#endif // GM_PARAMETRICS_SURFACES_SUBDIVSURF8_H

