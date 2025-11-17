#ifndef FINAL_APP_H
#define FINAL_APP_H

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
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QStackedWidget>
#include <QCheckBox>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QCheckBox>
#include <QStackedWidget>
#include <QTextEdit>
#include <QProgressBar>
#include <QListWidget>
#include <QTableWidget>
#include <QHeaderView>
#include <QSplitter>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include "ModernPropertyCard.h"

class FinalApp : public QWidget
{
    Q_OBJECT

public:
    FinalApp(QWidget *parent = nullptr);

private slots:
    void onSearchClicked();
    void onFilterClicked();
    void onResetClicked();
    void onPropertyClicked();
    void onMapClicked();
    void onFavoriteClicked();
    void onDetailClicked();
    void onTabChanged(int index);
    void showPropertyOnMap(const QString& address, int propertyIndex);
    void updateFavoritesList();
    void addFavoriteToDatabase(int propertyId);
    void removeFavoriteFromDatabase(int propertyId);
    void loadFavoritesFromDatabase();
    int getPropertyIdFromRow(int row);
    void toggleDarkMode(bool enabled);
    void applyDarkModeToChildren(QWidget* widget);
    void applyLightModeToChildren(QWidget* widget);
    void toggleEnglishLanguage(bool enabled);

private:
    void setupUI();
    void setupSearchTab();
    void setupMapTab();
    void setupFavoritesTab();
    void setupSettingsTab();
    void updatePropertyList();
    
    QStackedWidget *m_stackedWidget;
    QWidget *m_searchTab;
    QWidget *m_mapTab;
    QWidget *m_favoritesTab;
    QWidget *m_settingsTab;
    QWebEngineView *m_webView;
    QListWidget *m_propertyList;
    QTableWidget *m_propertyTable;
    
    // 검색 필터 위젯들
    QLineEdit *m_searchEdit;
    QSpinBox *m_minPriceSpin;
    QSpinBox *m_maxPriceSpin;
    QSpinBox *m_minBedsSpin;
    QSpinBox *m_maxBedsSpin;
    QSpinBox *m_minBathsSpin;
    QSpinBox *m_maxBathsSpin;
    QComboBox *m_typeCombo;
    QComboBox *m_statusCombo;
    QSlider *m_trustSlider;
    QComboBox *m_sortCombo;
    
    // 버튼들
    QPushButton *m_searchButton;
    QPushButton *m_filterButton;
    QPushButton *m_resetButton;
    QPushButton *m_refreshButton;
    
    // 탭 버튼들
    QPushButton *m_searchTabBtn;
    QPushButton *m_mapTabBtn;
    QPushButton *m_favoritesTabBtn;
    QPushButton *m_settingsTabBtn;
    
    // 주요 라벨들
    QLabel *m_logoLabel;
    QLabel *m_searchTitle;
    QLabel *m_resultTitle;
    QLabel *m_mapTitle;
    QLabel *m_favoritesTitle;
    QLabel *m_settingsTitle;
    
    // 필터 라벨들
    QLabel *m_priceTitle;
    QLabel *m_roomsTitle;
    QLabel *m_bedsLabel;
    QLabel *m_bathsLabel;
    QLabel *m_typeTitle;
    QLabel *m_statusTitle;
    QLabel *m_trustTitle;
    QLabel *m_trustValueLabel;
    QLabel *m_sortTitle;
    QLabel *m_mapSubtitle;
    QLabel *m_favoritesHelp;
    
    // 즐겨찾기 관련
    QList<int> m_favoriteIds;
    QListWidget *m_favoritesList;
    
    // 다크모드 관련
    bool m_darkMode;
    QCheckBox *m_darkModeCheckBox;
    
    // 데이터베이스 관련
    QSqlDatabase m_db;
    bool m_dbConnected;
    
    // 언어 설정
    bool m_englishMode;
    
    // 데이터베이스 관련 함수들
    bool connectToDatabase();
    QList<Property> loadPropertiesFromDatabase();
    void createTables();
    void insertSampleData();
    void refreshPropertyList();
    
    // 지도 관련 함수들
    QString generateMapHTML();
    
    // 샘플 데이터 생성
    QList<Property> generateSampleProperties();
};

#endif // FINAL_APP_H