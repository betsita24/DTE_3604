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





#include "sub_div1normalvisualizer.h"

#include <opengl/gmopengl.h>


namespace GMlib {

  SubDivSurfNormalsVisualizer::SubDivSurfNormalsVisualizer()
    : _no_elements(0),_color( GMcolor::black() ),_size(1.0) {
    _prog.acquire("color");
    _vbo.create();
  }


  SubDivSurfNormalsVisualizer::SubDivSurfNormalsVisualizer(const SubDivSurfNormalsVisualizer& copy)
    : SubDivSurfVisualizer(copy), _no_elements(0), _color(copy._color), _size(copy._size) {
    _prog.acquire("color");
    _vbo.create();
  }



  inline
  void SubDivSurfNormalsVisualizer::render( const SceneObject* obj, const DefaultRenderer *renderer) const {
    _prog.bind(); {
      _prog.uniform( "u_mvpmat", (renderer->getCamera())->getModelViewProjectionMatrix(obj));
      _prog.uniform( "u_color", _color );
      GL::AttributeLocation vert_loc = _prog.getAttributeLocation( "in_vertex" );
      _vbo.bind();
        _vbo.enable( vert_loc, 3, GL_FLOAT, GL_FALSE, 0, static_cast<const GLvoid*>(0x0) );
          // Draw
          GL_CHECK(::glDrawArrays( GL_LINES, 0, _no_elements ));
        _vbo.disable(vert_loc);
      _vbo.unbind();
    } _prog.unbind();
  }




  /*! void SubDivSurfNormalsVisualizer<T,n>::makePlot( SubDivSurf* sdf )
   *
   *  Generates the plot data for all normals.
   *
   *  \param[in]  p         Evaluated position data.
   *  \param[in]  normals   Evaluated Normal data.
   */
  void SubDivSurfNormalsVisualizer::makePlot( SubDivSurf* sdf ) {

    _no_elements   = sdf->getVertex().size() * 2;

    _vbo.bind();
    _vbo.bufferData( _no_elements * sizeof(GL::GLVertex), 0x0, GL_STATIC_DRAW );
    GL::GLVertex *ptr = _vbo.mapBuffer<GL::GLVertex>();

    if( ptr ) {
      for( int i = 0; i<sdf->getVertex().size(); i++ ) {
        const Point<float,3>& p = sdf->getVertex()[i].getPos();
        Vector<float,3> N = sdf->getVertex()[i].getDir() * _size;
        (*ptr).x = p[0];
        (*ptr).y = p[1];
        (*ptr).z = p[2];
        ptr++;
        (*ptr).x = p[0] + N[0];
        (*ptr).y = p[1] + N[1];
        (*ptr).z = p[2] + N[2];
        ptr++;
      }
    }
    _vbo.unmapBuffer();
    _vbo.unbind();
  }




  void SubDivSurfNormalsVisualizer::replot( SubDivSurf* sdf  ) {
      makePlot(sdf);
  }



} // END namespace GMlib
