#include "calculator.h"
#include <QGridLayout>
#include <QMessageBox>

Calculator::Calculator(QWidget *parent) : QWidget(parent)
{
    setWindowTitle("Калькулятор");
    resize(300, 350);

    firstNumber = 0.0;
    currentOp = "";
    waitingForSecond = false;

    QGridLayout *layout = new QGridLayout(this);

    display = new QLineEdit("0", this);
    display->setReadOnly(true);
    display->setAlignment(Qt::AlignRight);
    display->setMinimumHeight(45);
    layout->addWidget(display, 0, 0, 1, 4);

    QPushButton *btnClear = new QPushButton("C", this);
    QPushButton *btnSign = new QPushButton("+/-", this);
    QPushButton *btnDiv = new QPushButton("/", this);
    QPushButton *btnMul = new QPushButton("*", this);
    QPushButton *btnSub = new QPushButton("-", this);
    QPushButton *btnAdd = new QPushButton("+", this);
    QPushButton *btnEqual = new QPushButton("=", this);
    QPushButton *btnDot = new QPushButton(".", this);

    layout->addWidget(btnClear, 1, 0, 1, 2);
    layout->addWidget(btnSign, 1, 2);
    layout->addWidget(btnDiv, 1, 3);

    layout->addWidget(btnMul, 2, 3);
    layout->addWidget(btnSub, 3, 3);
    layout->addWidget(btnAdd, 4, 3);

    layout->addWidget(btnDot, 5, 2);
    layout->addWidget(btnEqual, 5, 3);

    QString digits[10] = {"0", "1", "2", "3", "4", "5", "6", "7", "8", "9"};
    QPushButton *digitButtons[10];

    for (int i = 0; i < 10; i++) {
        digitButtons[i] = new QPushButton(digits[i], this);
        connect(digitButtons[i], &QPushButton::clicked, this, &Calculator::onDigitClicked);
    }

    layout->addWidget(digitButtons[7], 2, 0);
    layout->addWidget(digitButtons[8], 2, 1);
    layout->addWidget(digitButtons[9], 2, 2);

    layout->addWidget(digitButtons[4], 3, 0);
    layout->addWidget(digitButtons[5], 3, 1);
    layout->addWidget(digitButtons[6], 3, 2);

    layout->addWidget(digitButtons[1], 4, 0);
    layout->addWidget(digitButtons[2], 4, 1);
    layout->addWidget(digitButtons[3], 4, 2);

    layout->addWidget(digitButtons[0], 5, 0, 1, 2);

    connect(btnClear, &QPushButton::clicked, this, &Calculator::onClearClicked);
    connect(btnSign, &QPushButton::clicked, this, &Calculator::onSignClicked);
    connect(btnDot, &QPushButton::clicked, this, &Calculator::onDotClicked);
    connect(btnEqual, &QPushButton::clicked, this, &Calculator::onEqualClicked);

    connect(btnAdd, &QPushButton::clicked, this, &Calculator::onOperationClicked);
    connect(btnSub, &QPushButton::clicked, this, &Calculator::onOperationClicked);
    connect(btnMul, &QPushButton::clicked, this, &Calculator::onOperationClicked);
    connect(btnDiv, &QPushButton::clicked, this, &Calculator::onOperationClicked);
}

void Calculator::onDigitClicked()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    QString digit = btn->text();

    if (display->text() == "0" || waitingForSecond) {
        display->setText(digit);
        waitingForSecond = false;
    } else {
        display->setText(display->text() + digit);
    }
}

void Calculator::onDotClicked()
{
    if (waitingForSecond) {
        display->setText("0.");
        waitingForSecond = false;
        return;
    }

    if (!display->text().contains(".")) {
        display->setText(display->text() + ".");
    }
}

void Calculator::onSignClicked()
{
    double value = display->text().toDouble();
    if (value != 0.0) {
        value = -value;
        display->setText(QString::number(value));
    }
}

void Calculator::onOperationClicked()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    double currentValue = display->text().toDouble();

    if (!currentOp.isEmpty() && !waitingForSecond) {
        calculate(currentValue);
    } else {
        firstNumber = currentValue;
    }

    currentOp = btn->text();
    waitingForSecond = true;
}

void Calculator::onEqualClicked()
{
    if (currentOp.isEmpty() || waitingForSecond) {
        return;
    }

    double secondNumber = display->text().toDouble();
    calculate(secondNumber);
    currentOp = "";
    waitingForSecond = true;
}

void Calculator::onClearClicked()
{
    firstNumber = 0.0;
    currentOp = "";
    waitingForSecond = false;
    display->setText("0");
}

void Calculator::calculate(double secondNumber)
{
    if (currentOp == "+") {
        firstNumber = firstNumber + secondNumber;
    } else if (currentOp == "-") {
        firstNumber = firstNumber - secondNumber;
    } else if (currentOp == "*") {
        firstNumber = firstNumber * secondNumber;
    } else if (currentOp == "/") {
        if (secondNumber == 0.0) {
            QMessageBox::critical(this, "Ошибка", "Деление на ноль невозможно!");
            onClearClicked();
            return;
        }
        firstNumber = firstNumber / secondNumber;
    }

    display->setText(QString::number(firstNumber));
}
