// This class
#include "defaulthidmanager.h"

// locals
#include "../application/gmlibwrapper.h"
#include "hidaction.h"

// gmlib
#include <scene/gmsceneobject.h>
#include <scene/camera/gmisocamera.h>

#include <parametrics/curves/gmpbeziercurve.h>
#include <parametrics/surfaces/gmpbeziersurf.h>
#include <parametrics/triangles/gmpbeziertriangle.h>
#include <parametrics/curves/gmpblendsplinecurve.h>
#include <parametrics/surfaces/gmpblendsplinesurf.h>
#include <parametrics/triangles/gmpblendtriangle.h>
#include <parametrics/surfaces/gmpcone.h>
#include <scene/event/gmuserinput.h>

// qt
#include <QGuiApplication>

using namespace GMlib;



DefaultHidManager::DefaultHidManager(QObject* parent)
  : StandardHidManager(parent), _gmlib{nullptr} {}



DefaultHidManager::~DefaultHidManager() {
  _gmlib = nullptr;
}



void DefaultHidManager::triggerAction(const HidAction* action, const HidInputEvent::HidInputParams& params ) {
  if(action->getCustomTrigger() == OGL_TRIGGER)
    _ogl_actions.emplace(action,params);
  else
    HidManager::triggerAction(action,params);
}



void DefaultHidManager::triggerOGLActions() {
  while(!_ogl_actions.empty()) {
    auto action = _ogl_actions.front();
    HidManager::triggerAction(action.first,action.second);
    _ogl_actions.pop();
  }
}



void DefaultHidManager::heDeSelectAllObjects() {
  scene()->removeSelections();
}



void DefaultHidManager::heColapse() {
  _gmlib->insertUserInput(new ColapseInput(scene()));
}



void DefaultHidManager::heClose() {
  _gmlib->insertUserInput(new CloseInput(scene()));
}



void DefaultHidManager::heSurroundigsphere() {
  _gmlib->insertUserInput(new SurroundigsphereInput(scene()));
}



void DefaultHidManager::heSelectors() {
  _gmlib->insertUserInput(new SelectorsInput(scene()));
}



void DefaultHidManager::heRecalc() {
  _gmlib->insertUserInput(new RecalcInput(scene()));
}


void DefaultHidManager::heEdit() {
  _gmlib->insertUserInput(new EditInput(scene()));
}



void DefaultHidManager::heLockTo(const HidInputEvent::HidInputParams& params) {
  auto view_name = viewNameFromParams(params);
  auto pos       = toGMlibViewPoint(view_name, posFromParams(params));
  auto cam       = findCamera(view_name);
  auto sel_obj   = findSceneObject(view_name, pos);
  if( cam )
    _gmlib->insertUserInput(new LockToInput(scene(), cam, sel_obj));
}



void DefaultHidManager::heMoveCamera(const HidInputEvent::HidInputParams& params) {
  auto view_name = viewNameFromParams(params);
  auto pos       = toGMlibViewPoint(view_name, posFromParams(params));
  auto prev      = toGMlibViewPoint(view_name, prevPosFromParams(params));
  auto cam       = findCamera(view_name);
  if( cam )
    _gmlib->insertUserInput(new MoveCameraInput(scene(), cam, pos, prev));
}



void DefaultHidManager::heMoveSelectedObjects( const HidInputEvent::HidInputParams& params ) {
  auto view_name = viewNameFromParams(params);
  auto pos       = toGMlibViewPoint(view_name, posFromParams(params));
  auto prev      = toGMlibViewPoint(view_name, prevPosFromParams(params));
  auto cam       = findCamera(view_name);
  if( cam )
    _gmlib->insertUserInput(new MoveSelectedObjectsInput(scene(), cam, pos, prev));
}



void DefaultHidManager::hePanHorizontal(const HidInputEvent::HidInputParams& params) {
  auto view_name   = viewNameFromParams(params);
  auto wheel_delta = wheelDeltaFromParams(params)/8;
  auto cam         = findCamera(view_name);
  if( cam )
    _gmlib->insertUserInput(new PanHorizontalInput(scene(), cam, wheel_delta));
}



