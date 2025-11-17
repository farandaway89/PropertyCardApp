#include "MapWidget.h"
#include <QApplication>
#include <QDebug>
#include <QScrollBar>
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsSceneHoverEvent>
#include <QStyleOptionGraphicsItem>
#include <QFontMetrics>
#include <QLinearGradient>
#include <QRadialGradient>
#include <cmath>

// MapMarker 구현
MapMarker::MapMarker(const Property& property)
{
    id = property.id;
    title = property.address;
    description = property.details;
    latitude = property.latitude;
    longitude = property.longitude;
    price = property.price;
    address = property.address;
    propertyType = property.propertyType;
    trustScore = property.trustScore;
    isFavorite = property.isFavorite;
}

// MapMarkerItem 구현
MapMarkerItem::MapMarkerItem(const MapMarker& marker, QGraphicsItem *parent)
    : QGraphicsObject(parent), m_marker(marker), m_hovered(false), m_selected(false)
{
    setAcceptHoverEvents(true);
    setFlag(QGraphicsItem::ItemIsSelectable, true);
    setFlag(QGraphicsItem::ItemIsMovable, false);
    
    m_boundingRect = QRectF(-20, -20, 40, 40);
}

QRectF MapMarkerItem::boundingRect() const
{
    return m_boundingRect;
}

void MapMarkerItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option)
    Q_UNUSED(widget)
    
    painter->setRenderHint(QPainter::Antialiasing);
    
    // 마커 크기 계산
    int size = m_hovered ? 28 : 24;
    int shadowOffset = m_hovered ? 4 : 3;
    
    // 그림자 그리기 (더 부드러운 그림자)
    painter->setPen(Qt::NoPen);
    painter->setBrush(QColor(0, 0, 0, 80));
    painter->drawEllipse(-size/2 + shadowOffset, -size/2 + shadowOffset, size, size);
    
    // 마커 배경 (더 현실적인 집 모양)
    QRadialGradient gradient(0, -size/4, size/2);
    if (m_marker.isFavorite) {
        gradient.setColorAt(0, QColor(255, 100, 100));
        gradient.setColorAt(0.7, QColor(229, 62, 62));
        gradient.setColorAt(1, QColor(197, 48, 48));
    } else {
        gradient.setColorAt(0, QColor(100, 180, 255));
        gradient.setColorAt(0.7, QColor(66, 153, 225));
        gradient.setColorAt(1, QColor(49, 130, 206));
    }
    
    painter->setBrush(gradient);
    painter->setPen(QPen(Qt::white, 2));
    
    // 집 모양 그리기
    QPolygonF house;
    house << QPointF(0, -size/2)           // 지붕 꼭대기
          << QPointF(-size/2, -size/4)     // 지붕 왼쪽
          << QPointF(-size/2, size/2)      // 집 왼쪽 아래
          << QPointF(size/2, size/2)       // 집 오른쪽 아래
          << QPointF(size/2, -size/4)      // 지붕 오른쪽
          << QPointF(0, -size/2);          // 지붕 꼭대기로 돌아가기
    
    painter->drawPolygon(house);
    
    // 문 그리기
    painter->setPen(QPen(Qt::white, 1));
    painter->setBrush(QBrush(Qt::white));
    painter->drawRect(-size/8, size/4, size/4, size/4);
    
    // 창문 그리기
    painter->drawRect(size/8, -size/8, size/6, size/6);
    painter->drawRect(-size/4, -size/8, size/6, size/6);
    
    // 가격 표시 (마커 아래)
    if (m_hovered) {
        painter->setPen(QPen(QColor(50, 50, 50), 1));
        painter->setBrush(QBrush(QColor(255, 255, 255, 200)));
        QRectF priceRect = QRectF(-size, size/2 + 5, size * 2, 16);
        painter->drawRoundedRect(priceRect, 3, 3);
        
        painter->setPen(QPen(QColor(50, 50, 50)));
        painter->setFont(QFont("Arial", 8, QFont::Bold));
        painter->drawText(priceRect, Qt::AlignCenter, m_marker.price);
    }
    
    // 선택 상태 표시
    if (m_selected) {
        painter->setPen(QPen(QColor(255, 193, 7), 4));
        painter->setBrush(Qt::NoBrush);
        painter->drawEllipse(-size/2 - 4, -size/2 - 4, size + 8, size + 8);
    }
}

