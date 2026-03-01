// This class
#include "guiapplication.h"
// local
#include "window.h"
#include "gmlibwrapper.h"
#include "../gmlib/glad/include/glad/glad.h"

// hidmanager
#include "../hidmanager/defaulthidmanager.h"
#include "../hidmanager/hidmanagertreemodel.h"
// qt
#include <QQmlContext>
#include <QQuickItem>
#include <QStringListModel>
#include <QOpenGLContext>
// stl
#include <cassert>

std::unique_ptr<GuiApplication> GuiApplication::_instance {nullptr};



GuiApplication::GuiApplication(int& argc, char **argv) : QGuiApplication(argc, argv) {
  assert(!_instance);
  _instance = std::unique_ptr<GuiApplication>(this);

  setQuitOnLastWindowClosed(true);

  qRegisterMetaType<HidInputEvent::HidInputParams> ("HidInputEvent::HidInputParams");

  connect( &_window, &Window::sceneGraphInitialized,
           this,     &GuiApplication::onSceneGraphInitialized, Qt::DirectConnection );
  connect( &_window, &Window::sceneGraphInvalidated,
           this,     &GuiApplication::onSceneGraphInvalidated, Qt::DirectConnection );
  connect( this,     &GuiApplication::signOnSceneGraphInitializedDone,
           this,     &GuiApplication::afterOnSceneGraphInitialized );
  connect( this,     &QGuiApplication::lastWindowClosed,
           this,     &QGuiApplication::quit );

  _scenario.setViewPort(_window.height(),_window.width());
  _window.rootContext()->setContextProperty( "cg_name_model",   &_scenario.cgNameModel() );
  _window.rootContext()->setContextProperty( "hidmanager_model", _hidmanager.getModel() );
  _window.rootContext()->setContextProperty( "camera_change",   &_scenario.cameraStatus );
  _window.rootContext()->setContextProperty( "scale_change",    &_scenario.colapsObject );
  _window.rootContext()->setContextProperty( "scale_change2",   &_scenario.selectSObjekt );
  _window.setSource(QUrl("qrc:/qml/main.qml"));
  _window.show();
  _hidmanager.setWin(&_window);
}



GuiApplication::~GuiApplication() {
  _scenario.stop();
  _window.setPersistentGraphics(true);
  _window.setPersistentSceneGraph(false);
  _window.releaseResources();
  _instance.release();
  qDebug() << "Bye bye -- see you later";
}



void
GuiApplication::onSceneGraphInitialized() {
  if (!gladLoadGL())
    qFatal("Failed to initialize GLAD");
  qDebug() << "OpenGL version:" << reinterpret_cast<const char*>(glGetString(GL_VERSION));
  qDebug() << "GLSL version:"   << reinterpret_cast<const char*>(glGetString(GL_SHADING_LANGUAGE_VERSION));
  qDebug() << "GL context: "    << QOpenGLContext::currentContext()->format();

  // Init GMlibWrapper
  _scenario.initialize();
  _hidmanager.init(_scenario);
  connect( &_scenario,  &GMlibWrapper::signFrameReady, &_window,    &Window::update );

  // Init test scene of the GMlib wrapper
  _scenario.initializeScenario();
  _scenario.prepare();
  _scenario.initUserInput();

  emit signOnSceneGraphInitializedDone();
}



void GuiApplication::onSceneGraphInvalidated() {
  _scenario.cleanUp();
}



