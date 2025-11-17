#ifndef TEST_APP_H
#define TEST_APP_H

#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTabWidget>
#include <QTextEdit>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QGroupBox>
#include <QGridLayout>
#include <QScrollArea>
#include <QFrame>
#include <QWebEngineView>
#include <QSlider>
#include <QMessageBox>
#include <QDebug>
#include <QCheckBox>

class TestMainWindow : public QWidget
{
    Q_OBJECT

public:
    TestMainWindow(QWidget *parent = nullptr);

private slots:
    void onDetailsClicked();
    void onMapClicked();
    void onTabChanged(int index);

private:
    void setupUI();
    QTabWidget *m_tabWidget;
};

#endif // TEST_APP_H