void MapMarkerItem::setMarker(const MapMarker& marker)
{
    m_marker = marker;
    update();
}

void MapMarkerItem::setHovered(bool hovered)
{
    if (m_hovered != hovered) {
        m_hovered = hovered;
        update();
    }
}

void MapMarkerItem::setSelected(bool selected)
{
    if (m_selected != selected) {
        m_selected = selected;
        update();
    }
}

void MapMarkerItem::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    Q_UNUSED(event)
    emit clicked(m_marker.id);
}

void MapMarkerItem::hoverEnterEvent(QGraphicsSceneHoverEvent *event)
{
    Q_UNUSED(event)
    setHovered(true);
    emit hovered(m_marker.id);
}

void MapMarkerItem::hoverLeaveEvent(QGraphicsSceneHoverEvent *event)
{
    Q_UNUSED(event)
    setHovered(false);
}

// MapWidget 구현
MapWidget::MapWidget(QWidget *parent)
    : QGraphicsView(parent), m_centerLat(37.5665), m_centerLng(126.9780), m_zoomLevel(12), 
      m_scale(1.0), m_dragging(false), m_minLat(37.4), m_maxLat(37.7), m_minLng(126.7), m_maxLng(127.2)
{
    setupUI();
    setupScene();
    
    m_updateTimer = new QTimer(this);
    m_updateTimer->setSingleShot(true);
    m_updateTimer->setInterval(100);
    connect(m_updateTimer, &QTimer::timeout, this, &MapWidget::onUpdateTimer);
    
    emit mapReady();
}

void MapWidget::setupUI()
{
    setRenderHint(QPainter::Antialiasing);
    setDragMode(QGraphicsView::RubberBandDrag);
    setResizeAnchor(QGraphicsView::AnchorUnderMouse);
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setFrameStyle(QFrame::NoFrame);
    setStyleSheet("QGraphicsView { background-color: #f0f8ff; border: 1px solid #ddd; }");
    
    // 마우스 휠 줌 활성화
    setInteractive(true);
    setDragMode(QGraphicsView::ScrollHandDrag);
}

void MapWidget::setupScene()
{
    m_scene = new QGraphicsScene(this);
    m_scene->setSceneRect(-2000, -2000, 4000, 4000);
    setScene(m_scene);
    
    // 지도 배경 설정
    m_scene->setBackgroundBrush(QBrush(QColor(240, 248, 255)));
}