void DefaultHidManager::hePanVertical(const HidInputEvent::HidInputParams& params) {
  auto view_name   = viewNameFromParams(params);
  auto wheel_delta = wheelDeltaFromParams(params)/8;
  auto cam         = findCamera(view_name);
  if( cam )
    _gmlib->insertUserInput(new PanVerticalInput(scene(), cam, wheel_delta));
}



void DefaultHidManager::hePrintCameraPos(const HidInputEvent::HidInputParams& params) {

  auto view_name = viewNameFromParams(params);
  auto cam       = findCamera(view_name);
  _gmlib->insertUserInput(new PrintCameraPosInput(scene(), cam));
}



void DefaultHidManager::heReplotQuick(int factor) {
  _gmlib->insertUserInput(new ReplotQuickInput(scene(), factor));
}



void DefaultHidManager::heReplotQuickHigh() {
  heReplotQuick(60);
}



void DefaultHidManager::heReplotQuickLow() {
  heReplotQuick(4);
}



void DefaultHidManager::heReplotQuickMedium() {
  heReplotQuick(20);
}



void DefaultHidManager::heRotateSelectedObjects(const HidInputEvent::HidInputParams& params) {
  auto view_name = viewNameFromParams(params);
  auto pos       = toGMlibViewPoint(view_name, posFromParams(params));
  auto prev      = toGMlibViewPoint(view_name, prevPosFromParams(params));
  auto cam       = findCamera(view_name);
  if( cam )
    _gmlib->insertUserInput(new RotateSelectedObjectsInput(scene(), cam, pos, prev));
}



void DefaultHidManager::heScaleSelectedObjects(const HidInputEvent::HidInputParams& params) {
  auto wheel_delta = 1.0f + wheelDeltaFromParams(params)/10000.0f;
  _gmlib->insertUserInput(new ScaleSelectedObjectsInput(scene(), wheel_delta));
}



void DefaultHidManager::heSelectAllObjects() {
  Scene *scene = this->scene();
  for( int i = 0; i < scene->getSize(); ++i )
    heSelectObjectTree( (*scene)[i] );
}



void DefaultHidManager::heSelectObject(const HidInputEvent::HidInputParams& params) {
  auto view_name = viewNameFromParams(params);
  auto pos       = toGMlibViewPoint(view_name, posFromParams(params));
  auto obj       = findSceneObject(view_name,pos);
  if( !obj )
    return;
  // Preserver object selection
  auto selected = obj->isSelected();
  heDeSelectAllObjects();
  obj->setSelected( !selected );
}



void DefaultHidManager::heSelectObjects(const HidInputEvent::HidInputParams& params) {
  auto view_name = viewNameFromParams(params);
  auto pos       = toGMlibViewPoint(view_name, posFromParams(params));
  if( auto obj = findSceneObject(view_name,pos) )
    obj->toggleSelected();
}



void DefaultHidManager::heSelectObjectTree( SceneObject* obj ) {
  // Do not select cameras or lights
  GMlib::Camera *cam   = dynamic_cast<GMlib::Camera*>( obj );
  GMlib::Light  *light = dynamic_cast<GMlib::Light*>( obj );
  if( !cam && !light )
    obj->setSelected(true);
  // Recursive Propagation
  for( int i = 0; i < obj->getChildren().getSize(); i++ )
    heSelectObjectTree( (obj->getChildren())[i] );
}



void DefaultHidManager::heToggleObjectDisplayMode() {
  const Array<SceneObject*> &sel_objs = scene()->getSelectedObjects();
  for( int i = 0; i < sel_objs.getSize(); i++ ) {
    auto obj = sel_objs(i);
    GMlib::Array<GMlib::Visualizer*> &visus = obj->getVisualizers();
    for( int j = 0; j < visus.getSize(); j++ )
      visus[j]->toggleDisplayMode();
  }
}



void DefaultHidManager::heToggleBackgroundColor() {
  Color def_color  = _gmlib->cameraGroup().camera->getClearColor();
  Color back_color = _gmlib->cameraGroup().renderer->getClearColor();
  if(back_color == def_color)
    _gmlib->cameraGroup().renderer->setClearColor(GMcolor::white());
  else
    _gmlib->cameraGroup().renderer->setClearColor(def_color);
}



void DefaultHidManager::heToggleSimulation() {
  emit signToggleSimulation();
}



