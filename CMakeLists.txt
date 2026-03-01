# Minimum CMake version required
# -- 3.8  for compile featurs controll
# -- 3.11 for target declarations with no souces and a following
#         target_sources directive

cmake_minimum_required(VERSION 3.16)

#cmake_policy(SET CMP0092 NEW)

# Global name of the project
project(GMlib-Demo VERSION 0.9.0 LANGUAGES C CXX)

# Add executable target
add_executable( ${PROJECT_NAME}
  test_app/curves_and_surfaces/b_spline/bspline.h

  test_app/curves_and_surfaces/sub_division_curve/subdivision_curve.h
  test_app/curves_and_surfaces/model_curve/model_curve.h

  test_app/curves_and_surfaces/blending_spline/blending_spline.h
  test_app/curves_and_surfaces/blending_spline_surface/blending_spline_surface.h

)


set(CMAKE_VERBOSE_MAKEFILE ON)
####################
# Configure Wintendo

# IF on Wintendo platform
#if(MSVC AND NOT VCPKG_TOOLCHAIN)
#  message(FATAL_ERROR
#    "Enable VCPKG toolchain on MSVC platform\n"
#    "  Star over; CMAKE_TOOLCHAIN_FILE definition missing!\n"
#    "  i.e.: cmake -DCMAKE_TOOLCHAIN_FILE=<path_to>\\vcpkg\\scripts\\buildsystems\\vcpkg.cmake <path_to>\\source\\"
#    )
#endif()


####################
# Configure gmlib2qt
find_package(gmlib 1.0 REQUIRED CONFIG NO_DEFAULT_PATH)
file(COPY ${CMAKE_SOURCE_DIR}/data DESTINATION ${CMAKE_BINARY_DIR})


# Legg til GLAD som eget bibliotek
add_library(glad STATIC ${CMAKE_SOURCE_DIR}/../gmlib/glad/src/glad.c)
set_target_properties(glad PROPERTIES LINKER_LANGUAGE C)
target_include_directories(glad PUBLIC ${CMAKE_SOURCE_DIR}/../gmlib/glad/include)




################################
# Configure Qt6 packages
find_package(Qt6 REQUIRED COMPONENTS
            Core
            Gui
            Quick
            QuickControls2
            OpenGL
            OpenGLWidgets
            Widgets)

target_link_libraries(${PROJECT_NAME}
            gmlib::gmlib
            Qt6::Core
            Qt6::Gui
            Qt6::Quick
            Qt6::QuickControls2
            Qt6::OpenGL
            Qt6::OpenGLWidgets
            Qt6::Widgets
            glad)


###########################
# Compiler spesific options

# Get GMlib Transitive target COMPILE properties
get_target_property(DEMO_GMLIB_TRANS_INTERFACE_COMPILE_DEFINITIONS gmlib::gmlib INTERFACE_COMPILE_DEFINITIONS)
get_target_property(DEMO_GMLIB_TRANS_INTERFACE_COMPILE_FEATURES gmlib::gmlib INTERFACE_COMPILE_FEATURES)
get_target_property(DEMO_GMLIB_TRANS_INTERFACE_COMPILE_OPTIONS gmlib::gmlib INTERFACE_COMPILE_OPTIONS)

# Set GMlib INTERFACE target COMPILE property dependency on GMlib2 PUBLIC profile
target_compile_definitions(${PROJECT_NAME} PUBLIC ${DEMO_GMLIB_TRANS_INTERFACE_COMPILE_DEFINITIONS})
target_compile_features(${PROJECT_NAME}    PUBLIC ${DEMO_GMLIB_TRANS_INTERFACE_COMPILE_FEATURES})
target_compile_options(${PROJECT_NAME}     PUBLIC ${DEMO_GMLIB_TRANS_INTERFACE_COMPILE_OPTIONS})

# Turn off platform-spesific extensions
set_target_properties(${PROJECT_NAME} PROPERTIES
  CXX_EXTENSIONS OFF
)

