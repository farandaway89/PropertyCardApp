#include "new_test_app.h"

NewTestMainWindow::NewTestMainWindow(QWidget *parent) : QWidget(parent)
{
    setupUI();
}

void NewTestMainWindow::setupUI()
{
    setWindowTitle("스마트 부동산 검색 - 개선된 버전");
    setMinimumSize(1400, 900);
    resize(1600, 1000);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    // 상단 네비게이션 바
    QFrame *navBar = new QFrame();
    navBar->setStyleSheet("background-color: #2d3748; padding: 0px;");
    navBar->setFixedHeight(60);
    QHBoxLayout *navLayout = new QHBoxLayout(navBar);
    navLayout->setContentsMargins(20, 0, 20, 0);
    navLayout->setSpacing(0);

    // 로고/제목
    QLabel *logoLabel = new QLabel("🏠 스마트 부동산");
    logoLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: white;");
    navLayout->addWidget(logoLabel);

    navLayout->addStretch();

    // 네비게이션 버튼들
    QPushButton *searchBtn = new QPushButton("🔍 검색");
    searchBtn->setStyleSheet("QPushButton { background-color: #4299e1; color: white; border: none; padding: 12px 24px; font-size: 16px; font-weight: bold; border-radius: 6px; } QPushButton:hover { background-color: #3182ce; } QPushButton:pressed { background-color: #2c5282; }");
    searchBtn->setFixedHeight(45);
    connect(searchBtn, &QPushButton::clicked, [this]() { m_stackedWidget->setCurrentIndex(0); });
    navLayout->addWidget(searchBtn);

    QPushButton *mapBtn = new QPushButton("🗺️ 지도");
    mapBtn->setStyleSheet("QPushButton { background-color: transparent; color: white; border: 2px solid white; padding: 10px 22px; font-size: 16px; font-weight: bold; border-radius: 6px; } QPushButton:hover { background-color: white; color: #2d3748; }");
    mapBtn->setFixedHeight(45);
    connect(mapBtn, &QPushButton::clicked, [this]() { m_stackedWidget->setCurrentIndex(1); });
    navLayout->addWidget(mapBtn);

    QPushButton *favoritesBtn = new QPushButton("❤️ 즐겨찾기");
    favoritesBtn->setStyleSheet("QPushButton { background-color: transparent; color: white; border: 2px solid white; padding: 10px 22px; font-size: 16px; font-weight: bold; border-radius: 6px; } QPushButton:hover { background-color: white; color: #2d3748; }");
    favoritesBtn->setFixedHeight(45);
    connect(favoritesBtn, &QPushButton::clicked, [this]() { m_stackedWidget->setCurrentIndex(2); });
    navLayout->addWidget(favoritesBtn);

    QPushButton *settingsBtn = new QPushButton("⚙️ 설정");
    settingsBtn->setStyleSheet("QPushButton { background-color: transparent; color: white; border: 2px solid white; padding: 10px 22px; font-size: 16px; font-weight: bold; border-radius: 6px; } QPushButton:hover { background-color: white; color: #2d3748; }");
    settingsBtn->setFixedHeight(45);
    connect(settingsBtn, &QPushButton::clicked, [this]() { m_stackedWidget->setCurrentIndex(3); });
    navLayout->addWidget(settingsBtn);

    mainLayout->addWidget(navBar);

    // 스택 위젯 (전체 화면 탭)
    m_stackedWidget = new QStackedWidget();
    m_stackedWidget->setStyleSheet("QStackedWidget { background-color: #f7fafc; }");

    // 각 탭 설정
    setupSearchTab();
    setupMapTab();
    setupFavoritesTab();
    setupSettingsTab();

    mainLayout->addWidget(m_stackedWidget);
}

