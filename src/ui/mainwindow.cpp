#include "ui/mainwindow.h"
#include "settings.h"
#include "utils/resourcepaths.h"

#include <QHBoxLayout>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QFileDialog>
#include <QLabel>
#include <QGroupBox>
#include <cmath>
#include <iostream>

void MainWindow::initialize() {
    realtime = new Realtime;
    aspectRatioWidget = new AspectRatioWidget(this);
    aspectRatioWidget->setAspectWidget(realtime, 3.f/4.f);
    QHBoxLayout *hLayout = new QHBoxLayout;
    QVBoxLayout *vLayout = new QVBoxLayout();
    vLayout->setAlignment(Qt::AlignTop);

    // Scroll: claude generated start
    auto *sidebar = new QWidget;
    sidebar->setLayout(vLayout);
    auto *scroll = new QScrollArea;
    scroll->setWidget(sidebar);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scroll->setFixedWidth(300);
    hLayout->addWidget(scroll);
    // claude generated end

    hLayout->addWidget(aspectRatioWidget, 1);
    this->setLayout(hLayout);

    // same look as the Project 5 sidebar: bold section titles, a label, then a framed slider + box
    auto header = [vLayout](const QString &text) {
        auto *label = new QLabel(text);
        QFont font;
        font.setPointSize(12);
        font.setBold(true);
        label->setFont(font);
        vLayout->addWidget(label);
    };
    auto addRow = [vLayout](const QString &label, QWidget *slider, QWidget *box) {
        auto *group = new QGroupBox();
        auto *row = new QHBoxLayout();
        row->addWidget(slider);
        row->addWidget(box);
        group->setLayout(row);
        vLayout->addWidget(new QLabel(label));
        vLayout->addWidget(group);
    };
    auto toggle = [this, vLayout](const QString &label, bool &setting) {
        auto *box = new QCheckBox(label);
        box->setChecked(setting);
        vLayout->addWidget(box);
        connect(box, &QCheckBox::toggled, this, [this, &setting](bool value) {
            setting = value;
            realtime->settingsChanged();
        });
    };
    auto slider = [this, addRow](const QString &label, int min, int max, int scale, auto &setting) {
        auto *control = new QSlider(Qt::Horizontal);
        control->setRange(min, max);
        control->setValue(qRound(double(setting) * scale));
        auto *box = new QDoubleSpinBox();
        box->setDecimals(scale == 1 ? 0 : 2);
        box->setRange(double(min) / scale, double(max) / scale);
        box->setSingleStep(scale == 1 ? 1.0 : 0.1);
        box->setValue(double(setting));
        addRow(label, control, box);
        connect(control, &QSlider::valueChanged, this, [this, &setting, scale, box](int value) {
            setting = float(value) / scale;
            QSignalBlocker blocker(box);
            box->setValue(double(value) / scale);
            realtime->settingsChanged();
        });
        connect(box, &QDoubleSpinBox::valueChanged, this, [this, &setting, scale, control](double value) {
            setting = static_cast<std::remove_reference_t<decltype(setting)>>(value);
            QSignalBlocker blocker(control);
            control->setValue(qRound(value * scale));
            realtime->settingsChanged();
        });
    };

    uploadFile = new QPushButton(tr("Load Scene"));
    vLayout->addWidget(uploadFile);
    connectUploadFile();

    // Tessellation and camera controls (from Project 5)
    p1Slider = new QSlider(Qt::Horizontal);
    p1Slider->setRange(1, 25);
    p1Box = new QSpinBox();
    p1Box->setRange(1, 25);
    p2Slider = new QSlider(Qt::Horizontal);
    p2Slider->setRange(1, 25);
    p2Box = new QSpinBox();
    p2Box->setRange(1, 25);

    nearSlider = new QSlider(Qt::Horizontal); // hundredths
    nearSlider->setRange(1, 1000);
    nearBox = new QDoubleSpinBox();
    nearBox->setRange(0.01, 10.0);
    nearBox->setSingleStep(0.1);
    farSlider = new QSlider(Qt::Horizontal); // hundredths
    farSlider->setRange(1000, 10000);
    farBox = new QDoubleSpinBox();
    farBox->setRange(10.0, 100.0);
    farBox->setSingleStep(0.1);

    // Initial values come from settings; set before connecting so nothing fires early
    p1Slider->setValue(settings.shapeParameter1);
    p1Box->setValue(settings.shapeParameter1);
    p2Slider->setValue(settings.shapeParameter2);
    p2Box->setValue(settings.shapeParameter2);
    nearSlider->setValue(qRound(settings.nearPlane * 100.0));
    nearBox->setValue(settings.nearPlane);
    farSlider->setValue(qRound(settings.farPlane * 100.0));
    farBox->setValue(settings.farPlane);

    header(tr("Tessellation"));
    addRow(tr("Parameter 1:"), p1Slider, p1Box);
    addRow(tr("Parameter 2:"), p2Slider, p2Box);
    header(tr("Camera"));
    addRow(tr("Near Plane:"), nearSlider, nearBox);
    addRow(tr("Far Plane:"), farSlider, farBox);

    connectParam1();
    connectParam2();
    connectNear();
    connectFar();

    // particles: the pool holds 5000, so density (per frame) * 60 fps * life is kept at or under that
    const float maxParticles = 5000.f;
    auto *densitySlider = new QSlider(Qt::Horizontal);
    densitySlider->setRange(1, 500);
    auto *densityBox = new QSpinBox();
    densityBox->setRange(1, 500);
    densitySlider->setValue(settings.density);
    densityBox->setValue(settings.density);
    auto *lifeSlider = new QSlider(Qt::Horizontal); // hundredths of a second
    lifeSlider->setRange(10, 1000);
    auto *lifeBox = new QDoubleSpinBox();
    lifeBox->setRange(0.1, 10.0);
    lifeBox->setSingleStep(0.1);
    lifeSlider->setValue(qRound(settings.life * 100.0));
    lifeBox->setValue(settings.life);

    header(tr("Particles"));
    addRow(tr("Density:"), densitySlider, densityBox);
    addRow(tr("Life:"), lifeSlider, lifeBox);

    auto setDensity = [=, this](int value) {
        value = std::min(value, int(maxParticles / (60.f * settings.life)));
        settings.density = value;
        QSignalBlocker sliderBlocker(densitySlider), boxBlocker(densityBox);
        densitySlider->setValue(value);
        densityBox->setValue(value);
        realtime->settingsChanged();
    };
    auto setLife = [=, this](double value) {
        double limit = std::floor(maxParticles / (60.0 * settings.density) * 100.0) / 100.0;
        value = std::min(value, limit);
        settings.life = float(value);
        QSignalBlocker sliderBlocker(lifeSlider), boxBlocker(lifeBox);
        lifeSlider->setValue(qRound(value * 100.0));
        lifeBox->setValue(value);
        realtime->settingsChanged();
    };
    connect(densitySlider, &QSlider::valueChanged, this, setDensity);
    connect(densityBox, &QSpinBox::valueChanged, this, setDensity);
    connect(lifeSlider, &QSlider::valueChanged, this, [setLife](int value) { setLife(value / 100.0); });
    connect(lifeBox, &QDoubleSpinBox::valueChanged, this, setLife);

    header(tr("L-Systems"));
    slider(tr("Iterations:"), 1, 8, 1, settings.iterations);

    header(tr("Depth Shading"));
    slider(tr("Strength:"), 0, 100, 100, settings.depthDim);
    slider(tr("Start Distance:"), 0, 2000, 100, settings.depthNear);
    slider(tr("End Distance:"), 0, 2000, 100, settings.depthFar);

    header(tr("Post-processing"));
    toggle(tr("Bloom"), settings.bloomEnabled);
    slider(tr("Bloom Threshold:"), 0, 1000, 100, settings.bloomThreshold);
    slider(tr("Bloom Intensity:"), 0, 300, 100, settings.bloomIntensity);
    toggle(tr("Tone Mapping"), settings.toneMappingEnabled);
    slider(tr("Exposure:"), 1, 400, 100, settings.exposure);

    header(tr("ASCII"));
    toggle(tr("ASCII"), settings.asciiEnabled);
    slider(tr("ASCII Cell Size:"), 4, 32, 1, settings.asciiCellSize);
    toggle(tr("ASCII Color"), settings.asciiColor);
    slider(tr("ASCII Contrast:"), 20, 150, 100, settings.asciiContrast);
    slider(tr("ASCII Max Glyph:"), 1, 9, 1, settings.asciiMaxGlyph);
}