# Add additional compile options
target_compile_options(${PROJECT_NAME}
#  PUBLIC $<$<CXX_COMPILER_ID:AppleClang>:
#    -some-compiler-flag # somewhere over the rainbow
#    >
  PUBLIC $<$<CXX_COMPILER_ID:Clang>:
    -Wno-unused-parameter
    -Wno-old-style-cast
    -Wno-implicit-fallthrough
    -Wno-shadow
    -Wno-reserved-id-macro
    -Wno-unreachable-code
    -Wno-unreachable-code-return
    -Wno-unused-macros
    -Wno-undefined-reinterpret-cast
    -Wno-redundant-parens
    -Wno-inconsistent-missing-destructor-override
    -Wno-zero-as-null-pointer-constant
    -Wno-ctad-maybe-unsupported
    -Wno-unsafe-buffer-usage
    -Wno-header-hygiene
    -Wno-switch-default
    -Wno-reserved-identifier
    >
#  PUBLIC $<$<CXX_COMPILER_ID:GNU>:
#    -some-compiler-flag
#    >
#  PUBLIC $<$<CXX_COMPILER_ID:MSVC>:
#    /some-compiler-option
#    >
    )




# Qt moc'ing
qt_wrap_cpp( HDRS_MOC
  hidmanager/hidaction.h
  hidmanager/hidmanager.h
  hidmanager/hidmanagertreemodel.h
  hidmanager/standardhidmanager.h
  hidmanager/defaulthidmanager.h
  application/fboinsgrenderer.h
  application/gmlibwrapper.h
  application/guiapplication.h
  application/window.h
  scenario.h)
target_sources( ${PROJECT_NAME} PRIVATE ${HDRS_MOC})


# Qt resouces files
qt_add_resources( RCCS_MOC
  application/application.qrc)
target_sources( ${PROJECT_NAME} PRIVATE ${RCCS_MOC})


# Sources
target_sources( ${PROJECT_NAME} PRIVATE
  hidmanager/hidaction.cpp
  hidmanager/hidbinding.cpp
  hidmanager/hidinput.cpp
  hidmanager/hidinputevent.cpp
  hidmanager/hidkbmouseinput.cpp
  hidmanager/hidmanager.cpp
  hidmanager/hidmanagertreemodel.cpp
  hidmanager/standardhidmanager.cpp
  hidmanager/defaulthidmanager.cpp

  application/fboinsgrenderer.cpp
  application/gmlibwrapper.cpp
  application/guiapplication.cpp
  application/window.cpp
  application/main.cpp

  scenario.cpp
  )

  target_sources(
    ${PROJECT_NAME} PRIVATE FILE_SET HEADERS FILES
  hidmanager/hidaction.h
  hidmanager/hidbinding.h
  hidmanager/hidinput.h
  hidmanager/hidinputevent.h
  hidmanager/hidkbmouseinput.h
  hidmanager/hidmanager.h
  hidmanager/hidmanagertreemodel.h
  hidmanager/standardhidmanager.h
  hidmanager/defaulthidmanager.h

  application/fboinsgrenderer.h
  application/gmlibwrapper.h
  application/guiapplication.h
  application/window.h

  scenario.h

  test_app/rolling_ball/rollingballs.h
  test_app/rolling_ball/RollingBall.h
  test_app/rolling_ball/CollisionObj.h
  test_app/rolling_ball/controller.h

  test_app/finite_element/finite_element_example.h
  test_app/finite_element/FEMobject.h
  test_app/finite_element/FEMobject.c
  test_app/first_demo/eksempel_1.h
  test_app/first_demo/testSurface_1.h

  # develop_test/blendMatTriangle.h
  # develop_test/circlespline.h
  # develop_test/CylinderBlend.h
  # develop_test/CylinderBlend2.h
  # develop_test/CylinderVertex.h
  # develop_test/eksempel_1.h
  # develop_test/eksempel_2.h
  # develop_test/ERBScopy_test.h
  # develop_test/GM_boks.h
  # develop_test/kameraSim.h
  # develop_test/kleinsBottle.h
  # develop_test/myB-spline.h
  # develop_test/simpleCurve.h
  # develop_test/simpleCurve2.h
  # develop_test/simpleCurve3.h
  # develop_test/simpleCurve4.h
  # develop_test/simpleSurf.h
  # develop_test/SpherBlend.h
  # develop_test/SpherBlend2.h
  # develop_test/SphereVertex.h
  # develop_test/subCylinderTr.h
  # develop_test/subDivCu.h
  # develop_test/subpatchTri.h
  # develop_test/subSphVerTr.h
  # develop_test/testcurve1.h
  # develop_test/testblend2Dsurf.h
  # develop_test/testSurface_1.h
  # develop_test/testSurface_2.h
  # develop_test/eksempel_10_work.h
  # develop_test/RGBkube.h
  # develop_test/sphericalharmonics.h
  )