void NewTestMainWindow::setupSearchTab()
{
    m_searchTab = new QWidget();
    QVBoxLayout *searchLayout = new QVBoxLayout(m_searchTab);
    searchLayout->setContentsMargins(20, 20, 20, 20);
    searchLayout->setSpacing(20);

    // 검색 헤더
    QFrame *searchHeader = new QFrame();
    searchHeader->setStyleSheet("background-color: white; border-radius: 12px; padding: 20px; border: 1px solid #e2e8f0;");
    QVBoxLayout *headerLayout = new QVBoxLayout(searchHeader);

    QLabel *titleLabel = new QLabel("부동산 검색");
    titleLabel->setStyleSheet("font-size: 32px; font-weight: bold; color: #2d3748; margin-bottom: 10px;");
    headerLayout->addWidget(titleLabel);

    QLabel *subtitleLabel = new QLabel("원하는 조건으로 부동산을 검색해보세요");
    subtitleLabel->setStyleSheet("font-size: 18px; color: #718096; margin-bottom: 20px;");
    headerLayout->addWidget(subtitleLabel);

    // 검색 입력
    QHBoxLayout *searchInputLayout = new QHBoxLayout();
    QLineEdit *searchEdit = new QLineEdit();
    searchEdit->setPlaceholderText("주소, 지역명, 아파트명으로 검색...");
    searchEdit->setStyleSheet("QLineEdit { padding: 15px; border: 2px solid #e2e8f0; border-radius: 8px; font-size: 16px; } QLineEdit:focus { border-color: #4299e1; }");
    searchEdit->setFixedHeight(50);
    searchInputLayout->addWidget(searchEdit);

    QPushButton *searchBtn = new QPushButton("검색");
    searchBtn->setStyleSheet("QPushButton { background-color: #4299e1; color: white; border: none; padding: 15px 30px; font-size: 16px; font-weight: bold; border-radius: 8px; } QPushButton:hover { background-color: #3182ce; }");
    searchBtn->setFixedHeight(50);
    connect(searchBtn, &QPushButton::clicked, this, &NewTestMainWindow::onSearchClicked);
    searchInputLayout->addWidget(searchBtn);

    headerLayout->addLayout(searchInputLayout);
    searchLayout->addWidget(searchHeader);

    // 필터 섹션
    QFrame *filterFrame = new QFrame();
    filterFrame->setStyleSheet("background-color: white; border-radius: 12px; padding: 20px; border: 1px solid #e2e8f0;");
    QGridLayout *filterLayout = new QGridLayout(filterFrame);
    filterLayout->setSpacing(15);

    // 가격 필터
    QLabel *priceLabel = new QLabel("가격 범위");
    priceLabel->setStyleSheet("font-size: 18px; font-weight: bold; color: #2d3748;");
    filterLayout->addWidget(priceLabel, 0, 0, 1, 4);

    QSpinBox *minPrice = new QSpinBox();
    minPrice->setRange(0, 10000000);
    minPrice->setSuffix("만원");
    minPrice->setValue(0);
    minPrice->setStyleSheet("QSpinBox { padding: 10px; font-size: 14px; border: 1px solid #e2e8f0; border-radius: 6px; }");
    minPrice->setFixedHeight(45);
    filterLayout->addWidget(minPrice, 1, 0);

    QLabel *toLabel = new QLabel("~");
    toLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #4a5568;");
    toLabel->setAlignment(Qt::AlignCenter);
    filterLayout->addWidget(toLabel, 1, 1);

    QSpinBox *maxPrice = new QSpinBox();
    maxPrice->setRange(0, 10000000);
    maxPrice->setSuffix("만원");
    maxPrice->setValue(10000000);
    maxPrice->setStyleSheet("QSpinBox { padding: 10px; font-size: 14px; border: 1px solid #e2e8f0; border-radius: 6px; }");
    maxPrice->setFixedHeight(45);
    filterLayout->addWidget(maxPrice, 1, 2);

    QPushButton *filterBtn = new QPushButton("필터 적용");
    filterBtn->setStyleSheet("QPushButton { background-color: #48bb78; color: white; border: none; padding: 10px 20px; font-size: 14px; font-weight: bold; border-radius: 6px; } QPushButton:hover { background-color: #38a169; }");
    filterBtn->setFixedHeight(45);
    connect(filterBtn, &QPushButton::clicked, this, &NewTestMainWindow::onFilterClicked);
    filterLayout->addWidget(filterBtn, 1, 3);

    searchLayout->addWidget(filterFrame);

    // 부동산 목록
    QFrame *listFrame = new QFrame();
    listFrame->setStyleSheet("background-color: white; border-radius: 12px; padding: 20px; border: 1px solid #e2e8f0;");
    QVBoxLayout *listLayout = new QVBoxLayout(listFrame);

    QLabel *listTitle = new QLabel("검색 결과");
    listTitle->setStyleSheet("font-size: 24px; font-weight: bold; color: #2d3748; margin-bottom: 15px;");
    listLayout->addWidget(listTitle);

    QScrollArea *scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setStyleSheet("QScrollArea { border: none; }");

    QWidget *cardsWidget = new QWidget();
    QGridLayout *cardsLayout = new QGridLayout(cardsWidget);
    cardsLayout->setSpacing(15);

    // 샘플 부동산 카드들
    QStringList properties = {
        "강남구 역삼동 테헤란로 123 - 12억 5천만원 - 아파트",
        "서초구 서초동 서초대로 456 - 9억 8천만원 - 빌라", 
        "송파구 잠실동 올림픽로 789 - 18억원 - 단독주택",
        "마포구 홍대입구역 와우산로 321 - 6억 5천만원 - 오피스텔",
        "중구 명동 명동길 654 - 35억원 - 상가",
        "용산구 이태원동 이태원로 100 - 15억 2천만원 - 아파트"
    };
    
    int row = 0, col = 0;
    const int maxCols = 3;
    
    for (const QString &property : properties) {
        QStringList parts = property.split(" - ");
        QString address = parts[0];
        QString price = parts[1];
        QString type = parts[2];
        
        QFrame *card = new QFrame();
        card->setStyleSheet(
            "QFrame {"
            " background-color: white;"
            " border: 2px solid #e2e8f0;"
            " border-radius: 12px;"
            " padding: 20px;"
            " margin: 5px;"
            "}"
            "QFrame:hover {"
            " border-color: #4299e1;"
            " border: 2px solid #4299e1;"
            "}"
        );
        card->setFixedSize(350, 200);
        card->setCursor(Qt::PointingHandCursor);
        
        QVBoxLayout *cardLayout = new QVBoxLayout(card);
        
        QLabel *typeLabel = new QLabel(type);
        typeLabel->setStyleSheet("font-size: 12px; color: #4299e1; font-weight: bold; background-color: #ebf8ff; padding: 4px 8px; border-radius: 4px;");
        typeLabel->setAlignment(Qt::AlignLeft);
        cardLayout->addWidget(typeLabel);
        
        QLabel *priceLabel = new QLabel(price);
        priceLabel->setStyleSheet("font-size: 20px; font-weight: bold; color: #e53e3e; margin: 8px 0;");
        cardLayout->addWidget(priceLabel);
        
        QLabel *addressLabel = new QLabel(address);
        addressLabel->setStyleSheet("font-size: 14px; color: #4a5568; margin-bottom: 15px;");
        addressLabel->setWordWrap(true);
        cardLayout->addWidget(addressLabel);
        
        QHBoxLayout *buttonLayout = new QHBoxLayout();
        
        QPushButton *detailsBtn = new QPushButton("상세보기");
        detailsBtn->setStyleSheet("QPushButton { background-color: #4299e1; color: white; border: none; border-radius: 6px; padding: 8px 16px; font-size: 12px; font-weight: bold; } QPushButton:hover { background-color: #3182ce; }");
        connect(detailsBtn, &QPushButton::clicked, this, &NewTestMainWindow::onDetailsClicked);
        buttonLayout->addWidget(detailsBtn);
        
        QPushButton *mapBtn = new QPushButton("🗺️ 지도");
        mapBtn->setStyleSheet("QPushButton { background-color: #ed8936; color: white; border: none; border-radius: 6px; padding: 8px 16px; font-size: 12px; font-weight: bold; } QPushButton:hover { background-color: #dd6b20; }");
        connect(mapBtn, &QPushButton::clicked, this, &NewTestMainWindow::onMapClicked);
        buttonLayout->addWidget(mapBtn);
        
        cardLayout->addLayout(buttonLayout);
        
        cardsLayout->addWidget(card, row, col);
        col++;
        if (col >= maxCols) {
            col = 0;
            row++;
        }
    }
    
    scrollArea->setWidget(cardsWidget);
    listLayout->addWidget(scrollArea);
    searchLayout->addWidget(listFrame);

    m_stackedWidget->addWidget(m_searchTab);
}

