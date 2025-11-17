#ifndef MODERNPROPERTYCARD_H
#define MODERNPROPERTYCARD_H

#include <QtWidgets>
#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QProgressBar>
#include <QPushButton>
#include <QFrame>
#include <QMainWindow>
#include <QScrollArea>
#include <QLineEdit>
#include <QComboBox>
#include <QSlider>
#include <QSpinBox>
#include <QCheckBox>
#include <QGroupBox>
#include <QGridLayout>
#include <QDialog>
#include <QTextEdit>
#include <QTabWidget>
#include <QListWidget>
#include <QTableWidget>
#include <QHeaderView>
#include <QDateEdit>
#include <QCalendarWidget>
#include <QMessageBox>
#include <QFileDialog>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSettings>
#include <QTimer>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>
#include "MortgageCalculator.h"

// Forward declaration
class OpenStreetMapWidget;

struct Property {
    int id = -1;
    QString imageUrl;
    QString price;
    QString address;
    QString details;
    int trustScore;
    int beds;
    int baths;
    QString sqft;
    QString propertyType;
    QString status; // "For Sale", "Sold", "Pending", "Rent"
    QString yearBuilt;
    QString lotSize;
    QString parking;
    QString heating;
    QString cooling;
    QString description;
    QStringList amenities;
    QStringList imageUrls;
    QDateTime createdAt;
    QDateTime updatedAt;
    double latitude = 0.0;
    double longitude = 0.0;
    bool isFavorite = false;
};

struct SearchFilters {
    QString searchTerm;
    double minPrice = 0;
    double maxPrice = 10000000;
    int minBeds = 0;
    int maxBeds = 10;
    int minBaths = 0;
    int maxBaths = 10;
    QString propertyType = "All";
    QString status = "All";
    int minTrustScore = 0;
    int maxTrustScore = 100;
    QString sortBy = "price_asc"; // price_asc, price_desc, date_desc, trust_desc
};

class ModernPropertyCard : public QWidget {
    Q_OBJECT

private:
    QLabel *m_imageLabel;
    QLabel *m_priceLabel;
    QLabel *m_addressLabel;
    QLabel *m_detailsLabel;
    QProgressBar *m_trustScoreBar;
    QLabel *m_trustScoreLabel;
    QPushButton *m_favoriteBtn;
    QPushButton *m_tourBtn;
    QPushButton *m_detailsBtn;
    QPushButton *m_mapBtn;
    QLabel *m_statusLabel;
    QLabel *m_typeLabel;
    Property m_property;

public:
    explicit ModernPropertyCard(const Property& property, QWidget *parent = nullptr);
    void updateProperty(const Property& property);
    Property getProperty() const { return m_property; }

signals:
    void favoriteToggled(int propertyId, bool isFavorite);
    void tourRequested(int propertyId);
    void detailsRequested(int propertyId);
    void cardClicked(int propertyId);
    void mapRequested(int propertyId);

private slots:
    void onFavoriteClicked();
    void onTourClicked();
    void onDetailsClicked();
    void onMapClicked();

private:
    void setupModernLayout(const Property& property);
    void updateFavoriteButton();
    QString getRedfindInspiredStyle();
    void setupAnimations();
    
protected:
    void mousePressEvent(QMouseEvent *event) override;
};

class PropertyDetailsDialog : public QDialog {
    Q_OBJECT

public:
    explicit PropertyDetailsDialog(const Property& property, QWidget *parent = nullptr);

private:
    void setupUI(const Property& property);
    void loadPropertyImages();
    Property m_property;
    QLabel *m_mainImageLabel;
    QListWidget *m_imageList;
    QTextEdit *m_descriptionEdit;
    QTableWidget *m_amenitiesTable;
    QPushButton *m_favoriteBtn;
    QPushButton *m_tourBtn;
    QPushButton *m_contactBtn;

private slots:
    void onImageClicked(QListWidgetItem* item);
    void onFavoriteToggled();
    void onTourRequested();
    void onContactRequested();
};

class SearchAndFilterWidget : public QWidget {
    Q_OBJECT

public:
    explicit SearchAndFilterWidget(QWidget *parent = nullptr);
    SearchFilters getFilters() const;
    void resetFilters();

signals:
    void filtersChanged(const SearchFilters& filters);

private:
    void setupUI();
    void applyFilters();
    
    QLineEdit *m_searchEdit;
    QComboBox *m_typeCombo;
    QComboBox *m_statusCombo;
    QSpinBox *m_minPriceSpin;
    QSpinBox *m_maxPriceSpin;
    QSpinBox *m_minBedsSpin;
    QSpinBox *m_maxBedsSpin;
    QSpinBox *m_minBathsSpin;
    QSpinBox *m_maxBathsSpin;
    QSlider *m_trustScoreSlider;
    QComboBox *m_sortCombo;
    QPushButton *m_resetBtn;
    QPushButton *m_applyBtn;
};

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);

private:
    void setupUI();
    void setupMenuBar();
    void setupToolBar();
    void setupStatusBar();
    void loadProperties();
    void refreshPropertyCards();
    void applyFilters(const SearchFilters& filters);
    void showPropertyDetails(int propertyId);
    void exportToCSV();
    void importFromCSV();
    void showSettings();
    void showAbout();
    QList<Property> getFallbackProperties();
    
    QWidget *m_centralWidget;
    QVBoxLayout *m_mainLayout;
    SearchAndFilterWidget *m_searchWidget;
    QTabWidget *m_tabWidget;
    QScrollArea *m_scrollArea;
    QWidget *m_cardsWidget;
    QGridLayout *m_cardsLayout;
    OpenStreetMapWidget *m_mapWidget;
    QList<ModernPropertyCard*> m_propertyCards;
    QList<Property> m_allProperties;
    QList<Property> m_filteredProperties;
    QSettings *m_settings;
    QTimer *m_refreshTimer;
    
    // 메뉴와 툴바
    QMenuBar *m_menuBar;
    QToolBar *m_toolBar;
    QStatusBar *m_statusBar;
    
    // 액션들
    QAction *m_refreshAction;
    QAction *m_exportAction;
    QAction *m_importAction;
    QAction *m_settingsAction;
    QAction *m_aboutAction;
    QAction *m_exitAction;

private slots:
    void onFiltersChanged(const SearchFilters& filters);
    void onPropertyFavoriteToggled(int propertyId, bool isFavorite);
    void onPropertyTourRequested(int propertyId);
    void onPropertyDetailsRequested(int propertyId);
    void onPropertyCardClicked(int propertyId);
    void onPropertyMapRequested(int propertyId);
    void onMapPropertyClicked(int propertyId);
    void onMapPropertyHovered(int propertyId);
    void onMapBoundsChanged(double north, double south, double east, double west);
    void onRefreshTriggered();
    void onExportTriggered();
    void onImportTriggered();
    void onSettingsTriggered();
    void onAboutTriggered();
    void onAutoRefresh();
};

#endif // MODERNPROPERTYCARD_H