void MainWindow::finish() {
    realtime->finish();
    delete(realtime);
}

void MainWindow::connectUploadFile() {
    connect(uploadFile, &QPushButton::clicked, this, &MainWindow::onUploadFile);
}

void MainWindow::connectParam1() {
    connect(p1Slider, &QSlider::valueChanged, this, &MainWindow::onValChangeP1);
    connect(p1Box, static_cast<void(QSpinBox::*)(int)>(&QSpinBox::valueChanged),
            this, &MainWindow::onValChangeP1);
}

void MainWindow::connectParam2() {
    connect(p2Slider, &QSlider::valueChanged, this, &MainWindow::onValChangeP2);
    connect(p2Box, static_cast<void(QSpinBox::*)(int)>(&QSpinBox::valueChanged),
            this, &MainWindow::onValChangeP2);
}

void MainWindow::connectNear() {
    connect(nearSlider, &QSlider::valueChanged, this, &MainWindow::onValChangeNearSlider);
    connect(nearBox, static_cast<void(QDoubleSpinBox::*)(double)>(&QDoubleSpinBox::valueChanged),
            this, &MainWindow::onValChangeNearBox);
}

void MainWindow::connectFar() {
    connect(farSlider, &QSlider::valueChanged, this, &MainWindow::onValChangeFarSlider);
    connect(farBox, static_cast<void(QDoubleSpinBox::*)(double)>(&QDoubleSpinBox::valueChanged),
            this, &MainWindow::onValChangeFarBox);
}