void NewTestMainWindow::setupMapTab()
{
    m_mapTab = new QWidget();
    QVBoxLayout *mapLayout = new QVBoxLayout(m_mapTab);
    mapLayout->setContentsMargins(0, 0, 0, 0);

    // 지도 헤더 (더 컴팩트하게)
    QFrame *mapHeader = new QFrame();
    mapHeader->setStyleSheet("background-color: white; padding: 15px; border-bottom: 1px solid #e2e8f0;");
    mapHeader->setFixedHeight(60);
    QHBoxLayout *headerLayout = new QHBoxLayout(mapHeader);

    QLabel *titleLabel = new QLabel("부동산 지도");
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: #2d3748;");
    headerLayout->addWidget(titleLabel);

    headerLayout->addStretch();

    QLabel *subtitleLabel = new QLabel("지도에서 부동산 위치를 확인하세요");
    subtitleLabel->setStyleSheet("font-size: 14px; color: #718096;");
    headerLayout->addWidget(subtitleLabel);

    mapLayout->addWidget(mapHeader);

    // 지도 위젯 (전체화면 크기)
    m_webView = new QWebEngineView();
    m_webView->setMinimumSize(1400, 800);
    
    QString mapHTML = "<!DOCTYPE html><html><head><meta charset='utf-8'><title>부동산 지도</title><link rel='stylesheet' href='https://unpkg.com/leaflet@1.9.4/dist/leaflet.css' /><script src='https://unpkg.com/leaflet@1.9.4/dist/leaflet.js'></script><style>body{margin:0;padding:0}#map{height:100vh;width:100%}.map-controls{position:absolute;top:10px;right:10px;z-index:1000;background-color:white;padding:10px;border-radius:5px;box-shadow:0 2px 4px rgba(0,0,0,0.1)}.control-btn{background-color:#4299e1;color:white;border:none;padding:8px 12px;border-radius:4px;cursor:pointer;font-size:12px;font-weight:bold;margin:2px}.control-btn:hover{background-color:#3182ce}</style></head><body><div id='map'></div><div class='map-controls'><button class='control-btn' onclick='fitBounds()'>전체 보기</button><button class='control-btn' onclick='toggleMarkers()'>마커 토글</button></div><script>let map=L.map('map').setView([37.5665,126.9780],13);let markers=[];L.tileLayer('https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png',{attribution:'© OpenStreetMap contributors'}).addTo(map);const properties=[{lat:37.5665,lng:126.9780,name:'강남구 역삼동',price:'12억 5천만원',type:'아파트'},{lat:37.4947,lng:127.0276,name:'서초구 서초동',price:'9억 8천만원',type:'빌라'},{lat:37.5133,lng:127.1028,name:'송파구 잠실동',price:'18억원',type:'단독주택'},{lat:37.5563,lng:126.9226,name:'마포구 홍대입구역',price:'6억 5천만원',type:'오피스텔'},{lat:37.5636,lng:126.9826,name:'중구 명동',price:'35억원',type:'상가'},{lat:37.5347,lng:126.9944,name:'용산구 이태원동',price:'15억 2천만원',type:'아파트'}];properties.forEach(property=>{const marker=L.marker([property.lat,property.lng]).addTo(map).bindPopup('<div style=\"min-width:200px;\"><h3>'+property.name+'</h3><p><strong>'+property.price+'</strong></p><p>'+property.type+'</p></div>');markers.push(marker)});function fitBounds(){if(markers.length>0){const group=new L.featureGroup(markers);map.fitBounds(group.getBounds().pad(0.1))}}function toggleMarkers(){markers.forEach(marker=>{if(map.hasLayer(marker)){map.removeLayer(marker)}else{map.addLayer(marker)}})})</script></body></html>";
    
    m_webView->setHtml(mapHTML);
    mapLayout->addWidget(m_webView);

    m_stackedWidget->addWidget(m_mapTab);
}

