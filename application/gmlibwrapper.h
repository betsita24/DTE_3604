#ifndef GMLIBWRAPPER_H
#define GMLIBWRAPPER_H

// qt
#include <QObject>
#include <QSize>
#include <QRectF>
#include <QStringListModel>
class QOpenGLContext;
class QOpenGLFramebufferObject;
class QMouseEvent;
class QKeyEvent;
class QWheelEvent;

// stl
#include <memory>
#include <unordered_map>
#include <queue>

// gmlib
#include <core/types/gmpoint.h>
namespace GMlib {
class Scene;
class SceneObject;
class Camera;
class DefaultRenderer;
class DefaultSelectRenderer;
class RenderTarget;
class UserInput;
class Color;
}

class GMlibWrapper;   // Defined on line 132 below




//*************************************************************************
//******                      class CameraStatus                     ******
//******       To uppdata status of camera to user interface         ******
//*************************************************************************

class CameraStatus : public QObject {
  Q_OBJECT
  Q_PROPERTY(QString value READ value WRITE setValue NOTIFY valueChanged)
public:
  explicit CameraStatus(QObject *parent = nullptr);
  QString value() const;
  void setValue(const QString &v);
signals:
  void valueChanged();
private:
  QString m_value;
};



//*************************************************************************
//******                     class ColapsObjekt                      ******
//******       To uppdata status for skaling the colaps-kube         ******
//*************************************************************************

class ColapsObjekt : public QObject {
  Q_OBJECT
  Q_PROPERTY(qreal scale READ scale WRITE setScale NOTIFY scaleChanged)
public:
  explicit ColapsObjekt(GMlibWrapper* glm, QObject *parent = nullptr);
  int   scale() const;
  void  setScale(int s);
  bool  isScaled() const;
  float getScale() const;
signals:
  void scaleChanged();
private:
  int     i_scale {20};       // intervallet  [0,   20] der senter er 10
  float   m_scale {1.0};      // blir til     [0.1, 10] der senter er 1.0
  bool  is_scaled {false};
  GMlibWrapper* gmlW {nullptr};
};



//*************************************************************************
//******                     class SelectSObjekt                     ******
//******       To uppdata status for skaling the select-sphers       ******
//*************************************************************************

class SelectSObjekt : public QObject {
  Q_OBJECT
  Q_PROPERTY(qreal scale READ scale WRITE setScale NOTIFY scaleChanged)
public:
  explicit SelectSObjekt(GMlibWrapper* glm, QObject *parent = nullptr);
  int   scale() const;
  void  setScale(int s);
  bool  isScaled() const;
  float getScale() const;
signals:
  void scaleChanged();
private:
  int     i_scale {20};       // intervallet  [0,   20] der senter er 10
  float   m_scale {1.0};      // blir til     [0.1, 10] der senter er 1.0
  bool  is_scaled {false};
  GMlibWrapper* gmlW {nullptr};
};



//*************************************************************************
//***************             class CameraGroup            **************
//********       To connect renderer, camera and viewport         *********
//*************************************************************************

struct CameraGroup {
  CameraGroup(){}
  void setClearColor(const GMlib::Color& color);
  std::shared_ptr<GMlib::DefaultRenderer>        renderer { nullptr };
  std::shared_ptr<GMlib::Camera>                 camera   { nullptr };
  QRect                                          viewport { QRect(0,0,200,300) };
};




//*************************************************************************
//***************             class GMlibWrapper             **************
//********        To connect GMlib and the demo programm          *********
//*************************************************************************

class GMlibWrapper : public QObject {
  Q_OBJECT
public:
  explicit GMlibWrapper();
  ~GMlibWrapper() override;

  void                                           start();
  void                                           stop();

  const std::shared_ptr<GMlib::Scene>&           scene() const;
  const std::shared_ptr<GMlib::Camera>&          camera(const QString& name ) const;

  void                                           setViewPort(int h, int w);
  const GMlib::Point<int,2>&                     getCurrentViewPort() const;

  void                                           initialize();
  void                                           cleanUp();