void DefaultHidManager::heToggleSelectAllObjects() {
  if( scene()->getSelectedObjects().getSize() > 0 )
    heDeSelectAllObjects();
  else
    heSelectAllObjects();
}



void DefaultHidManager::heZoom2(const HidInputEvent::HidInputParams& params) {
  auto view_name   = viewNameFromParams(params);
  auto wheel_delta = wheelDeltaFromParams(params)/8;   // Qt comp scale
  auto cam         = findCamera(view_name);
  if( cam )
    _gmlib->insertUserInput(new Zoom2Input(scene(), cam, wheel_delta));
}



void DefaultHidManager::heZoom(const HidInputEvent::HidInputParams& params) {
  auto view_name   = viewNameFromParams(params);
  auto wheel_delta = wheelDeltaFromParams(params)/8;   // Qt comp scale
  auto cam         = findCamera(view_name);
  if( cam )
    _gmlib->insertUserInput(new ZoomInput(scene(), cam, wheel_delta));
}



void DefaultHidManager::heLeftMouseReleaseStuff() {
  //  _move_border = false;
}



void DefaultHidManager::heOpenCloseHidHelp() {
  emit signOpenCloseHidHelp();
}




//********************************************
// Help function for he******() functions
//********************************************

Camera* DefaultHidManager::findCamera( const QString& view_name ) const {
  return _gmlib->camera(view_name).get();
}


Scene* DefaultHidManager::scene() const {
  assert(_gmlib);
  return _gmlib->scene().get();
}


SceneObject* DefaultHidManager::findSceneObject( const QString& view_name, const GMlib::Point<int,2>& pos  ) {
  return _gmlib->findSceneObject( view_name, pos );
}


GMlib::Point<int,2> DefaultHidManager::toGMlibViewPoint(const QString& view_name, const QPoint &pos) {
  auto cam = findCamera(view_name);
  return Vector<int,2>( int(pos.x()), cam->getViewportH() - int(pos.y()) - 1 );
}






