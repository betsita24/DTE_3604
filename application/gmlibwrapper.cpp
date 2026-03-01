#include "gmlibwrapper.h"

//#include "utils.h"
// GMlib
#include <scene/gmscene.h>
#include <scene/render/gmdefaultrenderer.h>
#include <scene/render/gmdefaultselectrenderer.h>
#include <opengl/gmopenglmanager.h>
#include <scene/event/gmuserinput.h>
// Qt
#include <QTimerEvent>
#include <QRectF>
#include <QMouseEvent>
#include <QDebug>
// stl
#include <stdexcept>

#include <QSemaphore>
//#include <thread>
//#include <mutex>





std::unique_ptr<GMlibWrapper> GMlibWrapper::_instance {nullptr};


GMlibWrapper& GMlibWrapper::instance() {
  return *_instance;
}



GMlibWrapper::GMlibWrapper() : QObject(), _timer_id{0}/*, _select_renderer{nullptr}*/ {
  if(_instance != nullptr) {
    std::cerr << "This version of the GMlibWrapper only supports a single instance of the GMlibWraper..." << std::endl;
    std::cerr << "Only one of me(0x" << this << ")!! ^^" << std::endl;
    assert(!_instance);
    exit(666);
  }
  _instance = std::unique_ptr<GMlibWrapper>(this);
}



GMlibWrapper::~GMlibWrapper() {
  _instance.release();
}



void GMlibWrapper::start() {
  if( _timer_id || _scene->isRunning() ) return;

  _timer_id = startTimer(4, Qt::PreciseTimer);
  _scene->start();
}



void GMlibWrapper::stop() {
  if( !_timer_id || !_scene->isRunning() ) return;

  _scene->stop();
  killTimer(_timer_id);
  _timer_id = 0;
}


void GMlibWrapper::toggleSimulation() {
  _scene->toggleRun();
}



void GMlibWrapper::initUserInput() {
  if(!_camera_group.empty()) {
    std::string str;
    for (auto iter = _camera_group.begin(); iter != _camera_group.end(); ++iter)
      str = iter->first;
    auto  cam = _camera_group[str].camera;
    cameraStatus.setValue(QString::fromStdString(" - " + str +
                          ", focal: " + std::to_string(cam->getFocalLength())));
  }
}



void GMlibWrapper::newCameraUppdate() {
  auto cam = cameraGroup(_active_camera).camera;
  scene()->setActivCam(cam.get());
  int focal =  cam->getFocalLength();
  if(focal != _focal) {
    _focal = focal;
    cameraStatus.setValue(QString::fromStdString(" -> " + _active_camera.toStdString() +
                           ", focal: " + std::to_string(cam->getFocalLength())));
  }
}



void GMlibWrapper::userInput() {
  if(_user_input.empty()) return;
  while(!_user_input.empty()){
    GMlib::UserInput* ui = _user_input.front();
    _user_input.pop();
    ui->execute();
    delete ui;
  }
  newCameraUppdate();
}


void GMlibWrapper::render( const QString& name, const QRect& viewport_in,
                                          GMlib::RenderTarget& target) {
  auto&         cam_gr = cameraGroup(name);
  auto&       renderer = cam_gr.renderer;
  auto&       viewport = cam_gr.viewport;
  // Update viewport if changed
  if(viewport != viewport_in) {
    viewport = viewport_in;
    const auto& size = viewport.size();
    setViewPort(size.width(),size.height());
    renderer->reshape({size.width(),size.height()});
    _scene->reshape({size.width(), size.height()});
  }
  // Update camera if changed
  if(name != _active_camera) {
    _active_camera = name;
    newCameraUppdate();
  }

  // NB!! prepare() - executet separately when all other activity are blooked.
  // !!! It is important that prepare is called before the other, otherwice
  // the "present" matrix is wrong the first time.
  // *************************************************************************
  prepare();

  // User input, render and swap buffers, and simulate
  userInput();              //*******************************************
  renderer->render(target); // Disse tre kan sendes til hver sin tråd !!!
  _scene->simulate();       //*******************************************
}


void GMlibWrapper::timerEvent(QTimerEvent* e) {
  e->accept();
//  _scene->simulate();
}


void GMlibWrapper::initialize() {
  // Setup and initialized GMlib GL backend
  GMlib::GL::OpenGLManager::init();
  // Setup and init the GMlib GMWindow
  _scene = std::make_shared<GMlib::Scene>();
  // Setup Select Renderer
  _select_renderer = std::make_shared<GMlib::DefaultSelectRenderer>();
  // _select_renderer->setSelectRboName("select_render_color_rbo");
}


