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




#ifndef GM_SUBDIVSURFDEFAULTVISUALIZER_H
#define GM_SUBDIVSURFDEFAULTVISUALIZER_H


#include "subdiv1visualizer.h"

// gmlib
#include <opengl/bufferobjects/gmvertexbufferobject.h>
#include <opengl/bufferobjects/gmindexbufferobject.h>
#include <opengl/gmprogram.h>


namespace GMlib {

  class SubDivSurf;



  class SubDivSurfDefaultVisualizer : public SubDivSurfVisualizer {
    GM_VISUALIZER(SubDivSurfDefaultVisualizer)
  public:

    SubDivSurfDefaultVisualizer();
    ~SubDivSurfDefaultVisualizer();

    /* virtual from SubDivSurfVisualizer */
    void          render(const SceneObject *obj, const DefaultRenderer *renderer) const override;
    void          renderGeometry( const SceneObject *obj, const Renderer *renderer, const Color &color ) const override;

    void          replot(SubDivSurf *tf) override;

    void          update() override;


  protected:
    GL::VertexBufferObject        _vbo;
    GL::IndexBufferObject         _ibo;
    void                          draw() const;


  private:
    GL::Program                   _prog;
    GL::Program                   _color_prog;

    std::vector<Color>            _colors;

    int                           _no_elements;
    bool                          _first{true};

    void                          initShader();
    void                          _fill( DVector<GL::GLVertexNormal>& vertices );

  }; // END class SubDivSurfDefaultVisualizer



  //*************************************************************************
  //*************************************************************************
  //******     Include PathTrackVisualizer class inline functions.     ******
  //******     The other functions are located in the *.cpp file       ******
  //*************************************************************************
  //*************************************************************************



  inline
  void SubDivSurfDefaultVisualizer::draw() const {
    _ibo.bind();
      _ibo.drawElements( GL_TRIANGLES, _no_elements, GL_UNSIGNED_INT, reinterpret_cast<const GLvoid*>(0x0) );
    _ibo.unbind();
  }






} // END namespace GMlib

// Include subdiv1defaultvisualizer class function implementations
#include "subdiv1defaultvisualizer.c"

#endif // GM_SUBDIVSURFDEFAULTVISUALIZER_H