void MapWidget::drawMap(QPainter *painter, const QRectF &rect)
{
    // 지도 배경 (더 현실적인 색상)
    QLinearGradient gradient(rect.topLeft(), rect.bottomLeft());
    gradient.setColorAt(0, QColor(230, 245, 255));  // 하늘색
    gradient.setColorAt(0.3, QColor(240, 255, 240)); // 연한 녹색 (육지)
    gradient.setColorAt(0.7, QColor(240, 255, 240)); // 연한 녹색 (육지)
    gradient.setColorAt(1, QColor(230, 245, 255));  // 하늘색
    painter->fillRect(rect, gradient);
    
    // 지도 제목
    painter->setPen(QPen(QColor(50, 50, 50), 2));
    painter->setFont(QFont("Arial", 16, QFont::Bold));
    painter->drawText(QRectF(rect.left() + 20, rect.top() + 20, 300, 30), 
                     Qt::AlignLeft | Qt::AlignVCenter, "서울시 부동산 지도");
    
    // 범례 그리기
    drawLegend(painter, rect);
    
    // 한강 그리기
    painter->setPen(QPen(QColor(135, 206, 250), 8)); // 하늘색 강
    painter->setBrush(QBrush(QColor(135, 206, 250, 100)));
    QRectF riverRect = QRectF(rect.left() + rect.width() * 0.2, rect.center().y() - 30, 
                             rect.width() * 0.6, 60);
    painter->drawRoundedRect(riverRect, 30, 30);
    
    // 주요 지역 그리기 (원형으로)
    painter->setPen(QPen(QColor(100, 100, 100), 2));
    painter->setBrush(QBrush(QColor(200, 200, 200, 150)));
    
    // 강남구
    QPointF gangnamCenter = QPointF(rect.left() + rect.width() * 0.6, rect.top() + rect.height() * 0.3);
    painter->drawEllipse(gangnamCenter, 40, 40);
    painter->setPen(QPen(QColor(50, 50, 50), 1));
    painter->setFont(QFont("Arial", 10, QFont::Bold));
    painter->drawText(QRectF(gangnamCenter.x() - 30, gangnamCenter.y() - 5, 60, 10), 
                     Qt::AlignCenter, "강남구");
    
    // 서초구
    QPointF seochoCenter = QPointF(rect.left() + rect.width() * 0.5, rect.top() + rect.height() * 0.4);
    painter->setPen(QPen(QColor(100, 100, 100), 2));
    painter->setBrush(QBrush(QColor(200, 200, 200, 150)));
    painter->drawEllipse(seochoCenter, 35, 35);
    painter->setPen(QPen(QColor(50, 50, 50), 1));
    painter->drawText(QRectF(seochoCenter.x() - 25, seochoCenter.y() - 5, 50, 10), 
                     Qt::AlignCenter, "서초구");
    
    // 송파구
    QPointF songpaCenter = QPointF(rect.left() + rect.width() * 0.7, rect.top() + rect.height() * 0.5);
    painter->setPen(QPen(QColor(100, 100, 100), 2));
    painter->setBrush(QBrush(QColor(200, 200, 200, 150)));
    painter->drawEllipse(songpaCenter, 30, 30);
    painter->setPen(QPen(QColor(50, 50, 50), 1));
    painter->drawText(QRectF(songpaCenter.x() - 25, songpaCenter.y() - 5, 50, 10), 
                     Qt::AlignCenter, "송파구");
    
    // 마포구
    QPointF mapoCenter = QPointF(rect.left() + rect.width() * 0.3, rect.top() + rect.height() * 0.4);
    painter->setPen(QPen(QColor(100, 100, 100), 2));
    painter->setBrush(QBrush(QColor(200, 200, 200, 150)));
    painter->drawEllipse(mapoCenter, 25, 25);
    painter->setPen(QPen(QColor(50, 50, 50), 1));
    painter->drawText(QRectF(mapoCenter.x() - 20, mapoCenter.y() - 5, 40, 10), 
                     Qt::AlignCenter, "마포구");
    
    // 중구
    QPointF jungCenter = QPointF(rect.left() + rect.width() * 0.4, rect.top() + rect.height() * 0.6);
    painter->setPen(QPen(QColor(100, 100, 100), 2));
    painter->setBrush(QBrush(QColor(200, 200, 200, 150)));
    painter->drawEllipse(jungCenter, 20, 20);
    painter->setPen(QPen(QColor(50, 50, 50), 1));
    painter->drawText(QRectF(jungCenter.x() - 15, jungCenter.y() - 5, 30, 10), 
                     Qt::AlignCenter, "중구");
    
    // 격자 그리기
    drawGrid(painter, rect);
    
    // 도로 그리기
    drawStreets(painter, rect);
}

void MapWidget::drawLegend(QPainter *painter, const QRectF &rect)
{
    // 범례 배경
    QRectF legendRect = QRectF(rect.right() - 200, rect.top() + 20, 180, 120);
    painter->setPen(QPen(QColor(100, 100, 100), 1));
    painter->setBrush(QBrush(QColor(255, 255, 255, 220)));
    painter->drawRoundedRect(legendRect, 8, 8);
    
    // 범례 제목
    painter->setPen(QPen(QColor(50, 50, 50), 1));
    painter->setFont(QFont("Arial", 10, QFont::Bold));
    painter->drawText(QRectF(legendRect.left() + 10, legendRect.top() + 10, 160, 20), 
                     Qt::AlignCenter, "범례");
    
    // 일반 부동산 마커
    QPointF normalMarkerPos = QPointF(legendRect.left() + 20, legendRect.top() + 40);
    painter->setPen(QPen(Qt::white, 2));
    painter->setBrush(QBrush(QColor(66, 153, 225)));
    painter->drawEllipse(normalMarkerPos, 8, 8);
    painter->setPen(QPen(QColor(50, 50, 50), 1));
    painter->setFont(QFont("Arial", 8));
    painter->drawText(QRectF(normalMarkerPos.x() + 15, normalMarkerPos.y() - 5, 120, 15), 
                     Qt::AlignLeft | Qt::AlignVCenter, "일반 부동산");
    
    // 즐겨찾기 부동산 마커
    QPointF favMarkerPos = QPointF(legendRect.left() + 20, legendRect.top() + 65);
    painter->setPen(QPen(Qt::white, 2));
    painter->setBrush(QBrush(QColor(229, 62, 62)));
    painter->drawEllipse(favMarkerPos, 8, 8);
    painter->setPen(QPen(QColor(50, 50, 50), 1));
    painter->drawText(QRectF(favMarkerPos.x() + 15, favMarkerPos.y() - 5, 120, 15), 
                     Qt::AlignLeft | Qt::AlignVCenter, "즐겨찾기");
    
    // 줌 레벨 표시
    painter->setPen(QPen(QColor(50, 50, 50), 1));
    painter->setFont(QFont("Arial", 8));
    painter->drawText(QRectF(legendRect.left() + 10, legendRect.bottom() - 20, 160, 15), 
                     Qt::AlignCenter, QString("줌 레벨: %1").arg(m_zoomLevel));
}