void
GuiApplication::afterOnSceneGraphInitialized() {
  // Hidmanager setup
  _hidmanager.setupDefaultHidBindings();
  connect( &_window, &Window::signKeyPressed,         &_hidmanager,
           &StandardHidManager::registerKeyPressEvent );
  connect( &_window, &Window::signKeyReleased,        &_hidmanager,
           &StandardHidManager::registerKeyReleaseEvent );
  connect( &_window, &Window::signMouseDoubleClicked, &_hidmanager,
           &StandardHidManager::registerMouseDoubleClickEvent);
  connect( &_window, &Window::signMouseMoved,         &_hidmanager,
           &StandardHidManager::registerMouseMoveEvent );
  connect( &_window, &Window::signMousePressed,       &_hidmanager,
           &StandardHidManager::registerMousePressEvent );
  connect( &_window, &Window::signMouseReleased,      &_hidmanager,
           &StandardHidManager::registerMouseReleaseEvent );
  connect( &_window, &Window::signWheelEventOccurred, &_hidmanager,
           &StandardHidManager::registerWheelEvent );
  // Handle HID OpenGL actions; needs to have the OGL context bound;
  // QQuickWindow's beforeRendering singnal provides that on a DirectConnection
  connect( &_window, &Window::beforeRendering,        &_hidmanager,
           &DefaultHidManager::triggerOGLActions, Qt::DirectConnection );
  connect( &_window, &Window::beforeRendering,        &_scenario,
           &Scenario::actionBeforeRendering,      Qt::DirectConnection );

  // Register an application close event in the hidmanager;
  // the QWindow must be closed instead of the application being quitted,
  // this is to make sure that GL exits gracefully

  QString ha_id_var_close_app =
  _hidmanager.registerHidAction("Application", "Quit", "Close application!", &_window, SLOT(close()));

  _hidmanager.registerHidMapping( ha_id_var_close_app,
                                  new KeyPressInput( Qt::Key_Q, Qt::ControlModifier) );

  // Connect some application spesific inputs.
  connect( &_hidmanager, &DefaultHidManager::signToggleSimulation, &_scenario,
           &GMlibWrapper::toggleSimulation );
  connect( &_hidmanager, SIGNAL(signOpenCloseHidHelp()), _window.rootObject(),
             SIGNAL(toggleHidBindView()) );

  // Ala overlay sub-object demo control
  connect(_window.rootObject(), SIGNAL(switchToLineDemo(int,int)), this,
                                  SLOT(switchToLineDemo(int,int)));
  connect(_window.rootObject(), SIGNAL(switchToCircleDemo(int)), this,
                                  SLOT(switchToCircleDemo(int)));
  connect(_window.rootObject(), SIGNAL(switchToPlaneDemo(int,int)), this,
                                  SLOT(switchToPlaneDemo(int,int)));
  connect(_window.rootObject(), SIGNAL(switchToCylinderDemo(int,int)), this,
                                  SLOT(switchToCylinderDemo(int,int)));
  connect(_window.rootObject(), SIGNAL(switchToSphereDemo(int,int)), this,
                                  SLOT(switchToSphereDemo(int,int)));
  connect(_window.rootObject(), SIGNAL(switchToTorusDemo(int,int)), this,
                                  SLOT(switchToTorusDemo(int,int)));

  // Update Camera/render name model
  _scenario.updateCameraNameModel();

  // Start simulator
  _scenario.start();
}


const GuiApplication& GuiApplication::instance() {
  return *_instance;
}



//********************
// Sub-object demos
//********************

void GuiApplication::switchToLineDemo(int no_ed_pt, int cl) {
  _scenario.setMessage(4,no_ed_pt, cl);
}



void GuiApplication::switchToCircleDemo(int no_ed_pt) {
  _scenario.setMessage(1,no_ed_pt,no_ed_pt);
}



void GuiApplication::switchToPlaneDemo(int no_ed_pt_u, int no_ed_pt_v) {
  _scenario.setMessage(5,no_ed_pt_u,no_ed_pt_v);
}



void GuiApplication::switchToCylinderDemo(int no_ed_pt_u, int no_ed_pt_v) {
  _scenario.setMessage(6,no_ed_pt_u,no_ed_pt_v);
}



void GuiApplication::switchToSphereDemo(int no_ed_pt_u, int no_ed_pt_v) {
  _scenario.setMessage(2,no_ed_pt_u,no_ed_pt_v);
}



void GuiApplication::switchToTorusDemo(int no_ed_pt_u, int no_ed_pt_v) {
  _scenario.setMessage(3,no_ed_pt_u,no_ed_pt_v);
}

