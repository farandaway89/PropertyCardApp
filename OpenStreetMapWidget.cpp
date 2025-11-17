#include "OpenStreetMapWidget.h"
#include <QApplication>
#include <QDebug>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QDesktopServices>
#include <QUrl>
#include <QWebEngineSettings>
#include <QWebChannel>
#include <QJsonDocument>

OpenStreetMapWidget::OpenStreetMapWidget(QWidget *parent)
    : QWidget(parent), m_mapReady(false), m_centerLat(37.5665), m_centerLng(126.9780), m_zoomLevel(13)
{
    setupUI();
    setupWebView();
    setupNetworkManager();
    
    m_updateTimer = new QTimer(this);
    m_updateTimer->setSingleShot(true);
    m_updateTimer->setInterval(500);
    connect(m_updateTimer, &QTimer::timeout, this, &OpenStreetMapWidget::onUpdateTimer);
}

void OpenStreetMapWidget::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    
    // 지도 컨트롤 패널 (더 컴팩트하게)
    QFrame *controlPanel = new QFrame();
    controlPanel->setStyleSheet("background-color: white; border-bottom: 1px solid #e2e8f0; padding: 8px;");
    controlPanel->setMaximumHeight(50); // 높이 제한
    QHBoxLayout *controlLayout = new QHBoxLayout(controlPanel);
    controlLayout->setContentsMargins(8, 4, 8, 4);
    
    // 지도 제목 (더 작게)
    QLabel *titleLabel = new QLabel("🗺️ 부동산 지도");
    titleLabel->setStyleSheet("font-size: 14px; font-weight: bold; color: #2d3748;");
    controlLayout->addWidget(titleLabel);
    
    controlLayout->addStretch();
    
    // 줌 컨트롤 (더 작게)
    QLabel *zoomLabel = new QLabel("줌:");
    zoomLabel->setStyleSheet("font-size: 12px;");
    controlLayout->addWidget(zoomLabel);
    
    QSpinBox *zoomSpin = new QSpinBox();
    zoomSpin->setRange(1, 20);
    zoomSpin->setValue(m_zoomLevel);
    zoomSpin->setStyleSheet("QSpinBox { padding: 2px; border: 1px solid #e2e8f0; border-radius: 3px; font-size: 12px; }");
    zoomSpin->setMaximumWidth(60);
    connect(zoomSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, &OpenStreetMapWidget::setZoom);
    controlLayout->addWidget(zoomSpin);
    
    // 새로고침 버튼 (더 작게)
    QPushButton *refreshBtn = new QPushButton("새로고침");
    refreshBtn->setStyleSheet("QPushButton { padding: 4px 8px; background-color: #4299e1; color: white; border: none; border-radius: 3px; font-weight: bold; font-size: 11px; }");
    refreshBtn->setMaximumHeight(30);
    connect(refreshBtn, &QPushButton::clicked, this, &OpenStreetMapWidget::injectMarkers);
    controlLayout->addWidget(refreshBtn);
    
    // 전체 보기 버튼 (더 작게)
    QPushButton *fitBtn = new QPushButton("전체 보기");
    fitBtn->setStyleSheet("QPushButton { padding: 4px 8px; background-color: #48bb78; color: white; border: none; border-radius: 3px; font-weight: bold; font-size: 11px; }");
    fitBtn->setMaximumHeight(30);
    connect(fitBtn, &QPushButton::clicked, this, &OpenStreetMapWidget::fitBounds);
    controlLayout->addWidget(fitBtn);
    
    mainLayout->addWidget(controlPanel);
    
    // 웹 엔진 뷰 (실제 지도 표시용)
    m_webView = new QWebEngineView();
    m_webView->setStyleSheet("border: none; background-color: white;");
    m_webView->setMinimumSize(1000, 700); // 최소 크기 설정
    setupWebView();
    mainLayout->addWidget(m_webView);
    
    // 상태바 (더 컴팩트하게)
    QFrame *statusBar = new QFrame();
    statusBar->setStyleSheet("background-color: #f7fafc; border-top: 1px solid #e2e8f0; padding: 3px;");
    statusBar->setMaximumHeight(25); // 높이 제한
    QHBoxLayout *statusLayout = new QHBoxLayout(statusBar);
    statusLayout->setContentsMargins(8, 2, 8, 2);
    
    QLabel *statusLabel = new QLabel("지도 준비 완료");
    statusLabel->setStyleSheet("font-size: 11px; color: #48bb78; font-weight: bold;");
    statusLayout->addWidget(statusLabel);
    
    statusLayout->addStretch();
    
    QLabel *markerCountLabel = new QLabel("마커: 0개");
    markerCountLabel->setStyleSheet("font-size: 11px; color: #4a5568;");
    statusLayout->addWidget(markerCountLabel);
    
    mainLayout->addWidget(statusBar);
}