void MapWidget::drawGrid(QPainter *painter, const QRectF &rect)
{
    painter->setPen(QPen(QColor(200, 200, 200, 100), 1));
    
    // 세로선
    for (int x = int(rect.left()); x < int(rect.right()); x += 100) {
        painter->drawLine(x, rect.top(), x, rect.bottom());
    }
    
    // 가로선
    for (int y = int(rect.top()); y < int(rect.bottom()); y += 100) {
        painter->drawLine(rect.left(), y, rect.right(), y);
    }
}

void MapWidget::drawStreets(QPainter *painter, const QRectF &rect)
{
    QList<QLineF> streets;
    
    // 주요 도로들 (더 현실적인 패턴)
    painter->setPen(QPen(QColor(120, 120, 120), 3)); // 주요 도로
    
    // 한강대로 (한강을 따라)
    streets << QLineF(rect.left() + rect.width() * 0.1, rect.center().y() - 20, 
                     rect.right() - rect.width() * 0.1, rect.center().y() - 20);
    streets << QLineF(rect.left() + rect.width() * 0.1, rect.center().y() + 20, 
                     rect.right() - rect.width() * 0.1, rect.center().y() + 20);
    
    // 남북 주요 도로들
    streets << QLineF(rect.left() + rect.width() * 0.2, rect.top(), 
                     rect.left() + rect.width() * 0.2, rect.bottom());
    streets << QLineF(rect.left() + rect.width() * 0.4, rect.top(), 
                     rect.left() + rect.width() * 0.4, rect.bottom());
    streets << QLineF(rect.left() + rect.width() * 0.6, rect.top(), 
                     rect.left() + rect.width() * 0.6, rect.bottom());
    streets << QLineF(rect.left() + rect.width() * 0.8, rect.top(), 
                     rect.left() + rect.width() * 0.8, rect.bottom());
    
    // 동서 주요 도로들
    streets << QLineF(rect.left(), rect.top() + rect.height() * 0.2, 
                     rect.right(), rect.top() + rect.height() * 0.2);
    streets << QLineF(rect.left(), rect.top() + rect.height() * 0.4, 
                     rect.right(), rect.top() + rect.height() * 0.4);
    streets << QLineF(rect.left(), rect.top() + rect.height() * 0.6, 
                     rect.right(), rect.top() + rect.height() * 0.6);
    streets << QLineF(rect.left(), rect.top() + rect.height() * 0.8, 
                     rect.right(), rect.top() + rect.height() * 0.8);
    
    QVector<QLineF> streetVector;
    for (const QLineF& line : streets) {
        streetVector.append(line);
    }
    painter->drawLines(streetVector);
    
    // 보조 도로들
    painter->setPen(QPen(QColor(180, 180, 180), 1));
    QList<QLineF> minorStreets;
    
    // 보조 남북 도로들
    for (int i = 1; i < 10; ++i) {
        if (i % 2 == 1) continue; // 주요 도로 제외
        double x = rect.left() + (rect.width() / 10) * i;
        minorStreets << QLineF(x, rect.top(), x, rect.bottom());
    }
    
    // 보조 동서 도로들
    for (int i = 1; i < 10; ++i) {
        if (i % 2 == 1) continue; // 주요 도로 제외
        double y = rect.top() + (rect.height() / 10) * i;
        minorStreets << QLineF(rect.left(), y, rect.right(), y);
    }
    
    QVector<QLineF> minorStreetVector;
    for (const QLineF& line : minorStreets) {
        minorStreetVector.append(line);
    }
    painter->drawLines(minorStreetVector);
}

