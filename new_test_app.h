#ifndef NEW_TEST_APP_H
#define NEW_TEST_APP_H

#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTabWidget>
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
#include <QStackedWidget>

class NewTestMainWindow : public QWidget
{
    Q_OBJECT

public:
    NewTestMainWindow(QWidget *parent = nullptr);

private slots:
    void onDetailsClicked();
    void onMapClicked();
    void onTabChanged(int index);
    void onSearchClicked();
    void onFilterClicked();

private:
    void setupUI();
    void setupSearchTab();
    void setupMapTab();
    void setupFavoritesTab();
    void setupSettingsTab();
    
    QStackedWidget *m_stackedWidget;
    QWidget *m_searchTab;
    QWidget *m_mapTab;
    QWidget *m_favoritesTab;
    QWidget *m_settingsTab;
    QWebEngineView *m_webView;
};

#endif // NEW_TEST_APP_H