void NewTestMainWindow::setupFavoritesTab()
{
    m_favoritesTab = new QWidget();
    QVBoxLayout *favoritesLayout = new QVBoxLayout(m_favoritesTab);
    favoritesLayout->setContentsMargins(20, 20, 20, 20);

    QFrame *favoritesFrame = new QFrame();
    favoritesFrame->setStyleSheet("background-color: white; border-radius: 12px; padding: 40px; border: 1px solid #e2e8f0;");
    QVBoxLayout *frameLayout = new QVBoxLayout(favoritesFrame);

    QLabel *titleLabel = new QLabel("❤️ 즐겨찾기");
    titleLabel->setStyleSheet("font-size: 32px; font-weight: bold; color: #2d3748; margin-bottom: 20px;");
    frameLayout->addWidget(titleLabel);

    QLabel *contentLabel = new QLabel("즐겨찾기한 부동산이 없습니다.\n\n목록에서 ♡ 버튼을 클릭하여 관심 부동산을 추가하세요.");
    contentLabel->setStyleSheet("font-size: 18px; color: #718096; text-align: center; padding: 40px;");
    contentLabel->setAlignment(Qt::AlignCenter);
    frameLayout->addWidget(contentLabel);

    favoritesLayout->addWidget(favoritesFrame);
    m_stackedWidget->addWidget(m_favoritesTab);
}