QPointF MapWidget::latLngToPixel(double lat, double lng) const
{
    // 위도/경도를 픽셀로 변환 (더 정확한 변환)
    double x = (lng - m_minLng) / (m_maxLng - m_minLng) * 4000 - 2000;
    double y = (m_maxLat - lat) / (m_maxLat - m_minLat) * 4000 - 2000;
    
    // 지도 중심을 기준으로 조정
    double centerX = (m_centerLng - m_minLng) / (m_maxLng - m_minLng) * 4000 - 2000;
    double centerY = (m_maxLat - m_centerLat) / (m_maxLat - m_minLat) * 4000 - 2000;
    
    return QPointF(x - centerX, y - centerY);
}

QPointF MapWidget::pixelToLatLng(const QPointF &pixel) const
{
    double lng = m_minLng + (pixel.x() + 2000) / 4000 * (m_maxLng - m_minLng);
    double lat = m_maxLat - (pixel.y() + 2000) / 4000 * (m_maxLat - m_minLat);
    return QPointF(lng, lat);
}

void MapWidget::addProperty(const Property& property)
{
    MapMarker marker(property);
    m_markers.append(marker);
    
    MapMarkerItem *item = new MapMarkerItem(marker);
    m_scene->addItem(item);
    m_markerItems.append(item);
    m_propertyMarkers[property.id] = item;
    
    connect(item, &MapMarkerItem::clicked, this, &MapWidget::onMarkerClicked);
    connect(item, &MapMarkerItem::hovered, this, &MapWidget::onMarkerHovered);
    
    updateMarkerPositions();
}

void MapWidget::addProperties(const QList<Property>& properties)
{
    for (const Property& property : properties) {
        addProperty(property);
    }
}

void MapWidget::removeProperty(int propertyId)
{
    if (m_propertyMarkers.contains(propertyId)) {
        MapMarkerItem *item = m_propertyMarkers[propertyId];
        m_scene->removeItem(item);
        m_markerItems.removeAll(item);
        m_propertyMarkers.remove(propertyId);
        delete item;
        
        // 마커 목록에서도 제거
        for (int i = 0; i < m_markers.size(); ++i) {
            if (m_markers[i].id == propertyId) {
                m_markers.removeAt(i);
                break;
            }
        }
    }
}

void MapWidget::clearProperties()
{
    for (MapMarkerItem *item : m_markerItems) {
        m_scene->removeItem(item);
        delete item;
    }
    m_markerItems.clear();
    m_propertyMarkers.clear();
    m_markers.clear();
}

void MapWidget::setCenter(double latitude, double longitude)
{
    m_centerLat = latitude;
    m_centerLng = longitude;
    
    QPointF center = latLngToPixel(latitude, longitude);
    centerOn(center);
}

void MapWidget::setZoom(int level)
{
    m_zoomLevel = qBound(1, level, 20);
    m_scale = pow(1.2, m_zoomLevel - 12);
    
    QTransform transform;
    transform.scale(m_scale, m_scale);
    setTransform(transform);
}

void MapWidget::fitBounds()
{
    if (m_markers.isEmpty()) return;
    
    // 모든 마커를 포함하는 경계 계산
    double minLat = m_markers[0].latitude;
    double maxLat = m_markers[0].latitude;
    double minLng = m_markers[0].longitude;
    double maxLng = m_markers[0].longitude;
    
    for (const MapMarker& marker : m_markers) {
        minLat = qMin(minLat, marker.latitude);
        maxLat = qMax(maxLat, marker.latitude);
        minLng = qMin(minLng, marker.longitude);
        maxLng = qMax(maxLng, marker.longitude);
    }
    
    // 여백 추가
    double latRange = maxLat - minLat;
    double lngRange = maxLng - minLng;
    double margin = 0.1;
    
    minLat -= latRange * margin;
    maxLat += latRange * margin;
    minLng -= lngRange * margin;
    maxLng += lngRange * margin;
    
    // 지도 범위 업데이트
    m_minLat = minLat;
    m_maxLat = maxLat;
    m_minLng = minLng;
    m_maxLng = maxLng;
    
    // 마커 위치 업데이트
    updateMarkerPositions();
    
    // 중심점 설정
    double centerLat = (minLat + maxLat) / 2;
    double centerLng = (minLng + maxLng) / 2;
    setCenter(centerLat, centerLng);
    
    // 줌 레벨 조정
    QPolygonF scenePolygon = mapToScene(viewport()->rect());
    QRectF sceneRect = scenePolygon.boundingRect();
    double scaleX = sceneRect.width() / (4000 * (maxLng - minLng) / (m_maxLng - m_minLng));
    double scaleY = sceneRect.height() / (4000 * (maxLat - minLat) / (m_maxLat - m_minLat));
    double scale = qMin(scaleX, scaleY);
    
    int zoomLevel = 12 + log(scale) / log(1.2);
    setZoom(qBound(1, zoomLevel, 20));
}

