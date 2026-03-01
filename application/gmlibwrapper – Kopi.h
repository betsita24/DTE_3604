#ifndef GMLIBWRAPPER_H
#define GMLIBWRAPPER_H


class GLContextSurfaceWrapper;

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
}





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
//***************             class RenderCamPair            **************
//********       To connect renderer, camera and viewport         *********
//*************************************************************************

struct RenderCamPair {
  RenderCamPair(){}
  std::shared_ptr<GMlib::DefaultRenderer>        renderer { nullptr };
  std::shared_ptr<GMlib::Camera>                 camera { nullptr };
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
  ~GMlibWrapper();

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
  QStringListModel&                              rcNameModel();

  RenderCamPair&                                 rcPair(const QString& name);
  const RenderCamPair&                           rcPair(const QString& name) const;
  RenderCamPair&                                 rcPair();
  const RenderCamPair&                           rcPair() const;
  RenderCamPair&                                 createRCPair( const QString& name );
  void                                           updateRCPairNameModel();

  void                                           initUserInput();
  void                                           insertUserInput(GMlib::UserInput* ui);

  void                                           render(const QString& name, const QRect& viewport,
                                                                     GMlib::RenderTarget& target );
  void                                           prepare();

  CameraStatus                                   cameraStatus;
  QString                                        activeCam() {return _active_camera;}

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

  std::unordered_map<std::string, RenderCamPair> _rc_pairs;
  std::shared_ptr<GMlib::DefaultSelectRenderer>  _select_renderer;

  int                                            _replot_low_medium_high {1};
  bool                                           _move_object_button_pressed {false};
  bool                                           _select_multiple_objects_pressed {false};
  bool                                           _rotate_object_button_pressed {false};
  GMlib::Point<int,2>                            _current_mouse_pos;
  GMlib::Point<int,2>                            _prev_mouse_pos;
  GMlib::Point<int,2>                            _current_viewport;

  QStringListModel                               _rc_name_model;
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
  return rcPair(name).camera;
}


inline
QStringListModel& GMlibWrapper::rcNameModel() {
  return _rc_name_model;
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
RenderCamPair& GMlibWrapper::rcPair(const QString& name) {
  if(!_rc_pairs.count(name.toStdString()))
    throw std::invalid_argument("[][]Render/Camera pair '"+name.toStdString()+"' does not exist!");
  return _rc_pairs.at(name.toStdString());
}


inline
const RenderCamPair& GMlibWrapper::rcPair(const QString& name) const {
  if(!_rc_pairs.count(name.toStdString()))
    throw std::invalid_argument("[][]Render/Camera pair '"+name.toStdString()+"' does not exist!");
  return _rc_pairs.at(name.toStdString());
}


inline
RenderCamPair& GMlibWrapper::rcPair() {
  return _rc_pairs.at(_active_camera.toStdString());
}


inline
const RenderCamPair& GMlibWrapper::rcPair() const {
  return _rc_pairs.at(_active_camera.toStdString());
}

#endif // GMLIBWRAPPER_H