void GMlibWrapper::cleanUp() {
  stop();
  cleanupScenario();
  _select_renderer.reset();

  for( auto& cam_gr : _camera_group ) {
    cam_gr.second.renderer->releaseCamera();
    _scene->removeCamera( cam_gr.second.camera.get() );
  }
  _camera_group.clear();
  _scene->clear();
  _scene.reset();
  // Clean up GMlib GL backend
//  GMlib::GL::OpenGLManager::cleanUp();   // NO IMPLEMENTED IN GMlib
}


GMlib::SceneObject* GMlibWrapper::findSceneObject(const QString& rc_name,
                                         const GMlib::Point<int,2>& pos){
  if(!_camera_group.count(rc_name.toStdString()))
    throw std::invalid_argument("[][]Render/Camera pair '" +
            rc_name.toStdString() + "'  does not exist in [" + __FILE__ +
            " on line " + std::to_string(__LINE__) + "]!");

  auto cam_gr   = _camera_group.at(rc_name.toStdString());
  auto cam      = cam_gr.camera;
  auto viewport = cam_gr.viewport;

  // Setup select renderer to match current view and prepare
  _select_renderer->setCamera(cam.get());
  _select_renderer->reshape({viewport.width(), viewport.height()});
    _select_renderer->prepare();
    _select_renderer->select();         // Render and find object at pos
    GMlib::SceneObject* obj = _select_renderer->findObject(pos(0),pos(1));
  _select_renderer->releaseCamera();
  return obj;
}


CameraGroup& GMlibWrapper::createCamera(const QString& name) {
  auto cam_gr = CameraGroup {};
  cam_gr.renderer = std::make_shared<GMlib::DefaultRenderer>();
  cam_gr.camera   = std::make_shared<GMlib::Camera>();
  cam_gr.renderer->setCamera(cam_gr.camera.get());
  cam_gr.camera.get()->marker() = name.toStdString();
  return _camera_group[name.toStdString()] = cam_gr;
}


void GMlibWrapper::updateCameraNameModel() {
  QStringList names;
  for( auto& cam_gr : _camera_group )
    names << QString(cam_gr.first.c_str());
  std::reverse(names.begin(),names.end());
  _camera_name_model.setStringList(names);
}


void  GMlibWrapper::prepare() {
  _scene->prepare();
}


void  GMlibWrapper::insertUserInput(GMlib::UserInput* ui){
  _user_input.push(ui);
}



//*************************************************************************
//******                      class CameraStatus                     ******
//******       To uppdata status of camera to user interface         ******
//*************************************************************************


CameraStatus::CameraStatus(QObject *parent) : QObject(parent) {}


QString CameraStatus::value() const { return m_value; }


void CameraStatus::setValue(const QString &v) {
  if (v != m_value) {
    m_value = v;
    emit valueChanged();
  }
}



//*************************************************************************
//******                     class ColapsObjekt                      ******
//******        To uppdata value for skaling the colaps-kube         ******
//*************************************************************************

ColapsObjekt::ColapsObjekt(GMlibWrapper* glm, QObject *parent) : QObject(parent), gmlW(glm) {}


int   ColapsObjekt::scale() const  { return i_scale; }


bool  ColapsObjekt::isScaled() const { return is_scaled; }


float ColapsObjekt::getScale() const { return m_scale; }


void  ColapsObjekt::setScale(int s) {
  if (s != i_scale) {
    i_scale = s;
    if(i_scale == 20) is_scaled = false;
    else              is_scaled = true;
    m_scale = s < 20 ? 0.1+0.9*s/20 : 9.0*s/20-8;
    gmlW->scene()->setColapsScale(is_scaled, m_scale);
    emit scaleChanged();
  }
}



//*************************************************************************
//******                     class SelectSObjekt                     ******
//******        To uppdata value for skaling the select-sphers       ******
//*************************************************************************

SelectSObjekt::SelectSObjekt(GMlibWrapper* glm, QObject *parent) : QObject(parent), gmlW(glm) {}


int   SelectSObjekt::scale() const  { return i_scale; }


bool  SelectSObjekt::isScaled() const { return is_scaled; }


float SelectSObjekt::getScale() const { return m_scale; }


void  SelectSObjekt::setScale(int s) {
  if (s != i_scale) {
    i_scale = s;
    if(i_scale == 20) is_scaled = false;
    else              is_scaled = true;
    m_scale = s < 20 ? 0.1+0.9*s/20 : 9.0*s/20-8;
    gmlW->scene()->setSelectorScale(is_scaled, m_scale);
    emit scaleChanged();
  }
}



//*************************************************************************
//******                     class CameraGroup                       ******
//******                To uppdata actual clear color                ******
//*************************************************************************


void CameraGroup::setClearColor(const GMlib::Color& color) {
  renderer.get()->setClearColor(color);
  camera.get()->setClearColor(color);
}