void MapWidget::showProperty(int propertyId)
{
    if (m_propertyMarkers.contains(propertyId)) {
        MapMarkerItem *item = m_propertyMarkers[propertyId];
        centerOn(item->pos());
        setZoom(16);
        
        // 선택 상태 표시
        for (MapMarkerItem *marker : m_markerItems) {
            marker->setSelected(marker == item);
        }
    }
}

void MapWidget::updateProperty(const Property& property)
{
    if (m_propertyMarkers.contains(property.id)) {
        MapMarkerItem *item = m_propertyMarkers[property.id];
        MapMarker newMarker(property);
        item->setMarker(newMarker);
        
        // 마커 목록 업데이트
        for (int i = 0; i < m_markers.size(); ++i) {
            if (m_markers[i].id == property.id) {
                m_markers[i] = newMarker;
                break;
            }
        }
        
        updateMarkerPositions();
    }
}

QList<Property> MapWidget::getPropertiesInBounds(double north, double south, double east, double west)
{
    QList<Property> properties;
    
    for (const MapMarker& marker : m_markers) {
        if (marker.latitude >= south && marker.latitude <= north &&
            marker.longitude >= west && marker.longitude <= east) {
            Property property;
            property.id = marker.id;
            property.address = marker.address;
            property.price = marker.price;
            property.details = marker.description;
            property.propertyType = marker.propertyType;
            property.trustScore = marker.trustScore;
            property.isFavorite = marker.isFavorite;
            property.latitude = marker.latitude;
            property.longitude = marker.longitude;
            properties.append(property);
        }
    }
    
    return properties;
}

void MapWidget::updateMarkerPositions()
{
    for (MapMarkerItem *item : m_markerItems) {
        MapMarker marker = item->getMarker();
        QPointF pos = latLngToPixel(marker.latitude, marker.longitude);
        item->setPos(pos);
    }
}

void MapWidget::fitToMarkers()
{
    if (m_markers.isEmpty()) return;
    
    fitBounds();
}

void MapWidget::wheelEvent(QWheelEvent *event)
{
    // 줌 인/아웃
    // const double scaleFactor = 1.15; // 사용하지 않음
    if (event->angleDelta().y() > 0) {
        m_zoomLevel = qMin(20, m_zoomLevel + 1);
    } else {
        m_zoomLevel = qMax(1, m_zoomLevel - 1);
    }
    
    setZoom(m_zoomLevel);
    event->accept();
}

void MapWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_dragging = true;
        m_lastPanPoint = event->pos();
        setCursor(Qt::ClosedHandCursor);
    }
    QGraphicsView::mousePressEvent(event);
}

void MapWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (m_dragging) {
        QPoint delta = event->pos() - m_lastPanPoint;
        horizontalScrollBar()->setValue(horizontalScrollBar()->value() - delta.x());
        verticalScrollBar()->setValue(verticalScrollBar()->value() - delta.y());
        m_lastPanPoint = event->pos();
    }
    QGraphicsView::mouseMoveEvent(event);
}

void MapWidget::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_dragging = false;
        setCursor(Qt::ArrowCursor);
    }
    QGraphicsView::mouseReleaseEvent(event);
}

void MapWidget::drawBackground(QPainter *painter, const QRectF &rect)
{
    drawMap(painter, rect);
}

void MapWidget::onMarkerClicked(int propertyId)
{
    emit propertyClicked(propertyId);
}

void MapWidget::onMarkerHovered(int propertyId)
{
    emit propertyHovered(propertyId);
}

void MapWidget::onUpdateTimer()
{
    // 타이머 기반 업데이트 (필요시)
}