void DefaultHidManager::setupDefaultHidBindings() {
  //// Register Hid Actions

  // Camera -- View
  //************************************************************************
  QString ha_id_view_move_camera =
      registerHidAction("View",
                        "Move Camera",
                        "Move the camera. "
                        "If not locked to the scene, it will pan the camera in the view plane. "
                        "If locked it will rotate the camera about the center of the scene." ,
                        this, SLOT(heMoveCamera(HidInputEvent::HidInputParams)) );

  QString ha_id_view_pan_h =
      registerHidAction("View",
                        "Pan Horizontally",
                        "Move camera horizontally",
                        this, SLOT(hePanHorizontal(HidInputEvent::HidInputParams)) );

  QString ha_id_view_pan_v =
      registerHidAction("View",
                        "Pan Vertically",
                        "Move camera vertically",
                        this, SLOT(hePanVertical(HidInputEvent::HidInputParams)) );

  QString ha_id_view_zoom_z=
      registerHidAction("View",
                        "Zoom Camera",
                        "Change the focal length of the camera - between [14, 770]",
                        this, SLOT(heZoom2(HidInputEvent::HidInputParams)) );

  QString ha_id_view_zoom=
      registerHidAction("View",
                        "Move forward/backward",
                        "Move camera forward or backward - in the viewing direction",
                        this, SLOT(heZoom(HidInputEvent::HidInputParams)) );

  QString ha_id_view_lock_to =
      registerHidAction("View",
                        "Lock To ...",
                        "Lock camera to an object or to the scene.",
                        this, SLOT(heLockTo(HidInputEvent::HidInputParams)),
                        OGL_TRIGGER);

  QString ha_id_camera_pos=
      registerHidAction("View",
                        "Print pos",
                        "Print camera position, direction and up",
                        this, SLOT(hePrintCameraPos(HidInputEvent::HidInputParams)) );

  // Object Transformation
  //************************************************************************
  QString ha_id_objtrans_scale =
      registerHidAction("Object transformation",
                        "Scale Objects",
                        "Scale the objects",
                        this, SLOT(heScaleSelectedObjects(HidInputEvent::HidInputParams)) );

  QString ha_id_objtrans_move =
      registerHidAction("Object transformation",
                        "Move Objects",
                        "Move objects paralell to the view plane",
                        this, SLOT(heMoveSelectedObjects(HidInputEvent::HidInputParams)),
                        OGL_TRIGGER);

  QString ha_id_objtrans_rotate =
      registerHidAction("Object transformation",
                        "Rotate Objects",
                        "Rotate objects around a given point",
                        this, SLOT(heRotateSelectedObjects(HidInputEvent::HidInputParams)) );

  // Object Selection
  //************************************************************************
  QString ha_id_objsel_toggle_all =
      registerHidAction("Object selection",
                        "Toggle: (de)select all objects",
                        "Toggle selection on all objects",
                        this, SLOT(heToggleSelectAllObjects()) );

  QString ha_id_objsel_select =
      registerHidAction("Object selection",
                        "Toggle selection of one object",
                        "Toggle selection of object under cursor; deslecting all other objects",
                        this, SLOT(heSelectObject(HidInputEvent::HidInputParams)),
                        OGL_TRIGGER);

  QString ha_id_objsel_select_multi =
      registerHidAction("Object selection",
                        "Toggle selection of an object",
                        "Toggle selection of object under cursor; do not deselect other objects",
                        this, SLOT(heSelectObjects(HidInputEvent::HidInputParams)),
                        OGL_TRIGGER);

  // Object Interaction
  //************************************************************************
  QString ha_id_objint_toggle_colaps =
      registerHidAction( "Object interaction",
                         "Toggle: Colapsed mode",
                         "Toggle colapsed mode for objects",
                         this, SLOT(heColapse()),
                         OGL_TRIGGER);

  QString ha_id_objint_toggle_close =
      registerHidAction( "Object interaction",
                         "Toggle: Close mode",
                         "Toggle close mode for objects",
                         this, SLOT(heClose()),
                         OGL_TRIGGER);

  QString ha_id_objint_toggle_surroundigsph =
      registerHidAction( "Object interaction",
                         "Toggle: Show surroundigsphere for objects",
                         "Toggle surroundigsphere for objects",
                         this, SLOT(heSurroundigsphere()),
                         OGL_TRIGGER);

  QString ha_id_objint_toggle_selectors =
      registerHidAction( "Object interaction",
                         "Toggle: Selectors for objects",
                         "Toggle selectors for objects",
                         this, SLOT(heSelectors()),
                         OGL_TRIGGER);


 QString ha_id_objint_recalc =
     registerHidAction( "Object interaction",
                        "Recalculate object",
                        "Recalculate object",
                        this, SLOT(heRecalc()),
                          OGL_TRIGGER);


  QString ha_id_objint_toggle_edit =
      registerHidAction( "Object interaction",
                         "Toggle: Edit mode",
                         "Toggle edit mode for editable objects",
                         this, SLOT(heEdit()),
                         OGL_TRIGGER);

  QString ha_id_objint_replot_high =
      registerHidAction( "Object interaction",
                         "Replot: QuickHigh",
                         "Replot with \"high\" resolution",
                         this, SLOT(heReplotQuickHigh()),
                         OGL_TRIGGER);

  QString ha_id_objint_replot_med =
      registerHidAction( "Object interaction",
                         "Replot: QuickMedium",
                         "Replot with \"medium\" resolution",
                         this, SLOT(heReplotQuickMedium()),
                         OGL_TRIGGER);

  QString ha_id_objint_replot_low =
      registerHidAction( "Object interaction",
                         "Replot: QuickLow",
                         "Replot with \"low\" resolution",
                         this, SLOT(heReplotQuickLow()),
                         OGL_TRIGGER);


  // Rendering
  //************************************************************************
  QString ha_id_render_toggle_shademode =
      registerHidAction( "Rendering",
                         "Toggle: Shading mode",
                         "Toggle shadeing mode",
                         this, SLOT(heToggleObjectDisplayMode()),
                         OGL_TRIGGER);

  QString ha_id_render_toggle_backgroundcolor =
      registerHidAction( "Rendering",
                         "Toggle: Background color",
                         "Toggle background color",
                         this, SLOT(heToggleBackgroundColor()),
                         OGL_TRIGGER);

  // Simulator
  //************************************************************************
  QString ha_id_sim_toggle =
      registerHidAction( "Simulator",
                         "Toggle: Simulation",
                         "Toggle simulation",
                         this, SLOT(heToggleSimulation()) );

  // Application -- Open/Close HidBindings view
  //************************************************************************
  QString ha_id_var_open_close_hbview =
      registerHidAction( "Application",
                         "Open/Close Hid help",
                         "Toggle open/close the Hid bindings help view",
                         this, SLOT(heOpenCloseHidHelp()) );

  // Various cleanup
  //************************************************************************
  QString ha_id_var_lm_rel =
      registerHidAction( "Various",
                         "Left Mouse Release",
                         "Stuff that happens on left mouse release",
                         this, SLOT(heLeftMouseReleaseStuff()) );



  //// Set up initial mapping
  registerHidMapping( ha_id_objsel_toggle_all,            new KeyPressInput( Qt::Key_A ) ); 
  registerHidMapping( ha_id_objint_toggle_colaps,         new KeyPressInput( Qt::Key_Z, Qt::ControlModifier) );
  registerHidMapping( ha_id_objint_toggle_close,          new KeyPressInput( Qt::Key_O, Qt::ControlModifier) );
  registerHidMapping( ha_id_objint_toggle_surroundigsph,  new KeyPressInput( Qt::Key_S, Qt::ShiftModifier) );
  registerHidMapping( ha_id_objint_toggle_selectors,      new KeyPressInput( Qt::Key_S, Qt::ControlModifier) );
  registerHidMapping( ha_id_objint_recalc,                new KeyPressInput( Qt::Key_R, Qt::ControlModifier) );

  registerHidMapping( ha_id_objint_toggle_edit,           new KeyPressInput( Qt::Key_E ) );
  registerHidMapping( ha_id_objint_replot_high,           new KeyPressInput( Qt::Key_P, Qt::ShiftModifier) );
  registerHidMapping( ha_id_objint_replot_med,            new KeyPressInput( Qt::Key_P ) );
  registerHidMapping( ha_id_objint_replot_low,            new KeyPressInput( Qt::Key_P, Qt::ControlModifier) );
  registerHidMapping( ha_id_sim_toggle,                   new KeyPressInput( Qt::Key_R ) );
  registerHidMapping( ha_id_render_toggle_shademode,      new KeyPressInput( Qt::Key_Z ) );
  registerHidMapping( ha_id_render_toggle_backgroundcolor,new KeyPressInput( Qt::Key_B, Qt::ControlModifier) );
  registerHidMapping( ha_id_camera_pos,                   new KeyPressInput( Qt::Key_C, Qt::ControlModifier) );

  registerHidMapping( ha_id_objsel_select,                new MousePressInput( Qt::RightButton ) );
  registerHidMapping( ha_id_view_lock_to,                 new MousePressInput( Qt::RightButton, Qt::ControlModifier ) );
  registerHidMapping( ha_id_objsel_select_multi,          new MousePressInput( Qt::RightButton, Qt::ShiftModifier ) );

  registerHidMapping( ha_id_view_move_camera,             new MouseMoveInput( Qt::LeftButton ) );
//  registerHidMapping( ha_id_objtrans_scale,               new MouseMoveInput( Qt::LeftButton, Qt::ControlModifier | Qt::AltModifier ) );
  registerHidMapping( ha_id_objtrans_move,                new MouseMoveInput( Qt::LeftButton, Qt::ShiftModifier ) );
  registerHidMapping( ha_id_objtrans_rotate,              new MouseMoveInput( Qt::LeftButton, Qt::ControlModifier ) );

  registerHidMapping( ha_id_var_lm_rel,                   new MouseReleaseInput( Qt::LeftButton ) );
  registerHidMapping( ha_id_var_open_close_hbview,        new KeyPressInput( Qt::Key_Question, Qt::ShiftModifier ) );

  registerHidMapping( ha_id_view_pan_h,                   new WheelInput( Qt::ControlModifier ) );
  registerHidMapping( ha_id_view_pan_v,                   new WheelInput( Qt::ShiftModifier ) );
  registerHidMapping( ha_id_view_zoom_z,                  new WheelInput( Qt::AltModifier ) );
  registerHidMapping( ha_id_view_zoom,                    new WheelInput() );
  registerHidMapping( ha_id_objtrans_scale,               new WheelInput( Qt::ControlModifier | Qt::ShiftModifier ) );
}



void DefaultHidManager::init(GMlibWrapper& gmlib) {
  _gmlib = &gmlib;
}