void MainWindow::onUploadFile() {
    QString configFilePath = QFileDialog::getOpenFileName(
        this, tr("Load Scene"), sceneDirectory(), tr("Scene Files (*.json)"));

    if (configFilePath.isEmpty()) {
        std::cout << "Failed to load null scenefile." << std::endl;
        return;
    }

    settings.sceneFilePath = configFilePath.toStdString();

    std::cout << "Loaded scenefile: \"" << configFilePath.toStdString() << "\"." << std::endl;

    realtime->sceneChanged();
}

void MainWindow::onValChangeP1(int newValue) {
    p1Slider->setValue(newValue);
    p1Box->setValue(newValue);
    settings.shapeParameter1 = p1Slider->value();
    realtime->settingsChanged();
}

void MainWindow::onValChangeP2(int newValue) {
    p2Slider->setValue(newValue);
    p2Box->setValue(newValue);
    settings.shapeParameter2 = p2Slider->value();
    realtime->settingsChanged();
}

void MainWindow::onValChangeNearSlider(int newValue) {
    nearBox->setValue(newValue/100.f);
    settings.nearPlane = nearBox->value();
    realtime->settingsChanged();
}

void MainWindow::onValChangeFarSlider(int newValue) {
    farBox->setValue(newValue/100.f);
    settings.farPlane = farBox->value();
    realtime->settingsChanged();
}

void MainWindow::onValChangeNearBox(double newValue) {
    nearSlider->setValue(qRound(newValue*100.0));
    settings.nearPlane = nearBox->value();
    realtime->settingsChanged();
}

void MainWindow::onValChangeFarBox(double newValue) {
    farSlider->setValue(qRound(newValue*100.0));
    settings.farPlane = farBox->value();
    realtime->settingsChanged();
}
