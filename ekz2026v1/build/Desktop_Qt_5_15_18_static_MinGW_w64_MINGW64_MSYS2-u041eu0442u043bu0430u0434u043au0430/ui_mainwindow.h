/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.15.18
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QGridLayout *gridLayout_2;
    QTableWidget *tableWidget;
    QGroupBox *groupBox;
    QGridLayout *gridLayout;
    QPushButton *searchByNameButton;
    QLineEdit *searchNameEdit;
    QPushButton *loadComp2Button;
    QPushButton *createTestFilesButton;
    QPushButton *mergeBagButton;
    QPushButton *mergeCompButton;
    QPushButton *saveBagButton;
    QPushButton *loadBag1Button;
    QLabel *searchLabel;
    QPushButton *loadComp1Button;
    QPushButton *clearOutputButton;
    QPushButton *executeSortButton;
    QPushButton *loadBag2Button;
    QPushButton *deleteItemButton;
    QPushButton *addItemButton;
    QPushButton *saveCompButton;
    QComboBox *sortTypeComboBox;
    QLineEdit *sectionInputEdit;
    QLineEdit *nameInputEdit;
    QListWidget *listWidget;
    QLineEdit *sizeLimitEdit;
    QRadioButton *ascendingRadioButton;
    QLineEdit *priceInputEdit;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(496, 700);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        gridLayout_2 = new QGridLayout(centralwidget);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        tableWidget = new QTableWidget(centralwidget);
        tableWidget->setObjectName(QString::fromUtf8("tableWidget"));

        gridLayout_2->addWidget(tableWidget, 9, 0, 1, 1);

        groupBox = new QGroupBox(centralwidget);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        gridLayout = new QGridLayout(groupBox);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        searchByNameButton = new QPushButton(groupBox);
        searchByNameButton->setObjectName(QString::fromUtf8("searchByNameButton"));

        gridLayout->addWidget(searchByNameButton, 1, 3, 1, 1);

        searchNameEdit = new QLineEdit(groupBox);
        searchNameEdit->setObjectName(QString::fromUtf8("searchNameEdit"));

        gridLayout->addWidget(searchNameEdit, 1, 2, 1, 1);

        loadComp2Button = new QPushButton(groupBox);
        loadComp2Button->setObjectName(QString::fromUtf8("loadComp2Button"));

        gridLayout->addWidget(loadComp2Button, 0, 1, 1, 1);

        createTestFilesButton = new QPushButton(groupBox);
        createTestFilesButton->setObjectName(QString::fromUtf8("createTestFilesButton"));

        gridLayout->addWidget(createTestFilesButton, 2, 3, 1, 1);

        mergeBagButton = new QPushButton(groupBox);
        mergeBagButton->setObjectName(QString::fromUtf8("mergeBagButton"));

        gridLayout->addWidget(mergeBagButton, 1, 1, 1, 1);

        mergeCompButton = new QPushButton(groupBox);
        mergeCompButton->setObjectName(QString::fromUtf8("mergeCompButton"));

        gridLayout->addWidget(mergeCompButton, 1, 0, 1, 1);

        saveBagButton = new QPushButton(groupBox);
        saveBagButton->setObjectName(QString::fromUtf8("saveBagButton"));

        gridLayout->addWidget(saveBagButton, 3, 1, 1, 1);

        loadBag1Button = new QPushButton(groupBox);
        loadBag1Button->setObjectName(QString::fromUtf8("loadBag1Button"));

        gridLayout->addWidget(loadBag1Button, 0, 2, 1, 1);

        searchLabel = new QLabel(groupBox);
        searchLabel->setObjectName(QString::fromUtf8("searchLabel"));

        gridLayout->addWidget(searchLabel, 2, 1, 1, 1);

        loadComp1Button = new QPushButton(groupBox);
        loadComp1Button->setObjectName(QString::fromUtf8("loadComp1Button"));

        gridLayout->addWidget(loadComp1Button, 0, 0, 1, 1);

        clearOutputButton = new QPushButton(groupBox);
        clearOutputButton->setObjectName(QString::fromUtf8("clearOutputButton"));

        gridLayout->addWidget(clearOutputButton, 2, 2, 1, 1);

        executeSortButton = new QPushButton(groupBox);
        executeSortButton->setObjectName(QString::fromUtf8("executeSortButton"));

        gridLayout->addWidget(executeSortButton, 2, 0, 1, 1);

        loadBag2Button = new QPushButton(groupBox);
        loadBag2Button->setObjectName(QString::fromUtf8("loadBag2Button"));

        gridLayout->addWidget(loadBag2Button, 0, 3, 1, 1);

        deleteItemButton = new QPushButton(groupBox);
        deleteItemButton->setObjectName(QString::fromUtf8("deleteItemButton"));

        gridLayout->addWidget(deleteItemButton, 3, 3, 1, 1);

        addItemButton = new QPushButton(groupBox);
        addItemButton->setObjectName(QString::fromUtf8("addItemButton"));

        gridLayout->addWidget(addItemButton, 3, 2, 1, 1);

        saveCompButton = new QPushButton(groupBox);
        saveCompButton->setObjectName(QString::fromUtf8("saveCompButton"));

        gridLayout->addWidget(saveCompButton, 3, 0, 1, 1);


        gridLayout_2->addWidget(groupBox, 0, 0, 1, 1);

        sortTypeComboBox = new QComboBox(centralwidget);
        sortTypeComboBox->addItem(QString());
        sortTypeComboBox->addItem(QString());
        sortTypeComboBox->addItem(QString());
        sortTypeComboBox->setObjectName(QString::fromUtf8("sortTypeComboBox"));

        gridLayout_2->addWidget(sortTypeComboBox, 7, 0, 1, 1);

        sectionInputEdit = new QLineEdit(centralwidget);
        sectionInputEdit->setObjectName(QString::fromUtf8("sectionInputEdit"));

        gridLayout_2->addWidget(sectionInputEdit, 3, 0, 1, 1);

        nameInputEdit = new QLineEdit(centralwidget);
        nameInputEdit->setObjectName(QString::fromUtf8("nameInputEdit"));

        gridLayout_2->addWidget(nameInputEdit, 2, 0, 1, 1);

        listWidget = new QListWidget(centralwidget);
        listWidget->setObjectName(QString::fromUtf8("listWidget"));

        gridLayout_2->addWidget(listWidget, 8, 0, 1, 1);

        sizeLimitEdit = new QLineEdit(centralwidget);
        sizeLimitEdit->setObjectName(QString::fromUtf8("sizeLimitEdit"));

        gridLayout_2->addWidget(sizeLimitEdit, 6, 0, 1, 1);

        ascendingRadioButton = new QRadioButton(centralwidget);
        ascendingRadioButton->setObjectName(QString::fromUtf8("ascendingRadioButton"));
        ascendingRadioButton->setChecked(true);

        gridLayout_2->addWidget(ascendingRadioButton, 1, 0, 1, 1);

        priceInputEdit = new QLineEdit(centralwidget);
        priceInputEdit->setObjectName(QString::fromUtf8("priceInputEdit"));

        gridLayout_2->addWidget(priceInputEdit, 4, 0, 1, 1);

        MainWindow->setCentralWidget(centralwidget);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Shop Manager (COMP Template)", nullptr));
        groupBox->setTitle(QCoreApplication::translate("MainWindow", "Controls", nullptr));
        searchByNameButton->setText(QCoreApplication::translate("MainWindow", "Search", nullptr));
        searchNameEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "Enter name...", nullptr));
        loadComp2Button->setText(QCoreApplication::translate("MainWindow", "Load Comp 2", nullptr));
        createTestFilesButton->setText(QCoreApplication::translate("MainWindow", "Create Test Files", nullptr));
        mergeBagButton->setText(QCoreApplication::translate("MainWindow", "Merge Bag", nullptr));
        mergeCompButton->setText(QCoreApplication::translate("MainWindow", "Merge Comp", nullptr));
        saveBagButton->setText(QCoreApplication::translate("MainWindow", "Save Bag", nullptr));
        loadBag1Button->setText(QCoreApplication::translate("MainWindow", "Load Bag 1", nullptr));
        searchLabel->setText(QCoreApplication::translate("MainWindow", "Search:", nullptr));
        loadComp1Button->setText(QCoreApplication::translate("MainWindow", "Load Comp 1", nullptr));
        clearOutputButton->setText(QCoreApplication::translate("MainWindow", "Clear Output", nullptr));
        executeSortButton->setText(QCoreApplication::translate("MainWindow", "Sort", nullptr));
        loadBag2Button->setText(QCoreApplication::translate("MainWindow", "Load Bag 2", nullptr));
        deleteItemButton->setText(QCoreApplication::translate("MainWindow", "Delete choisen", nullptr));
        addItemButton->setText(QCoreApplication::translate("MainWindow", "Add element", nullptr));
        saveCompButton->setText(QCoreApplication::translate("MainWindow", "Save Comp", nullptr));
        sortTypeComboBox->setItemText(0, QCoreApplication::translate("MainWindow", "Bubble Sort", nullptr));
        sortTypeComboBox->setItemText(1, QCoreApplication::translate("MainWindow", "Selection Sort", nullptr));
        sortTypeComboBox->setItemText(2, QCoreApplication::translate("MainWindow", "std::sort", nullptr));

        sectionInputEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "Section", nullptr));
        nameInputEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "Name", nullptr));
        ascendingRadioButton->setText(QCoreApplication::translate("MainWindow", "RadioButton", nullptr));
        priceInputEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "Price", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
