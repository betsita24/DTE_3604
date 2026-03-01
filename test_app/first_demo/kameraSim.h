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




#ifndef GM_KAMERASIM_H
#define GM_KAMERASIM_H

// locals
#include "GM_boks.h"


// GMlib includes+
#include <core/types/gmpoint.h>
#include <scene/gmsceneobject.h>
#include <scene/sceneobjects/gmlines.h>
#include <parametrics/surfaces/gmpcone.h>
#include <parametrics/surfaces/gmpcylinder.h>
#include <parametrics/curves/gmpline.h>
#include <parametrics/curves/gmpcircle.h>





namespace GMlib {


class KameraSim : public SceneObject {
  GM_SCENEOBJECT(KameraSim)
  public:


  KameraSim( double size);
  KameraSim( const KameraSim& copy );

  virtual ~KameraSim();

//  void replot();


  void makeFrustrum(bool split = false);

protected:

  // Protected data for the patch
  float                       _size;
  int                         _w; // viewport width
  int                         _h; // viewport hight


  Boks<float>*                _boks;
  PCone<float>*               _linse;
  PCylinder<float>*           _handtak;
  std::vector<PLine<float>*>  _frustrum;

  float                       _near_plane;
  float                       _far_plane;
  float                       _angle_tan;// = 13.0*double(near_plane)/_focal_length;
  Point<float,3>              _frustum_frame[8];
  Point<float,3>              _frustum_split[16];