void NewTestMainWindow::setupSettingsTab()
{
    m_settingsTab = new QWidget();
    QVBoxLayout *settingsLayout = new QVBoxLayout(m_settingsTab);
    settingsLayout->setContentsMargins(20, 20, 20, 20);

    QFrame *settingsFrame = new QFrame();
    settingsFrame->setStyleSheet("background-color: white; border-radius: 12px; padding: 40px; border: 1px solid #e2e8f0;");
    QVBoxLayout *frameLayout = new QVBoxLayout(settingsFrame);

    QLabel *titleLabel = new QLabel("⚙️ 설정");
    titleLabel->setStyleSheet("font-size: 32px; font-weight: bold; color: #2d3748; margin-bottom: 30px;");
    frameLayout->addWidget(titleLabel);

    // 화면 설정
    QGroupBox *displayGroup = new QGroupBox("화면 설정");
    displayGroup->setStyleSheet("QGroupBox { font-weight: bold; font-size: 20px; color: #2d3748; margin-top: 20px; } QGroupBox::title { padding: 0 15px; }");
    QVBoxLayout *displayLayout = new QVBoxLayout(displayGroup);

    QCheckBox *largeTextCheck = new QCheckBox("큰 글씨 사용");
    largeTextCheck->setStyleSheet("font-size: 16px; padding: 10px;");
    displayLayout->addWidget(largeTextCheck);

    QCheckBox *darkModeCheck = new QCheckBox("다크 모드");
    darkModeCheck->setStyleSheet("font-size: 16px; padding: 10px;");
    displayLayout->addWidget(darkModeCheck);

    frameLayout->addWidget(displayGroup);
    frameLayout->addStretch();

    settingsLayout->addWidget(settingsFrame);
    m_stackedWidget->addWidget(m_settingsTab);
}

void NewTestMainWindow::onDetailsClicked()
{
    QMessageBox::information(this, "상세보기", "부동산 상세 정보를 표시합니다.\n\n이 기능은 실제 애플리케이션에서 구현됩니다.");
}

void NewTestMainWindow::onMapClicked()
{
    m_stackedWidget->setCurrentIndex(1);
    QMessageBox::information(this, "지도보기", "지도 탭으로 전환되었습니다.\n\n실제 위치에서 부동산을 확인할 수 있습니다.");
}

void NewTestMainWindow::onTabChanged(int index)
{
    qDebug() << "탭 변경:" << index;
}

void NewTestMainWindow::onSearchClicked()
{
    QMessageBox::information(this, "검색", "검색 기능이 실행되었습니다.\n\n실제 애플리케이션에서는 데이터베이스에서 검색 결과를 가져옵니다.");
}

void NewTestMainWindow::onFilterClicked()
{
    QMessageBox::information(this, "필터", "필터가 적용되었습니다.\n\n선택한 조건에 맞는 부동산만 표시됩니다.");
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    NewTestMainWindow window;
    window.show();
    
    return app.exec();
}

#include "new_test_app.moc"