#ifndef MAPWIDGET_H
#define MAPWIDGET_H

#include <QtWidgets>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsItem>
#include <QGraphicsObject>
#include <QGraphicsPixmapItem>
#include <QGraphicsEllipseItem>
#include <QGraphicsTextItem>
#include <QGraphicsRectItem>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QScrollBar>
#include <QPainter>
#include <QFont>
#include <QBrush>
#include <QPen>
#include <QTimer>
#include <QPropertyAnimation>
#include <QGraphicsDropShadowEffect>
#include "ModernPropertyCard.h"

class MapMarker {
public:
    int id;
    QString title;
    QString description;
    double latitude;
    double longitude;
    QString price;
    QString address;
    QString propertyType;
    int trustScore;
    bool isFavorite;
    
    MapMarker() : id(-1), latitude(0.0), longitude(0.0), trustScore(0), isFavorite(false) {}
    MapMarker(const Property& property);
    
    QJsonObject toJson() const {
        QJsonObject obj;
        obj["id"] = id;
        obj["title"] = title;
        obj["description"] = description;
        obj["lat"] = latitude;
        obj["lng"] = longitude;
        obj["price"] = price;
        obj["address"] = address;
        obj["propertyType"] = propertyType;
        obj["trustScore"] = trustScore;
        obj["isFavorite"] = isFavorite;
        return obj;
    }
};

class MapMarkerItem : public QGraphicsObject
{
    Q_OBJECT
public:
    MapMarkerItem(const MapMarker& marker, QGraphicsItem *parent = nullptr);
    
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    
    void setMarker(const MapMarker& marker);
    MapMarker getMarker() const { return m_marker; }
    
    void setHovered(bool hovered);
    void setSelected(bool selected);

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void hoverEnterEvent(QGraphicsSceneHoverEvent *event) override;
    void hoverLeaveEvent(QGraphicsSceneHoverEvent *event) override;

signals:
    void clicked(int propertyId);
    void hovered(int propertyId);

private:
    MapMarker m_marker;
    bool m_hovered;
    bool m_selected;
    QRectF m_boundingRect;
};

class MapWidget : public QGraphicsView
{
    Q_OBJECT

public:
    explicit MapWidget(QWidget *parent = nullptr);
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

protected:
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void drawBackground(QPainter *painter, const QRectF &rect) override;

private:
    void setupUI();
    void setupScene();
    void drawMap(QPainter *painter, const QRectF &rect);
    void drawGrid(QPainter *painter, const QRectF &rect);
    void drawStreets(QPainter *painter, const QRectF &rect);
    void drawLegend(QPainter *painter, const QRectF &rect);
    QPointF latLngToPixel(double lat, double lng) const;
    QPointF pixelToLatLng(const QPointF &pixel) const;
    void updateMarkerPositions();
    void fitToMarkers();
    
    QGraphicsScene *m_scene;
    QList<MapMarkerItem*> m_markerItems;
    QMap<int, MapMarkerItem*> m_propertyMarkers;
    QList<MapMarker> m_markers;
    
    // 지도 설정
    double m_centerLat;
    double m_centerLng;
    int m_zoomLevel;
    double m_scale;
    
    // 마우스 상호작용
    bool m_dragging;
    QPoint m_lastPanPoint;
    
    // 지도 범위
    double m_minLat, m_maxLat, m_minLng, m_maxLng;
    
    // 타이머
    QTimer *m_updateTimer;

private slots:
    void onMarkerClicked(int propertyId);
    void onMarkerHovered(int propertyId);
    void onUpdateTimer();
};

#endif // MAPWIDGET_H