  GMlib::SceneObject*                            findSceneObject( const QString& rc_name,
                                                                  const GMlib::Point<int,2>& pos );

  QStringListModel&                              cgNameModel();
  CameraGroup&                                   cameraGroup(const QString& name);
  const CameraGroup&                             cameraGroup(const QString& name) const;
  CameraGroup&                                   cameraGroup();
  const CameraGroup&                             cameraGroup() const;
  CameraGroup&                                   createCamera( const QString& name );
  void                                           updateCameraNameModel();

  void                                           initUserInput();
  void                                           insertUserInput(GMlib::UserInput* ui);

  void                                           render(const QString& name, const QRect& viewport,
                                                                     GMlib::RenderTarget& target );
  void                                           prepare();

  CameraStatus                                   cameraStatus;
  QString                                        activeCam();
  GMlib::Camera*                                 getActiveCam();

  ColapsObjekt                                   colapsObject {this};
  SelectSObjekt                                  selectSObjekt {this};
public slots:
  void                                           toggleSimulation();

protected:
  void                                           userInput();
  void                                           newCameraUppdate();

  void                                           timerEvent(QTimerEvent *e) override;

  virtual void                                   initializeScenario() = 0;
  virtual void                                   cleanupScenario() = 0;

private:
  int                                            _timer_id;

  std::shared_ptr<GMlib::Scene>                  _scene;

  std::unordered_map<std::string, CameraGroup>   _camera_group;
  std::shared_ptr<GMlib::DefaultSelectRenderer>  _select_renderer;

  int                                            _replot_low_medium_high {1};
  bool                                           _move_object_button_pressed {false};
  bool                                           _select_multiple_objects_pressed {false};
  bool                                           _rotate_object_button_pressed {false};
  GMlib::Point<int,2>                            _current_mouse_pos;
  GMlib::Point<int,2>                            _prev_mouse_pos;
  GMlib::Point<int,2>                            _current_viewport;

  QStringListModel                               _camera_name_model;
  QString                                        _active_camera;
  int                                            _focal;

  std::queue<GMlib::UserInput*>                  _user_input;

signals:
  void                                           signFrameReady();
  void                                           modelUpdated();

  // "Singleton instance"
private:
  static std::unique_ptr<GMlibWrapper>           _instance;

public:
  static GMlibWrapper&                           instance();
};







//*************************************************************************
//*************************************************************************
//******     Include GMlibWrapper class inline functions.            ******
//******     The other functions are located in the *.cpp file       ******
//*************************************************************************
//*************************************************************************

inline
const std::shared_ptr<GMlib::Scene>& GMlibWrapper::scene() const {
  return _scene;
}


inline
const std::shared_ptr<GMlib::Camera>& GMlibWrapper::camera(const QString& name) const {
  return cameraGroup(name).camera;
}


inline
QStringListModel& GMlibWrapper::cgNameModel() {
  return _camera_name_model;
}


inline
void GMlibWrapper::setViewPort(int h, int w) {
  _current_viewport = {w,h};
}

inline
const GMlib::Point<int,2>& GMlibWrapper::getCurrentViewPort() const {
  return _current_viewport;
}


inline
CameraGroup& GMlibWrapper::cameraGroup(const QString& name) {
  if(!_camera_group.count(name.toStdString()))
    throw std::invalid_argument("[][]Render/Camera pair '"+name.toStdString()+"' does not exist!");
  return _camera_group.at(name.toStdString());
}


inline
const CameraGroup& GMlibWrapper::cameraGroup(const QString& name) const {
  if(!_camera_group.count(name.toStdString()))
    throw std::invalid_argument("[][]Render/Camera pair '"+name.toStdString()+"' does not exist!");
  return _camera_group.at(name.toStdString());
}


inline
CameraGroup& GMlibWrapper::cameraGroup() {
  return _camera_group.at(_active_camera.toStdString());
}



inline
QString GMlibWrapper::activeCam() {
  return _active_camera;
}


inline
GMlib::Camera* GMlibWrapper::getActiveCam() {
  return cameraGroup(_active_camera).camera.get();
}

#endif // GMLIBWRAPPER_H