void OpenStreetMapWidget::setupWebView()
{
    // 웹 엔진 설정
    QWebEngineSettings *settings = m_webView->settings();
    settings->setAttribute(QWebEngineSettings::JavascriptEnabled, true);
    settings->setAttribute(QWebEngineSettings::LocalContentCanAccessRemoteUrls, true);
    settings->setAttribute(QWebEngineSettings::AllowRunningInsecureContent, true);
    
    // JavaScript 브리지 설정
    setupJavaScriptBridge();
    
    // 지도 로드
    loadMapHTML();
}

void OpenStreetMapWidget::setupNetworkManager()
{
    m_networkManager = new QNetworkAccessManager(this);
    connect(m_networkManager, &QNetworkAccessManager::finished, this, &OpenStreetMapWidget::onNetworkReply);
}

QString OpenStreetMapWidget::createMapHTML()
{
    QString html = R"(
<!DOCTYPE html>
<html>
<head>
    <meta charset="utf-8">
    <title>OpenStreetMap 부동산 지도</title>
    <link rel="stylesheet" href="https://unpkg.com/leaflet@1.9.4/dist/leaflet.css" />
    <script src="https://unpkg.com/leaflet@1.9.4/dist/leaflet.js"></script>
    <style>
        body { 
            margin: 0; 
            padding: 0; 
            font-family: Arial, sans-serif; 
            background-color: #f5f5f5;
        }
        .container {
            display: flex;
            height: 100vh;
            width: 100vw;
        }
        .map-panel {
            flex: 1;
            position: relative;
            min-width: 65%;
            max-width: 80%;
        }
        .sidebar {
            width: 280px;
            min-width: 220px;
            max-width: 350px;
            background-color: white;
            border-left: 1px solid #e2e8f0;
            overflow-y: auto;
            flex-shrink: 0;
        }
        @media (max-width: 1200px) {
            .sidebar {
                width: 250px;
                min-width: 200px;
            }
            .map-panel {
                min-width: 70%;
            }
        }
        @media (max-width: 900px) {
            .container {
                flex-direction: column;
            }
            .map-panel {
                height: 60vh;
                min-width: 100%;
                max-width: 100%;
            }
            .sidebar {
                height: 40vh;
                width: 100%;
                min-width: 100%;
                max-width: 100%;
                border-left: none;
                border-top: 1px solid #e2e8f0;
            }
        }
        .map-title {
            font-size: 16px;
            font-weight: bold;
            color: #2d3748;
            padding: 12px;
            border-bottom: 1px solid #e2e8f0;
            background-color: #f7fafc;
            text-align: center;
        }
        .property-list {
            padding: 8px;
        }
        .property-card {
            background-color: white;
            border: 1px solid #e2e8f0;
            border-radius: 8px;
            padding: 12px;
            margin-bottom: 8px;
            border: 1px solid #e2e8f0;
            transition: transform 0.2s;
            cursor: pointer;
        }
        .property-card:hover {
            transform: translateY(-2px);
            border: 2px solid #4299e1;
        }
        .property-card.selected {
            border-color: #4299e1;
            background-color: #ebf8ff;
        }
        .property-title {
            font-weight: bold;
            font-size: 16px;
            color: #2d3748;
            margin-bottom: 8px;
        }
        .property-price {
            font-size: 18px;
            font-weight: bold;
            color: #e53e3e;
            margin-bottom: 8px;
        }
        .property-details {
            font-size: 14px;
            color: #4a5568;
            margin-bottom: 8px;
        }
        .property-trust {
            font-size: 12px;
            color: #48bb78;
            font-weight: 600;
        }
        .property-type {
            display: inline-block;
            background-color: #4299e1;
            color: white;
            padding: 2px 8px;
            border-radius: 12px;
            font-size: 11px;
            font-weight: bold;
            margin-bottom: 8px;
        }
        .favorite-btn {
            background-color: #e53e3e;
            color: white;
            border: none;
            padding: 6px 12px;
            border-radius: 4px;
            cursor: pointer;
            font-size: 12px;
            font-weight: bold;
            margin-top: 8px;
        }
        .favorite-btn:hover {
            background-color: #c53030;
        }
        .map-controls {
            position: absolute;
            top: 15px;
            right: 15px;
            z-index: 1000;
            background-color: rgba(255, 255, 255, 0.95);
            padding: 12px;
            border-radius: 8px;
            border: 2px solid #4299e1;
            backdrop-filter: blur(10px);
        }
        .control-btn {
            background-color: #4299e1;
            color: white;
            border: none;
            padding: 10px 16px;
            border-radius: 6px;
            cursor: pointer;
            font-size: 13px;
            font-weight: bold;
            margin: 3px;
            transition: all 0.2s ease;
            min-width: 80px;
        }
        .control-btn:hover {
            background-color: #3182ce;
            transform: translateY(-1px);
            border: 1px solid #cbd5e0;
        }
        #map {
            height: 100%;
            width: 100%;
        }
        .stats {
            background-color: #f7fafc;
            border-radius: 6px;
            padding: 10px;
            margin: 8px;
            border: 1px solid #e2e8f0;
        }
        .stat-item {
            display: inline-block;
            margin-right: 20px;
            font-size: 14px;
            color: #4a5568;
        }
        .stat-value {
            font-weight: bold;
            color: #2d3748;
        }
    </style>