  // For init-funksjonen
  void    computeFrustumFrame(bool split);

  }; // END class KameraSim





//*****************************************
// Constructors and destructor           **
//*****************************************




inline
KameraSim::KameraSim( double size ) {

  _size = size;
  auto nca = new GMlib::Boks<float>(-2*_size, _size, 1.2*_size, 2*_size);
  nca->replot(5,5,GMmaterial::polishedBronze());
  nca->setVisible(true);
  insert(nca);

  auto ncb = new GMlib::PCylinder<float>(0.2*_size, 0.2*_size, 0.8*_size);
  ncb->toggleDefaultVisualizer();
  ncb->sample(4,20,1,1);
  ncb->setMaterial(GMlib::GMmaterial::blackRubber());
  ncb->rotate(95, Vector<float,3>(1,0,0));
  ncb->translate(Vector<float,3>(0,-_size,_size));
  insert(ncb);

  auto ncc = new GMlib::PCone<float>(0.2*_size,_size);
  ncc->toggleDefaultVisualizer();
  ncc->setMaterial(GMlib::GMmaterial::polishedSilver());
  ncc->sample(4,20,1,1);
  insert(ncc);

  setSurroundingSphere(Sphere<float,3>(Point<float,3>(0.0f), 2*_size));
}

inline
KameraSim::KameraSim( const KameraSim& copy ) {
}



KameraSim::~KameraSim() {}





void KameraSim::makeFrustrum(bool split) {

  _w = 2400;
  _h = 1000;
  _near_plane = 10;
  _far_plane  = 70;
  _angle_tan  = 0.26;
  int l_w = 3;

  computeFrustumFrame(split);
  auto lin = new PLine<float>(_frustum_frame[0], _frustum_frame[1]);
  lin->toggleDefaultVisualizer();
  lin->setColor(GMlib::GMcolor::red());
  lin->setLineWidth(l_w);
  lin->sample(2,0);
  insert(lin);
  lin = new PLine<float>(_frustum_frame[1], _frustum_frame[2]);
  lin->toggleDefaultVisualizer();
  lin->setColor(GMlib::GMcolor::red());
  lin->setLineWidth(l_w);
  lin->sample(2,0);
  insert(lin);
  lin = new PLine<float>(_frustum_frame[0], _frustum_frame[3]);
  lin->toggleDefaultVisualizer();
  lin->setColor(GMlib::GMcolor::red());
  lin->setLineWidth(l_w);
  lin->sample(2,0);
  insert(lin);
  lin = new PLine<float>(_frustum_frame[2], _frustum_frame[3]);
  lin->toggleDefaultVisualizer();
  lin->setColor(GMlib::GMcolor::red());
  lin->setLineWidth(l_w);
  lin->sample(2,0);
  insert(lin);

  lin = new PLine<float>(_frustum_frame[4], _frustum_frame[5]);
  lin->toggleDefaultVisualizer();
  lin->setColor(GMlib::GMcolor::red());
  lin->setLineWidth(l_w);
  lin->sample(2,0);
  insert(lin);
  lin = new PLine<float>(_frustum_frame[5], _frustum_frame[6]);
  lin->toggleDefaultVisualizer();
  lin->setColor(GMlib::GMcolor::red());
  lin->setLineWidth(l_w);
  lin->sample(2,0);
  insert(lin);
  lin = new PLine<float>(_frustum_frame[4], _frustum_frame[7]);
  lin->toggleDefaultVisualizer();
  lin->setColor(GMlib::GMcolor::red());
  lin->setLineWidth(l_w);
  lin->sample(2,0);
  insert(lin);
  lin = new PLine<float>(_frustum_frame[6], _frustum_frame[7]);
  lin->toggleDefaultVisualizer();
  lin->setColor(GMlib::GMcolor::red());
  lin->setLineWidth(l_w);
  lin->sample(2,0);
  insert(lin);

  auto ncb = new GMlib::PCylinder<float>(_frustum_frame[0], _frustum_frame[4], 0.1f);
  ncb->toggleDefaultVisualizer();
  ncb->sample(4,20,1,1);
  ncb->setMaterial(GMlib::GMmaterial::polishedRed());
  insert(ncb);
  ncb = new GMlib::PCylinder<float>(_frustum_frame[1], _frustum_frame[5], 0.1f);
  ncb->toggleDefaultVisualizer();
  ncb->sample(4,20,1,1);
  ncb->setMaterial(GMlib::GMmaterial::polishedRed());
  insert(ncb);
  ncb = new GMlib::PCylinder<float>(_frustum_frame[2], _frustum_frame[6], 0.1f);
  ncb->toggleDefaultVisualizer();
  ncb->sample(4,20,1,1);
  ncb->setMaterial(GMlib::GMmaterial::polishedRed());
  insert(ncb);
  ncb = new GMlib::PCylinder<float>(_frustum_frame[3], _frustum_frame[7], 0.1f);
  ncb->toggleDefaultVisualizer();
  ncb->sample(4,20,1,1);
  ncb->setMaterial(GMlib::GMmaterial::polishedRed());
  insert(ncb);


  lin = new PLine<float>(Point<float,3>(0,0,0), _frustum_frame[0]);
  lin->toggleDefaultVisualizer();
  lin->setColor(GMlib::GMcolor::black());
  lin->setLineWidth(1);
  lin->sample(2,0);
  insert(lin);
  lin = new PLine<float>(Point<float,3>(0,0,0), _frustum_frame[1]);
  lin->toggleDefaultVisualizer();
  lin->setColor(GMlib::GMcolor::black());
  lin->setLineWidth(1);
  lin->sample(2,0);
  insert(lin);
  lin = new PLine<float>(Point<float,3>(0,0,0), _frustum_frame[2]);
  lin->toggleDefaultVisualizer();
  lin->setColor(GMlib::GMcolor::black());
  lin->setLineWidth(1);
  lin->sample(2,0);
  insert(lin);
  lin = new PLine<float>(Point<float,3>(0,0,0), _frustum_frame[3]);
  lin->toggleDefaultVisualizer();
  lin->setColor(GMlib::GMcolor::black());
  lin->setLineWidth(1);
  lin->sample(2,0);
  insert(lin);


  if(split){
    lin = new PLine<float>(_frustum_split[0], _frustum_split[2]);
    lin->toggleDefaultVisualizer();
    lin->setColor(GMlib::GMcolor::red());
    lin->setLineWidth(l_w);
    lin->sample(2,0);
    insert(lin);
    lin = new PLine<float>(_frustum_split[1], _frustum_split[3]);
    lin->toggleDefaultVisualizer();
    lin->setColor(GMlib::GMcolor::red());
    lin->setLineWidth(l_w);
    lin->sample(2,0);
    insert(lin);
    lin = new PLine<float>(_frustum_split[4], _frustum_split[5]);
    lin->toggleDefaultVisualizer();
    lin->setColor(GMlib::GMcolor::red());
    lin->setLineWidth(l_w);
    lin->sample(2,0);
    insert(lin);

    lin = new PLine<float>(_frustum_split[6], _frustum_split[8]);
    lin->toggleDefaultVisualizer();
    lin->setColor(GMlib::GMcolor::red());
    lin->setLineWidth(l_w);
    lin->sample(2,0);
    insert(lin);
    lin = new PLine<float>(_frustum_split[7], _frustum_split[9]);
    lin->toggleDefaultVisualizer();
    lin->setColor(GMlib::GMcolor::red());
    lin->setLineWidth(l_w);
    lin->sample(2,0);
    insert(lin);
    lin = new PLine<float>(_frustum_split[10], _frustum_split[11]);
    lin->toggleDefaultVisualizer();
    lin->setColor(GMlib::GMcolor::red());
    lin->setLineWidth(l_w);
    lin->sample(2,0);
    insert(lin);

    ncb = new GMlib::PCylinder<float>(_frustum_split[0], _frustum_split[6], 0.1f);
    ncb->toggleDefaultVisualizer();
    ncb->sample(4,20,1,1);
    ncb->setMaterial(GMlib::GMmaterial::polishedRed());
    insert(ncb);
    ncb = new GMlib::PCylinder<float>(_frustum_split[1], _frustum_split[7], 0.1f);
    ncb->toggleDefaultVisualizer();
    ncb->sample(4,20,1,1);
    ncb->setMaterial(GMlib::GMmaterial::polishedRed());
    insert(ncb);
    ncb = new GMlib::PCylinder<float>(_frustum_split[2], _frustum_split[8], 0.1f);
    ncb->toggleDefaultVisualizer();
    ncb->sample(4,20,1,1);
    ncb->setMaterial(GMlib::GMmaterial::polishedRed());
    insert(ncb);
    ncb = new GMlib::PCylinder<float>(_frustum_split[3], _frustum_split[9], 0.1f);
    ncb->toggleDefaultVisualizer();
    ncb->sample(4,20,1,1);
    ncb->setMaterial(GMlib::GMmaterial::polishedRed());
    insert(ncb);
    ncb = new GMlib::PCylinder<float>(_frustum_split[4], _frustum_split[11], 0.1f);
    ncb->toggleDefaultVisualizer();
    ncb->sample(4,20,1,1);
    ncb->setMaterial(GMlib::GMmaterial::polishedRed());
    insert(ncb);
    ncb = new GMlib::PCylinder<float>(_frustum_split[5], _frustum_split[10], 0.1f);
    ncb->toggleDefaultVisualizer();
    ncb->sample(4,20,1,1);
    ncb->setMaterial(GMlib::GMmaterial::polishedRed());
    insert(ncb);

    ncb = new GMlib::PCylinder<float>(_frustum_split[12], _frustum_split[15], 0.1f);
    ncb->toggleDefaultVisualizer();
    ncb->sample(4,20,1,1);
    ncb->setMaterial(GMlib::GMmaterial::polishedRed());
    insert(ncb);
    ncb = new GMlib::PCylinder<float>(_frustum_split[13], _frustum_split[14], 0.1f);
    ncb->toggleDefaultVisualizer();
    ncb->sample(4,20,1,1);
    ncb->setMaterial(GMlib::GMmaterial::polishedRed());
    insert(ncb);
  }
}



void KameraSim::computeFrustumFrame(bool split) {

  float ratio = float(_w)/float(_h);

  Point<float,3>  p1(0,0,_near_plane);          // senter av nærplan
  Point<float,3>  p2(0,0,_far_plane);           // senter av fjernplan

  Vector<float,3> v1(0,_angle_tan*_near_plane,0);         // vertikalt   nær
  Vector<float,3> v2(-ratio*_angle_tan*_near_plane,0,0);  // horisontalt
  Vector<float,3> v3(0,_angle_tan*_far_plane,0);          // vertikalt   fjern
  Vector<float,3> v4(-ratio*_angle_tan*_far_plane,0,0);   // horisontal

  Point<float,3>  p1m(p1-v1); // nede nær
  Point<float,3>  p2m(p2-v3); // nede fjern
  p1 += v1; // oppe nær
  p2 += v3; // oppe fjern

  _frustum_frame[0] = p1  + v2;   // nær  opp til høyre
  _frustum_frame[1] = p1  - v2;   // nær  opp til venstre
  _frustum_frame[2] = p1m - v2;   // nær  nede til venstre
  _frustum_frame[3] = p1m + v2;   // nær  nede til høyre
  _frustum_frame[4] = p2  + v4;   // fjern    opp til høyre
  _frustum_frame[5] = p2  - v4;   // fjern    opp til venstre
  _frustum_frame[6] = p2m - v4;   // fjern    nede til venstre
  _frustum_frame[7] = p2m + v4;   // fjern    nede til høyre

  if(split){
    Point<float,3> deltaVN = (_frustum_frame[0]-_frustum_frame[1])/3;
    Point<float,3> deltaHN = (_frustum_frame[0]-_frustum_frame[3])/2;
    Point<float,3> deltaVF = (_frustum_frame[4]-_frustum_frame[5])/3;
    Point<float,3> deltaHF = (_frustum_frame[4]-_frustum_frame[7])/2;

    _frustum_split[0]  = _frustum_frame[0]  - deltaVN;
    _frustum_split[1]  = _frustum_split[0]  - deltaVN;
    _frustum_split[2]  = _frustum_frame[3]  - deltaVN;
    _frustum_split[3]  = _frustum_split[2]  - deltaVN;
    _frustum_split[4]  = _frustum_frame[0]  - deltaHN;
    _frustum_split[5]  = _frustum_frame[1]  - deltaHN;

    _frustum_split[6]  = _frustum_frame[4]  - deltaVF;
    _frustum_split[7]  = _frustum_split[6]  - deltaVF;
    _frustum_split[8]  = _frustum_frame[7]  - deltaVF;
    _frustum_split[9]  = _frustum_split[8]  - deltaVF;
    _frustum_split[10] = _frustum_frame[6]  + deltaHF;
    _frustum_split[11] = _frustum_frame[7]  + deltaHF;

    _frustum_split[12] = _frustum_split[0]  - deltaHN;
    _frustum_split[13] = _frustum_split[1]  - deltaHN;

    _frustum_split[15] = _frustum_split[6]  - deltaHF;
    _frustum_split[14] = _frustum_split[15] - deltaVF;
  }
}



} // END namepace GMlib



#endif // GM_KAMERASIM_H

