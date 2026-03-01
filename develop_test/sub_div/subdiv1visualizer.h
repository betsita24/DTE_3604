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






#ifndef GM_SUBDIVSURFVISUALIZER_H
#define GM_SUBDIVSURFVISUALIZER_H


// gmlib
#include <scene/gmvisualizer.h>
#include <opengl/bufferobjects/gmvertexbufferobject.h>
#include <opengl/bufferobjects/gmindexbufferobject.h>



namespace GMlib {

  class SubDivSurf;

  class SubDivSurfVisualizer : public Visualizer {
  public:
    SubDivSurfVisualizer();
   ~SubDivSurfVisualizer();
    virtual void  replot( SubDivSurf* sdf );
    void          set( SubDivSurf* sdf );


    static void   fillStandardVBO( GL::VertexBufferObject& vbo, SubDivSurf* sdf );
    static void   fillStandardIBO( GL::IndexBufferObject& ibo,  SubDivSurf* sdf );

  protected:

    SubDivSurf* _tf {nullptr};

  }; // END class SubDivSurfVisualizer




  inline
  void SubDivSurfVisualizer::set( SubDivSurf* tf ) {
      _tf = tf;
      update();
  }


} // END namespace GMlib

// Include SubDivSurfVisualizer class function implementations
#include "subdiv1visualizer.c"



#endif // GM_SUBDIVSURFVISUALIZER_H