</head>
<body>
    <div class="container">
        <div class="map-panel">
            <div id="map"></div>
            <div class=\"map-controls\">
                <button class=\"control-btn\" onclick=\"fitBounds()\">전체 보기</button>
                <button class=\"control-btn\" onclick=\"toggleMarkers()\">마커 토글</button>
            </div>
        </div>
        <div class="sidebar">
            <div class=\"map-title\">🗺️ 부동산 지도</div>
            <div class=\"stats\">
                <div class=\"stat-item\">
                    <span class=\"stat-value\">)" + QString::number(m_properties.size()) + R"(</span> 개의 부동산
                </div>
                <div class=\"stat-item\">
                    <span class=\"stat-value\">)" + QString::number(std::count_if(m_properties.begin(), m_properties.end(), [](const Property& p) { return p.isFavorite; })) + R"(</span> 개의 즐겨찾기
                </div>
            </div>
            <div class=\"property-list\">
)";

    // 부동산 카드들 추가
    for (const Property& property : m_properties) {
        html += QString(
            "<div class=\"property-card\" onclick=\"selectProperty(%1)\" data-property-id=\"%1\">"
            "<div class=\"property-type\">%2</div>"
            "<div class=\"property-title\">%3</div>"
            "<div class=\"property-price\">%4</div>"
            "<div class=\"property-details\">%5</div>"
            "<div class=\"property-trust\">신뢰도: %6%%</div>"
            "<button class=\"favorite-btn\" onclick=\"event.stopPropagation(); toggleFavorite(%1)\">"
            "%7"
            "</button>"
            "</div>"
        ).arg(property.id)
          .arg(property.propertyType)
          .arg(property.address)
          .arg(property.price)
          .arg(property.details)
          .arg(property.trustScore)
          .arg(property.isFavorite ? "♥ 즐겨찾기 해제" : "♡ 즐겨찾기 추가");
    }
    
    html += R"(
            </div>
        </div>
    </div>
    
    <script>
        let map;
        let markers = [];
        let selectedProperty = null;
        
        // 지도 초기화
        function initMap() {
            map = L.map('map').setView([)" + QString::number(m_centerLat) + ", " + QString::number(m_centerLng) + R"(], )" + QString::number(m_zoomLevel) + R"();
            
            // OpenStreetMap 타일 레이어 추가
            L.tileLayer('https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png', {
                attribution: '© OpenStreetMap contributors'
            }).addTo(map);
            
            // 부동산 마커 추가
            addPropertyMarkers();
        }
        
        // 부동산 마커 추가
        function addPropertyMarkers() {
            const properties = [)";

    // 부동산 데이터를 JavaScript 배열로 추가
    for (int i = 0; i < m_properties.size(); ++i) {
        const Property& property = m_properties[i];
        html += QString("{id: %1, lat: %2, lng: %3, address: '%4', price: '%5', type: '%6'}").arg(property.id)
                                                                                              .arg(property.latitude)
                                                                                              .arg(property.longitude)
                                                                                              .arg(property.address)
                                                                                              .arg(property.price)
                                                                                              .arg(property.propertyType);
        if (i < m_properties.size() - 1) {
            html += ",";
        }
    }
    
    html += R"(];
            
            properties.forEach(property => {
                const marker = L.marker([property.lat, property.lng])
                    .addTo(map)
                    .bindPopup('<div style=\"min-width: 200px;\"><h3>' + property.address + '</h3><p><strong>' + property.price + '</strong></p><p>' + property.type + '</p><button onclick=\"selectProperty(' + property.id + ')\" style=\"background-color: #4299e1; color: white; border: none; padding: 5px 10px; border-radius: 3px; cursor: pointer;\">상세보기</button></div>');
                
                marker.propertyId = property.id;
                markers.push(marker);
            });
        }
        
        // 부동산 선택
        function selectProperty(propertyId) {
            // 사이드바에서 해당 카드 하이라이트
            document.querySelectorAll('.property-card').forEach(card => {
                card.classList.remove('selected');
                if (card.dataset.propertyId == propertyId) {
                    card.classList.add('selected');
                    card.scrollIntoView({ behavior: 'smooth', block: 'center' });
                }
            });
            
            // 지도에서 해당 마커로 이동
            const marker = markers.find(m => m.propertyId == propertyId);
            if (marker) {
                map.setView(marker.getLatLng(), 16);
                marker.openPopup();
            }
            
            selectedProperty = propertyId;
            console.log('Property selected:', propertyId);
        }
        
        // 즐겨찾기 토글
        function toggleFavorite(propertyId) {
            console.log('Toggle favorite:', propertyId);
            // Qt 신호로 전송할 수 있도록 준비
        }
        
        // 전체 보기
        function fitBounds() {
            if (markers.length > 0) {
                const group = new L.featureGroup(markers);
                map.fitBounds(group.getBounds().pad(0.1));
            }
        }
        
        // 마커 토글
        function toggleMarkers() {
            markers.forEach(marker => {
                if (map.hasLayer(marker)) {
                    map.removeLayer(marker);
                } else {
                    map.addLayer(marker);
                }
            });
        }
        
        // 지도 로드 완료 후 초기화
        document.addEventListener('DOMContentLoaded', initMap);
    </script>
