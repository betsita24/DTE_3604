#ifndef ROLLINGBALLS_H
#define ROLLINGBALLS_H

#include "../../scenario.h"
#include "controller.h"

#include <parametrics/visualizers/gmpsurfparamlinesvisualizer.h>
#include <parametrics/visualizers/gmpsurftexvisualizer.h>

#include <QImageReader>
#include <fstream>
#include <filesystem>

//**********************************************************************
//**********************************************************************
//        Rolling balls eksampel
//**********************************************************************
//**********************************************************************

void rollingBalls(Scenario* scenario, int num_balls=100)
{
    std::ifstream inn1("data/data14b.txt");
    std::cout << "Current path: " << std::filesystem::current_path() << "\n";
    if (!inn1) {
        std::cerr << "Error opening the surface data file!" << std::endl;
        return;
    }
    Controller<double> *bs = new Controller<double>(inn1);
    inn1.close();

    // We have three options for visualizing:
    // 1. We can use texture (with or without GMmaterial)
    // 2. We can use default vizualizer (only GMmaterial)
    // 3. We can use Parameterlines (with GMmaterial)
    // Note that these must be used exclusive!!!

    // 1. - Texture-vizualizing
    // Remember that the paths is related to the BUILD-catalog!!!
    // ***********************************************************
    bs->setMaterial(GMmaterial::obsidian());
    QImageReader reader("data/HinLogoB.jpg");
    QImage img = reader.read();
    if (img.isNull()){
        std::cerr << "Feil: " << reader.errorString().toStdString() << std::endl;
    }
    img.convertTo(QImage::Format_RGBA8888);
    GMlib::GL::Texture texture1;
    texture1.create(GL_TEXTURE_2D);
    texture1.texImage2D(0, GL_RGB, img.width(), img.height(), 0, GL_RGBA, GL_UNSIGNED_BYTE,img.bits());
    auto tex_visualizer = new GMlib::PSurfTexVisualizer<double,3>;
    tex_visualizer->setTexture(texture1);
    bs->insertVisualizer(tex_visualizer);

    // 2. - Default-vizualizing
    // ************************
//    bs->toggleDefaultVisualizer();

    // 3. - Parameterlines visualizer
    // ******************************
//    auto p_line_viz = new GMlib::PSurfParamLinesVisualizer<double,3>; // to see the curvatures on the surface
//    bs->insertVisualizer(p_line_viz);

//    bs->setMaterial(GMlib::GMmaterial::polishedCopper());

    bs->sample(80, 80, 1, 1);
    scenario->scene()->insert(bs);

    bs->set(0.16, 0.2);               // max radius=0.4, radius variation=0.7, desity=1, compact=false
    bs->setEnergyLevel(2);
    bs->insertBallRandom(num_balls);  // Default is 100 balls
    bs->setPathTrack(50);             // Path track set on first ball
}

#endif // ROLLINGBALLS_H
