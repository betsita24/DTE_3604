#include "window.h"

#include "fboinsgrenderer.h"    // lokal
#include "QOpenGLContext"       // qt



Window::Window(QWindow *parent) : QQuickView(parent) {
  qmlRegisterType<FboInSGRenderer>("SceneGraphRendering", 1, 0, "Renderer");
  this->setSurfaceType(QSurface::OpenGLSurface);
  this->setGraphicsApi(QSGRendererInterface::OpenGL);
  this->setPersistentGraphics(true);
  this->setPersistentSceneGraph(true);
  this->setResizeMode(SizeRootObjectToView);
  this->setMinimumSize( QSize(600, 600) );
  this->resize(1600, 1000);

  QSurfaceFormat format;
  if(QOpenGLContext::openGLModuleType() == QOpenGLContext::LibGL) {
    format.setRenderableType(QSurfaceFormat::OpenGL);
    format.setVersion(4,6);           // GMlib is compatible with OpenGL >= 3.3
    format.setProfile(QSurfaceFormat::CoreProfile);
//    format.setProfile(QSurfaceFormat::CompatibilityProfile);
    format.setSwapBehavior(QSurfaceFormat::DoubleBuffer);
    format.setSwapInterval(0);        // 0 = vsync off, max speed!
  }
  format.setDepthBufferSize(24);
  format.setRedBufferSize(8);
  format.setGreenBufferSize(8);
  format.setBlueBufferSize(8);
  format.setAlphaBufferSize(8);
  format.setStencilBufferSize(8);
  format.setSamples(4);
  QSurfaceFormat::setDefaultFormat(format);
  this->setFormat(format);
  this->create();
}
