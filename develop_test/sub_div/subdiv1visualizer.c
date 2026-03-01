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


#include "subdiv_surf.h"



namespace GMlib {


  SubDivSurfVisualizer::SubDivSurfVisualizer() {}




  SubDivSurfVisualizer::~SubDivSurfVisualizer() {}




  void SubDivSurfVisualizer::fillStandardVBO( GL::VertexBufferObject &vbo,  SubDivSurf *tf) {

    int no_vertices = tf->getVertex().size();
    DVector<GL::GLVertexNormal> vertices(no_vertices);

    for( int i = 0; i < no_vertices; i++ ) {
      Arrow<float,3>& v = tf->getVertex()[i];
      cpyVertexNormal(vertices[i], v.getPos(), v.getDir());
    }
    vbo.bind();
      vbo.bufferData( no_vertices * sizeof(GL::GLVertexNormal), vertices.getPtr(), GL_STATIC_DRAW );
    vbo.unbind();
  }




  void SubDivSurfVisualizer::fillStandardIBO( GL::IndexBufferObject& ibo,  SubDivSurf* tf ) {

    int no_faces   = tf->getFace().size();
    int no_triangles = tf->noTriangles();
    int no_indices = no_triangles * 3;
    DVector<GLuint> indices(no_indices);
    GLuint *iptr   = indices.getPtr();

    for( int i = 0; i < no_faces; i++ ) {
      DVector<int>& f = tf->getFace()[i];
      for(int j=1; j<f.getDim()-1; j++){
        *iptr++ = f[0];
        *iptr++ = f[j];
        *iptr++ = f[j+1];
      }
    }

    ibo.bufferData( no_indices * sizeof(GLuint), indices.getPtr(), GL_STATIC_DRAW );
  }




  inline
  void SubDivSurfVisualizer::replot( SubDivSurf* /*tf*/ ) {}



} // END namespace GMlib
