#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>

void MainWindow::iniUI()
{
    fLabCurFile=new QLabel;
    fLabCurFile->setMidLineWidth(50);
    fLabCurFile->setText("当前文件：");
    ui->statusbar->addWidget(fLabCurFile);
    progressbar=new QProgressBar;
    progressbar->setMinimum(5);
    progressbar->setMaximum(50);
    progressbar->setValue(ui->textEdit->font().pointSize());
    ui->statusbar->addWidget(progressbar);

    spinFontSize=new QSpinBox;
    ui->toolBar->addWidget(new QLabel("字体大小"));
    ui->toolBar->addWidget(spinFontSize);

    comboFont=new QFontComboBox;
    ui->toolBar->addWidget(new QLabel("字体"));
    ui->toolBar->addWidget(comboFont);
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    iniUI();
    setCentralWidget(ui->textEdit);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_about_triggered()
{
    QMessageBox::about(this, tr("work1"), tr("学号：2022428060122，姓名：邱晶晶"));
}

