#include "MainWindow.h"
#include "ui_MainWindow.h"
#include <QPushButton>
#include <cmath>
#include <QKeyEvent>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    currentNumber = "";
    isInputting = false;
    isError = false;
    firstOperand = 0.0;
    secondOperand = 0.0;
    operatorSymbol = "";
    isOperatorSelected = false;
    isCalculated = false;

    setStyleSheet(R"(
        QMainWindow {
            background-color: #e6f2d9;
        }

        QLabel#display {
            background-color: #e6f2d9;
            color: black;
            text-align: right;
            padding-right: 20px;
        }

        QPushButton {
            background-color: #f5f5f5;
            color: black;
            font-size: 16px;
            border-radius: 5px;
            border: 1px solid #dcdcdc;
        }

        QPushButton:hover {
            background-color: #e0e0e0;
        }

        QPushButton#btnEqual {
            background-color: #0078d7;
            color: white;
        }

        QPushButton#btnEqual:hover {
            background-color: #005a9e;
        }

        QPushButton#btnMC, QPushButton#btnMR, QPushButton#btnMPlus,
        QPushButton#btnMMinus, QPushButton#btnMS, QPushButton#btnMv {
            color: #808080;
        }
    )");


    ui->display->setText("0");
    ui->display->setAlignment(Qt::AlignRight);
    ui->display->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    ui->display->setStyleSheet("QLabel#display { font-size: 40px; padding-right: 20px; }");

    for (int i = 0; i <= 9; i++) {
        QString btnName = QString("btnNum%1").arg(i);
        QPushButton *numBtn = findChild<QPushButton*>(btnName);
        if (numBtn) {
            connect(numBtn, &QPushButton::clicked, this, &MainWindow::onNumButtonClicked);
        }
    }

    connect(ui->btnPeriod, &QPushButton::clicked, this, &MainWindow::on_btnPeriod_clicked);
    connect(ui->btnDel, &QPushButton::clicked, this, &MainWindow::on_btnDel_clicked);
    connect(ui->btnClearAll, &QPushButton::clicked, this, &MainWindow::on_btnClearAll_clicked);
    connect(ui->btnClearEntry, &QPushButton::clicked, this, &MainWindow::on_btnClearEntry_clicked);

    connect(ui->btnPlus, &QPushButton::clicked, this, &MainWindow::onOperatorClicked);
    connect(ui->btnMinus, &QPushButton::clicked, this, &MainWindow::onOperatorClicked);
    connect(ui->btnMultiple, &QPushButton::clicked, this, &MainWindow::onOperatorClicked);
    connect(ui->btnDivide, &QPushButton::clicked, this, &MainWindow::onOperatorClicked);
    connect(ui->btnEqual, &QPushButton::clicked, this, &MainWindow::on_btnEqual_clicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// 处理数字按键输入
void MainWindow::onNumButtonClicked()
{
    QPushButton *clickedBtn = qobject_cast<QPushButton*>(sender());
    if (!clickedBtn) return;

    QString numText = clickedBtn->text();
    if (isCalculated) {
        currentNumber = numText;
        isCalculated = false;
    } else if (currentNumber == "0" && !isInputting) {
        currentNumber = numText;
    } else {
        currentNumber += numText;
    }
    isInputting = true;
    ui->display->setText(currentNumber);
}

// 处理小数点输入
void MainWindow::on_btnPeriod_clicked()
{
    if (isCalculated) {
        currentNumber = "0.";
        isCalculated = false;
    } else if (!currentNumber.contains(".")) {
        currentNumber = currentNumber.isEmpty() ? "0." : currentNumber + ".";
    }
    isInputting = true;
    ui->display->setText(currentNumber);
}

// 处理退格操作
void MainWindow::on_btnDel_clicked()
{
    if (isCalculated) {
        currentNumber = "";
        isCalculated = false;
        ui->display->setText("0");
        return;
    }
    if (!currentNumber.isEmpty()) {
        currentNumber.chop(1);
        ui->display->setText(currentNumber.isEmpty() ? "0" : currentNumber);
    }
}

// 处理清除所有操作
void MainWindow::on_btnClearAll_clicked()
{
    currentNumber = "";
    isInputting = false;
    isError = false;
    firstOperand = 0.0;
    secondOperand = 0.0;
    operatorSymbol = "";
    isOperatorSelected = false;
    isCalculated = false;
    ui->display->setText("0");
}

// 处理清除当前条目操作
void MainWindow::on_btnClearEntry_clicked()
{
    currentNumber = "";
    isInputting = false;
    ui->display->setText("0");
}

// 处理双操作符（+、-、×、÷）
void MainWindow::onOperatorClicked()
{
    if (isError || (currentNumber.isEmpty() && !isCalculated)) return;

    QPushButton *clickedBtn = qobject_cast<QPushButton*>(sender());
    if (!clickedBtn) return;

    if (!isOperatorSelected) {
        firstOperand = isCalculated ? currentNumber.toDouble() : currentNumber.toDouble();
        operatorSymbol = clickedBtn->text();
        isOperatorSelected = true;
        currentNumber.clear();
        ui->display->setText(QString("%1 %2").arg(firstOperand).arg(operatorSymbol));
    } else {
        on_btnEqual_clicked();
        if (!isError) {
            firstOperand = currentNumber.toDouble();
            operatorSymbol = clickedBtn->text();
            currentNumber.clear();
            ui->display->setText(QString("%1 %2").arg(firstOperand).arg(operatorSymbol));
        }
    }
    isCalculated = false;
}

// 处理等号计算
void MainWindow::on_btnEqual_clicked()
{
    if (isError || !isOperatorSelected || currentNumber.isEmpty()) return;

    secondOperand = currentNumber.toDouble();
    double result = 0.0;
    isError = false;

    if (operatorSymbol == "+") result = firstOperand + secondOperand;
    else if (operatorSymbol == "-") result = firstOperand - secondOperand;
    else if (operatorSymbol == "×") result = firstOperand * secondOperand;
    else if (operatorSymbol == "÷") {
        if (qFuzzyCompare(secondOperand, 0.0)) {
            ui->display->setText("Error: Divide by 0");
            isError = true;
            return;
        }
        result = firstOperand / secondOperand;
    }

    QString resultStr = (result == floor(result)) ?
                            QString::number(static_cast<long long>(result)) :
                            QString::number(result, 'g', 10);
    ui->display->setText(resultStr);
    currentNumber = resultStr;
    isCalculated = true;
    isOperatorSelected = false;
}

// 处理倒数（1/x）计算
void MainWindow::on_btnInverse_clicked()
{
    if (isError) return;

    double num = isCalculated ? currentNumber.toDouble() : (currentNumber.isEmpty() ? 0.0 : currentNumber.toDouble());
    if (qFuzzyCompare(num, 0.0)) {
        ui->display->setText("Error: 1/0");
        isError = true;
        return;
    }

    double result = 1.0 / num;
    QString resultStr = (result == floor(result)) ?
                            QString::number(static_cast<long long>(result)) :
                            QString::number(result, 'g', 10);
    ui->display->setText(resultStr);
    currentNumber = resultStr;
    isCalculated = true;
    isInputting = false;
}

// 处理平方（x²）计算
void MainWindow::on_btnSquare_clicked()
{
    if (isError) return;

    double num = isCalculated ? currentNumber.toDouble() : (currentNumber.isEmpty() ? 0.0 : currentNumber.toDouble());
    double result = num * num;
    QString resultStr = (result == floor(result)) ?
                            QString::number(static_cast<long long>(result)) :
                            QString::number(result, 'g', 10);
    ui->display->setText(resultStr);
    currentNumber = resultStr;
    isCalculated = true;
    isInputting = false;
}

// 处理平方根（√x）计算
void MainWindow::on_btnSqrt_clicked()
{
    if (isError) return;

    double num = isCalculated ? currentNumber.toDouble() : (currentNumber.isEmpty() ? 0.0 : currentNumber.toDouble());
    if (num < 0) {
        ui->display->setText("Error: √负数");
        isError = true;
        return;
    }

    double result = sqrt(num);
    QString resultStr = (result == floor(result)) ?
                            QString::number(static_cast<long long>(result)) :
                            QString::number(result, 'g', 10);
    ui->display->setText(resultStr);
    currentNumber = resultStr;
    isCalculated = true;
    isInputting = false;
}

// 处理百分比（%）计算
void MainWindow::on_btnPercent_clicked()
{
    if (isError) return;

    double num = isCalculated ? currentNumber.toDouble() : (currentNumber.isEmpty() ? 0.0 : currentNumber.toDouble());
    double result = num / 100.0;
    QString resultStr = (result == floor(result)) ?
                            QString::number(static_cast<long long>(result)) :
                            QString::number(result, 'g', 10);
    ui->display->setText(resultStr);
    currentNumber = resultStr;
    isCalculated = true;
    isInputting = false;
}

// 处理正负号（+/-）切换
void MainWindow::on_btnSign_clicked()
{
    if (isError) return;

    if (currentNumber.isEmpty() && !isCalculated) {
        ui->display->setText("0");
        return;
    }

    double num = isCalculated ? currentNumber.toDouble() : currentNumber.toDouble();
    double result = -num;
    QString resultStr = (result == floor(result)) ?
                            QString::number(static_cast<long long>(result)) :
                            QString::number(result, 'g', 10);
    ui->display->setText(resultStr);
    currentNumber = resultStr;
    isInputting = true;
    isCalculated = false;
}
// ---------- 键盘事件支持 ----------
void MainWindow::keyPressEvent(QKeyEvent *event)
{
    int key = event->key();

    if (key >= Qt::Key_0 && key <= Qt::Key_9) {
        QString num = QString::number(key - Qt::Key_0);
        QPushButton *numBtn = findChild<QPushButton*>(QString("btnNum%1").arg(num));
        if (numBtn) numBtn->click();
    }

    else if (key == Qt::Key_Period || key == Qt::Key_Comma) {
        ui->btnPeriod->click();
    }

    else if (key == Qt::Key_Plus) ui->btnPlus->click();
    else if (key == Qt::Key_Minus) ui->btnMinus->click();
    else if (key == Qt::Key_Asterisk) ui->btnMultiple->click();
    else if (key == Qt::Key_Slash) ui->btnDivide->click();

    else if (key == Qt::Key_Equal || key == Qt::Key_Return || key == Qt::Key_Enter) {
        ui->btnEqual->click();
    }

    else if (key == Qt::Key_Backspace) {
        ui->btnDel->click();
    }

    else if (key == Qt::Key_Escape) {
        ui->btnClearAll->click();
    }

    else {
        QMainWindow::keyPressEvent(event);
    }
}