</body>
</html>
    )";
    
    return html;
}

void OpenStreetMapWidget::loadMapHTML()
{
    QString htmlContent = createMapHTML();
    m_webView->setHtml(htmlContent);
    
    // 지도 준비 완료
    QTimer::singleShot(1000, this, &OpenStreetMapWidget::onMapReady);
}

void OpenStreetMapWidget::addProperty(const Property& property)
{
    m_properties.append(property);
    m_propertyMap[property.id] = property;
    
    if (m_mapReady) {
        updateMapDisplay();
    } else {
        m_updateTimer->start();
    }
}

void OpenStreetMapWidget::addProperties(const QList<Property>& properties)
{
    for (const Property& property : properties) {
        addProperty(property);
    }
}

void OpenStreetMapWidget::removeProperty(int propertyId)
{
    for (int i = m_properties.size() - 1; i >= 0; --i) {
        if (m_properties[i].id == propertyId) {
            m_properties.removeAt(i);
            break;
        }
    }
    m_propertyMap.remove(propertyId);
    
    if (m_mapReady) {
        updateMapDisplay();
    }
}

void OpenStreetMapWidget::clearProperties()
{
    m_properties.clear();
    m_propertyMap.clear();
    
    if (m_mapReady) {
        updateMapDisplay();
    }
}

