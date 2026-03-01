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





#ifndef GM_SUBDIVSURFNORMALSVISUALIZER_H
#define GM_SUBDIVSURFNORMALSVISUALIZER_H

#include "subdiv1visualizer.h"

// gmlib
#include <core/types/gmpoint.h>
#include <core/containers/gmdvector.h>
#include <core/containers/gmdmatrix.h>
#include <core/utils/gmcolor.h>
#include <opengl/gmprogram.h>
#include <opengl/bufferobjects/gmvertexbufferobject.h>


namespace GMlib {


  class SubDivSurfNormalsVisualizer : public SubDivSurfVisualizer {
    GM_VISUALIZER(SubDivSurfNormalsVisualizer)
  public:
    SubDivSurfNormalsVisualizer();
    SubDivSurfNormalsVisualizer( const SubDivSurfNormalsVisualizer& copy );

    void                    render(const SceneObject* obj, const DefaultRenderer* renderer) const override;

    void                    replot( SubDivSurf* sdf ) override;

    const Color&            getColor() const { return _color; }
    void                    setColor( const Color& color ) {_color = color;}

    double                  getSize() const { return _size; }
    void                    setSize( double size = 1.0 ) {_size = size;}

  protected:
    GL::Program             _prog;

    GL::VertexBufferObject  _vbo;
    int                     _no_elements;

    Color                   _color;
    double                  _size;

    void                    makePlot( SubDivSurf* sdf  );
  };

} // END namespace GMlib

// Include SubDivSurfNormalsVisualizer class function implementations
#include "sub_div1normalvisualizer.c"





#endif // GM_SUBDIVSURFNORMALSVISUALIZER_H
