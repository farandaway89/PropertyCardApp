#ifndef OPENSTREETMAPWIDGET_H
#define OPENSTREETMAPWIDGET_H

#include <QtWidgets>
#include <QWebEngineView>
#include <QWebEnginePage>
#include <QWebEngineProfile>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QTimer>
#include <QScrollArea>
#include <QLabel>
#include <QPushButton>
#include <QSpinBox>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFrame>
#include "ModernPropertyCard.h"

class OpenStreetMapWidget : public QWidget
{
    Q_OBJECT

public:
    explicit OpenStreetMapWidget(QWidget *parent = nullptr);
    void addProperty(const Property& property);
    void addProperties(const QList<Property>& properties);
    void removeProperty(int propertyId);
    void clearProperties();
    void setCenter(double latitude, double longitude);
    void setZoom(int level);
    void fitBounds();
    void showProperty(int propertyId);
    void updateProperty(const Property& property);
    QList<Property> getPropertiesInBounds(double north, double south, double east, double west);

signals:
    void propertyClicked(int propertyId);
    void propertyHovered(int propertyId);
    void mapBoundsChanged(double north, double south, double east, double west);
    void mapReady();

private:
    void setupUI();
    void setupWebView();
    void loadMapHTML();
    void injectMarkers();
    void setupNetworkManager();
    void updateMapDisplay();
    QString createMarkerScript(const Property& property);
    QString createMapHTML();
    void setupJavaScriptBridge();
    
    QWebEngineView *m_webView;
    QNetworkAccessManager *m_networkManager;
    QList<Property> m_properties;
    QMap<int, Property> m_propertyMap;
    bool m_mapReady;
    double m_centerLat;
    double m_centerLng;
    int m_zoomLevel;
    QTimer *m_updateTimer;

private slots:
    void onMapReady();
    void onPropertyClicked(int propertyId);
    void onPropertyHovered(int propertyId);
    void onBoundsChanged(double north, double south, double east, double west);
    void onNetworkReply(QNetworkReply *reply);
    void onUpdateTimer();
};

#endif // OPENSTREETMAPWIDGET_H