void OpenStreetMapWidget::setCenter(double latitude, double longitude)
{
    m_centerLat = latitude;
    m_centerLng = longitude;
    
    if (m_mapReady) {
        updateMapDisplay();
    }
}

void OpenStreetMapWidget::setZoom(int level)
{
    m_zoomLevel = level;
    
    if (m_mapReady) {
        updateMapDisplay();
    }
}

void OpenStreetMapWidget::fitBounds()
{
    if (m_mapReady) {
        updateMapDisplay();
    }
}

void OpenStreetMapWidget::showProperty(int propertyId)
{
    if (m_propertyMap.contains(propertyId)) {
        if (m_mapReady) {
            updateMapDisplay();
        }
    }
}

void OpenStreetMapWidget::updateProperty(const Property& property)
{
    m_propertyMap[property.id] = property;
    
    // 기존 프로퍼티 업데이트
    for (int i = 0; i < m_properties.size(); ++i) {
        if (m_properties[i].id == property.id) {
            m_properties[i] = property;
            break;
        }
    }
    
    if (m_mapReady) {
        updateMapDisplay();
    }
}

QList<Property> OpenStreetMapWidget::getPropertiesInBounds(double north, double south, double east, double west)
{
    QList<Property> properties;
    
    for (const Property& property : m_properties) {
        if (property.latitude >= south && property.latitude <= north &&
            property.longitude >= west && property.longitude <= east) {
            properties.append(property);
        }
    }
    
    return properties;
}

QString OpenStreetMapWidget::createMarkerScript(const Property& property)
{
    QJsonObject propertyObj;
    propertyObj["id"] = property.id;
    propertyObj["address"] = property.address;
    propertyObj["price"] = property.price;
    propertyObj["details"] = property.details;
    propertyObj["propertyType"] = property.propertyType;
    propertyObj["trustScore"] = property.trustScore;
    propertyObj["isFavorite"] = property.isFavorite;
    propertyObj["latitude"] = property.latitude;
    propertyObj["longitude"] = property.longitude;
    
    QJsonDocument doc(propertyObj);
    return QString("addProperty(%1);").arg(QString::fromUtf8(doc.toJson(QJsonDocument::Compact)));
}

void OpenStreetMapWidget::onMapReady()
{
    m_mapReady = true;
    qDebug() << "OpenStreetMap이 준비되었습니다.";
    emit mapReady();
    
    // 지도 표시 업데이트
    updateMapDisplay();
}

void OpenStreetMapWidget::onPropertyClicked(int propertyId)
{
    emit propertyClicked(propertyId);
}

void OpenStreetMapWidget::onPropertyHovered(int propertyId)
{
    emit propertyHovered(propertyId);
}

void OpenStreetMapWidget::onBoundsChanged(double north, double south, double east, double west)
{
    emit mapBoundsChanged(north, south, east, west);
}

void OpenStreetMapWidget::onNetworkReply(QNetworkReply *reply)
{
    Q_UNUSED(reply)
    // 네트워크 응답 처리 (필요시)
}

void OpenStreetMapWidget::onUpdateTimer()
{
    if (m_mapReady) {
        updateMapDisplay();
    }
}

void OpenStreetMapWidget::updateMapDisplay()
{
    if (!m_mapReady) return;
    
    QString htmlContent = createMapHTML();
    m_webView->setHtml(htmlContent);
}

void OpenStreetMapWidget::injectMarkers()
{
    if (m_mapReady) {
        updateMapDisplay();
    }
}

void OpenStreetMapWidget::setupJavaScriptBridge()
{
    // JavaScript에서 Qt로 신호를 보낼 수 있도록 설정
    // 이 부분은 나중에 더 정교하게 구현할 수 있습니다
}