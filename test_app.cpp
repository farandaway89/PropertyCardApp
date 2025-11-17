#include "test_app.h"

TestMainWindow::TestMainWindow(QWidget *parent) : QWidget(parent)
{
    setupUI();
}

void TestMainWindow::setupUI()
{
    setWindowTitle("스마트 부동산 검색 - 테스트 버전");
    setMinimumSize(1400, 900);
    resize(1600, 1000);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(10, 10, 10, 10);

    // 헤더 영역
    QFrame *headerFrame = new QFrame();
    headerFrame->setStyleSheet("background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #667eea, stop:1 #764ba2); padding: 15px; color: white; border-radius: 8px;");
    headerFrame->setFixedHeight(80);
    QHBoxLayout *headerLayout = new QHBoxLayout(headerFrame);
    headerLayout->setContentsMargins(20, 10, 20, 10);
    
    QLabel *titleLabel = new QLabel("🏠 스마트 부동산 검색");
    titleLabel->setStyleSheet("font-size: 28px; font-weight: bold; color: white;");
    headerLayout->addWidget(titleLabel);
    headerLayout->addStretch();
    
    QLabel *subtitleLabel = new QLabel("최신 AI 기술로 찾는 완벽한 집");
    subtitleLabel->setStyleSheet("font-size: 14px; color: rgba(255,255,255,0.9);");
    headerLayout->addWidget(subtitleLabel);
    
    mainLayout->addWidget(headerFrame);

    // 검색 영역
    QGroupBox *searchGroup = new QGroupBox("🔍 스마트 부동산검색");
    searchGroup->setStyleSheet("QGroupBox { font-weight: bold; font-size: 18px; color: #2d3748; margin-top: 15px; } QGroupBox::title { padding: 0 15px; font-size: 18px; }");
    searchGroup->setFixedHeight(120);
    QHBoxLayout *searchLayout = new QHBoxLayout(searchGroup);
    searchLayout->setContentsMargins(15, 15, 15, 15);
    
    QLabel *searchLabel = new QLabel("검색:");
    searchLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #2d3748;");
    searchLayout->addWidget(searchLabel);
    
    QLineEdit *searchEdit = new QLineEdit();
    searchEdit->setPlaceholderText("주소, 설명으로 검색...");
    searchEdit->setStyleSheet("QLineEdit { padding: 12px; border: 2px solid #e2e8f0; border-radius: 6px; font-size: 16px; } QLineEdit:focus { border-color: #4299e1; }");
    searchEdit->setFixedHeight(45);
    
    searchLayout->addWidget(searchEdit);
    
    mainLayout->addWidget(searchGroup);

    // 필터 영역
    QGroupBox *filterGroup = new QGroupBox("⚙️ 필터");
    filterGroup->setStyleSheet("QGroupBox { font-weight: bold; font-size: 18px; color: #2d3748; margin-top: 15px; } QGroupBox::title { padding: 0 15px; font-size: 18px; }");
    filterGroup->setFixedHeight(400);
    QGridLayout *filterLayout = new QGridLayout(filterGroup);
    filterLayout->setContentsMargins(15, 20, 15, 15);
    filterLayout->setSpacing(12);

    // 가격 범위
    QLabel *priceLabel = new QLabel("가격:");
    priceLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #2d3748;");
    filterLayout->addWidget(priceLabel, 0, 0);
    
    QSpinBox *minPriceSpin = new QSpinBox();
    minPriceSpin->setRange(0, 10000000);
    minPriceSpin->setSuffix("원");
    minPriceSpin->setValue(0);
    minPriceSpin->setStyleSheet("QSpinBox { padding: 8px; font-size: 14px; border: 1px solid #e2e8f0; border-radius: 4px; }");
    minPriceSpin->setFixedHeight(40);
    filterLayout->addWidget(minPriceSpin, 0, 1);
    
    QLabel *tildeLabel = new QLabel("~");
    tildeLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #4a5568;");
    tildeLabel->setAlignment(Qt::AlignCenter);
    filterLayout->addWidget(tildeLabel, 0, 2);
    
    QSpinBox *maxPriceSpin = new QSpinBox();
    maxPriceSpin->setRange(0, 10000000);
    maxPriceSpin->setSuffix("원");
    maxPriceSpin->setValue(10000000);
    maxPriceSpin->setStyleSheet("QSpinBox { padding: 8px; font-size: 14px; border: 1px solid #e2e8f0; border-radius: 4px; }");
    maxPriceSpin->setFixedHeight(40);
    filterLayout->addWidget(maxPriceSpin, 0, 3);

    // 침실/욕실
    QLabel *bedsLabel = new QLabel("침실:");
    bedsLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #2d3748;");
    filterLayout->addWidget(bedsLabel, 1, 0);
    
    QSpinBox *minBedsSpin = new QSpinBox();
    minBedsSpin->setRange(0, 10);
    minBedsSpin->setValue(0);
    minBedsSpin->setStyleSheet("QSpinBox { padding: 8px; font-size: 14px; border: 1px solid #e2e8f0; border-radius: 4px; }");
    minBedsSpin->setFixedHeight(40);
    filterLayout->addWidget(minBedsSpin, 1, 1);
    
    QSpinBox *maxBedsSpin = new QSpinBox();
    maxBedsSpin->setRange(0, 10);
    maxBedsSpin->setValue(10);
    maxBedsSpin->setStyleSheet("QSpinBox { padding: 8px; font-size: 14px; border: 1px solid #e2e8f0; border-radius: 4px; }");
    maxBedsSpin->setFixedHeight(40);
    filterLayout->addWidget(maxBedsSpin, 1, 2);
    
    QLabel *bathsLabel = new QLabel("욕실:");
    bathsLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #2d3748;");
    filterLayout->addWidget(bathsLabel, 1, 3);
    
    QSpinBox *minBathsSpin = new QSpinBox();
    minBathsSpin->setRange(0, 10);
    minBathsSpin->setValue(0);
    minBathsSpin->setStyleSheet("QSpinBox { padding: 8px; font-size: 14px; border: 1px solid #e2e8f0; border-radius: 4px; }");
    minBathsSpin->setFixedHeight(40);
    filterLayout->addWidget(minBathsSpin, 1, 4);
    
    QSpinBox *maxBathsSpin = new QSpinBox();
    maxBathsSpin->setRange(0, 10);
    maxBathsSpin->setValue(10);
    maxBathsSpin->setStyleSheet("QSpinBox { padding: 8px; font-size: 14px; border: 1px solid #e2e8f0; border-radius: 4px; }");
    maxBathsSpin->setFixedHeight(40);
    filterLayout->addWidget(maxBathsSpin, 1, 5);

    // 타입/상태
    QLabel *typeLabel = new QLabel("타입:");
    typeLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #2d3748;");
    filterLayout->addWidget(typeLabel, 2, 0);
    
    QComboBox *typeCombo = new QComboBox();
    typeCombo->addItems(QStringList() << "전체" << "아파트" << "빌라" << "단독주택" << "오피스텔" << "상가");
    typeCombo->setStyleSheet("QComboBox { padding: 8px; font-size: 14px; border: 1px solid #e2e8f0; border-radius: 4px; }");
    typeCombo->setFixedHeight(40);
    filterLayout->addWidget(typeCombo, 2, 1);
    
    QLabel *statusLabel = new QLabel("상태:");
    statusLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #2d3748;");
    filterLayout->addWidget(statusLabel, 2, 2);
    
    QComboBox *statusCombo = new QComboBox();
    statusCombo->addItems(QStringList() << "전체" << "매매" << "임대" << "계약완료" << "예약중");
    statusCombo->setStyleSheet("QComboBox { padding: 8px; font-size: 14px; border: 1px solid #e2e8f0; border-radius: 4px; }");
    statusCombo->setFixedHeight(40);
    filterLayout->addWidget(statusCombo, 2, 3);

    // 신뢰도/정렬
    QLabel *trustLabel = new QLabel("신뢰도:");
    trustLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #2d3748;");
    filterLayout->addWidget(trustLabel, 3, 0);
    
    QSlider *trustSlider = new QSlider(Qt::Horizontal);
    trustSlider->setRange(0, 100);
    trustSlider->setValue(0);
    trustSlider->setFixedHeight(30);
    trustSlider->setStyleSheet("QSlider::groove:horizontal { border: 1px solid #e2e8f0; height: 6px; background: #e2e8f0; border-radius: 3px; } QSlider::handle:horizontal { background: #4299e1; border: 1px solid #4299e1; width: 18px; margin: -6px 0; border-radius: 9px; }");
    filterLayout->addWidget(trustSlider, 3, 1, 1, 2);
    
    QLabel *trustValueLabel = new QLabel("0%");
    trustValueLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #4299e1;");
    filterLayout->addWidget(trustValueLabel, 3, 3);
    
    QLabel *sortLabel = new QLabel("정렬:");
    sortLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #2d3748;");
    filterLayout->addWidget(sortLabel, 3, 4);
    
    QComboBox *sortCombo = new QComboBox();
    sortCombo->addItems(QStringList() << "가격 낮은순" << "가격 높은순" << "최신순" << "신뢰도 높은순");
    sortCombo->setStyleSheet("QComboBox { padding: 8px; font-size: 14px; border: 1px solid #e2e8f0; border-radius: 4px; }");
    sortCombo->setFixedHeight(40);
    filterLayout->addWidget(sortCombo, 3, 5);

    mainLayout->addWidget(filterGroup);

    // 탭 위젯
    m_tabWidget = new QTabWidget();
    m_tabWidget->setStyleSheet("QTabWidget::pane { border: 1px solid #e2e8f0; background-color: white; } QTabBar::tab { padding: 12px 24px; font-weight: bold; background-color: #f7fafc; border: 1px solid #e2e8f0; font-size: 14px; } QTabBar::tab:selected { background-color: white; border-bottom: 3px solid #4299e1; color: #4299e1; } QTabBar::tab:hover { background-color: #edf2f7; }");
    connect(m_tabWidget, QOverload<int>::of(&QTabWidget::currentChanged), this, &TestMainWindow::onTabChanged);
    
    // 목록 보기 탭
    QWidget *listTab = new QWidget();
    QVBoxLayout *listTabLayout = new QVBoxLayout(listTab);
    listTabLayout->setContentsMargins(0, 0, 0, 0);
    
    // 목록 보기 헤더
    QFrame *listHeader = new QFrame();
    listHeader->setStyleSheet("background-color: #f8fafc; border-bottom: 1px solid #e2e8f0; padding: 10px;");
    listHeader->setMaximumHeight(50);
    QHBoxLayout *listHeaderLayout = new QHBoxLayout(listHeader);
    
    QLabel *listTitle = new QLabel("🏠 부동산 목록");
    listTitle->setStyleSheet("font-size: 18px; font-weight: bold; color: #2d3748;");
    listHeaderLayout->addWidget(listTitle);
    
    QLabel *listSubtitle = new QLabel("총 8개의 부동산이 검색되었습니다");
    listSubtitle->setStyleSheet("font-size: 14px; color: #718096;");
    listHeaderLayout->addStretch();
    listHeaderLayout->addWidget(listSubtitle);
    
    listTabLayout->addWidget(listHeader);
    
    // 스크롤 영역
    QScrollArea *scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setStyleSheet("QScrollArea { border: none; background-color: #f7fafc; }");
    
    QWidget *cardsWidget = new QWidget();
    cardsWidget->setStyleSheet("background-color: #f7fafc;");
    QGridLayout *cardsLayout = new QGridLayout(cardsWidget);
    cardsLayout->setSpacing(20);
    cardsLayout->setContentsMargins(20, 20, 20, 20);
    
    // 샘플 부동산 카드들
    QStringList properties = {
        "강남구 역삼동 테헤란로 123 - 12억 5천만원",
        "서초구 서초동 서초대로 456 - 9억 8천만원", 
        "송파구 잠실동 올림픽로 789 - 18억원",
        "마포구 홍대입구역 와우산로 321 - 6억 5천만원",
        "중구 명동 명동길 654 - 35억원",
        "용산구 이태원동 이태원로 100 - 15억 2천만원",
        "종로구 청계천 청계천로 200 - 22억원",
        "영등포구 여의도 여의대로 300 - 8억 5천만원"
    };
    
    int row = 0, col = 0;
    const int maxCols = 3;
    
    for (const QString &property : properties) {
        QFrame *card = new QFrame();
        card->setStyleSheet(
            "QFrame {"
            " background-color: white;"
            " border: 1px solid #e2e8f0;"
            " border-radius: 12px;"
            " padding: 20px;"
            " margin: 10px;"
            "}"
            "QFrame:hover {"
            " transform: translateY(-5px);"
            " border: 2px solid #4299e1;"
            "}"
        );
        card->setFixedSize(350, 200);
        card->setCursor(Qt::PointingHandCursor);
        
        QVBoxLayout *cardLayout = new QVBoxLayout(card);
        
        QLabel *priceLabel = new QLabel(property.split(" - ")[1]);
        priceLabel->setStyleSheet("font-size: 20px; font-weight: bold; color: #e53e3e; margin-bottom: 8px;");
        cardLayout->addWidget(priceLabel);
        
        QLabel *addressLabel = new QLabel(property.split(" - ")[0]);
        addressLabel->setStyleSheet("font-size: 14px; color: #718096; margin-bottom: 8px;");
        addressLabel->setWordWrap(true);
        cardLayout->addWidget(addressLabel);
        
        QHBoxLayout *buttonLayout = new QHBoxLayout();
        
        QPushButton *detailsBtn = new QPushButton("상세보기");
        detailsBtn->setStyleSheet("QPushButton { background-color: #4299e1; color: white; border: none; border-radius: 6px; padding: 8px 16px; font-weight: bold; } QPushButton:hover { background-color: #3182ce; }");
        connect(detailsBtn, &QPushButton::clicked, this, &TestMainWindow::onDetailsClicked);
        buttonLayout->addWidget(detailsBtn);
        
        QPushButton *mapBtn = new QPushButton("🗺️ 지도보기");
        mapBtn->setStyleSheet("QPushButton { background-color: #ed8936; color: white; border: none; border-radius: 6px; padding: 8px 16px; font-weight: bold; } QPushButton:hover { background-color: #dd6b20; }");
        connect(mapBtn, &QPushButton::clicked, this, &TestMainWindow::onMapClicked);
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
    listTabLayout->addWidget(scrollArea);
    
    m_tabWidget->addTab(listTab, "🏠 목록 보기");
    
    // 지도 보기 탭
    QWidget *mapTab = new QWidget();
    QVBoxLayout *mapTabLayout = new QVBoxLayout(mapTab);
    mapTabLayout->setContentsMargins(0, 0, 0, 0);
    
    // 지도 보기 헤더
    QFrame *mapHeader = new QFrame();
    mapHeader->setStyleSheet("background-color: #f8fafc; border-bottom: 1px solid #e2e8f0; padding: 10px;");
    mapHeader->setMaximumHeight(50);
    QHBoxLayout *mapHeaderLayout = new QHBoxLayout(mapHeader);
    
    QLabel *mapTitle = new QLabel("🗺️ 지도 보기");
    mapTitle->setStyleSheet("font-size: 18px; font-weight: bold; color: #2d3748;");
    mapHeaderLayout->addWidget(mapTitle);
    
    QLabel *mapSubtitle = new QLabel("지도에서 부동산 위치를 확인하세요");
    mapSubtitle->setStyleSheet("font-size: 14px; color: #718096;");
    mapHeaderLayout->addStretch();
    mapHeaderLayout->addWidget(mapSubtitle);
    
    mapTabLayout->addWidget(mapHeader);
    
    // 지도 위젯 (간단한 HTML 지도)
    QWebEngineView *webView = new QWebEngineView();
    webView->setMinimumSize(1000, 700);
    
    QString mapHTML = R"(
<!DOCTYPE html>
<html>
<head>
    <meta charset="utf-8">
    <title>부동산 지도</title>
    <link rel="stylesheet" href="https://unpkg.com/leaflet@1.9.4/dist/leaflet.css" />
    <script src="https://unpkg.com/leaflet@1.9.4/dist/leaflet.js"></script>
    <style>
        body { margin: 0; padding: 0; }
        #map { height: 100vh; width: 100%; }
    </style>
</head>
<body>
    <div id="map"></div>
    <script>
        let map = L.map('map').setView([37.5665, 126.9780], 13);
        
        L.tileLayer('https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png', {
            attribution: '© OpenStreetMap contributors'
        }).addTo(map);
        
        // 서울 지역 부동산 마커들
        const properties = [
            {lat: 37.5665, lng: 126.9780, name: "강남구 역삼동", price: "12억 5천만원"},
            {lat: 37.4947, lng: 127.0276, name: "서초구 서초동", price: "9억 8천만원"},
            {lat: 37.5133, lng: 127.1028, name: "송파구 잠실동", price: "18억원"},
            {lat: 37.5563, lng: 126.9226, name: "마포구 홍대입구역", price: "6억 5천만원"},
            {lat: 37.5636, lng: 126.9826, name: "중구 명동", price: "35억원"},
            {lat: 37.5347, lng: 126.9944, name: "용산구 이태원동", price: "15억 2천만원"},
            {lat: 37.5663, lng: 126.9780, name: "종로구 청계천", price: "22억원"},
            {lat: 37.5219, lng: 126.9242, name: "영등포구 여의도", price: "8억 5천만원"}
        ];
        
        properties.forEach(property => {
            L.marker([property.lat, property.lng])
                .addTo(map)
                .bindPopup(`<b>${property.name}</b><br>${property.price}`);
        });
    </script>
</body>
</html>
    )";
    
    webView->setHtml(mapHTML);
    mapTabLayout->addWidget(webView);
    
    m_tabWidget->addTab(mapTab, "🗺️ 지도 보기");
    
    // 즐겨찾기 탭 추가
    QWidget *favoritesTab = new QWidget();
    QVBoxLayout *favoritesTabLayout = new QVBoxLayout(favoritesTab);
    favoritesTabLayout->setContentsMargins(0, 0, 0, 0);
    
    QFrame *favoritesHeader = new QFrame();
    favoritesHeader->setStyleSheet("background-color: #f8fafc; border-bottom: 1px solid #e2e8f0; padding: 10px;");
    favoritesHeader->setMaximumHeight(50);
    QHBoxLayout *favoritesHeaderLayout = new QHBoxLayout(favoritesHeader);
    
    QLabel *favoritesTitle = new QLabel("❤️ 즐겨찾기");
    favoritesTitle->setStyleSheet("font-size: 18px; font-weight: bold; color: #2d3748;");
    favoritesHeaderLayout->addWidget(favoritesTitle);
    
    QLabel *favoritesSubtitle = new QLabel("관심 부동산 목록");
    favoritesSubtitle->setStyleSheet("font-size: 14px; color: #718096;");
    favoritesHeaderLayout->addStretch();
    favoritesHeaderLayout->addWidget(favoritesSubtitle);
    
    favoritesTabLayout->addWidget(favoritesHeader);
    
    QLabel *favoritesContent = new QLabel("즐겨찾기한 부동산이 없습니다.\n목록에서 ♡ 버튼을 클릭하여 추가하세요.");
    favoritesContent->setStyleSheet("font-size: 16px; color: #a0aec0; text-align: center; padding: 50px;");
    favoritesContent->setAlignment(Qt::AlignCenter);
    favoritesTabLayout->addWidget(favoritesContent);
    
    m_tabWidget->addTab(favoritesTab, "❤️ 즐겨찾기");
    
    // 설정 탭 추가
    QWidget *settingsTab = new QWidget();
    QVBoxLayout *settingsTabLayout = new QVBoxLayout(settingsTab);
    settingsTabLayout->setContentsMargins(20, 20, 20, 20);
    
    QLabel *settingsTitle = new QLabel("⚙️ 설정");
    settingsTitle->setStyleSheet("font-size: 24px; font-weight: bold; color: #2d3748; margin-bottom: 20px;");
    settingsTabLayout->addWidget(settingsTitle);
    
    QGroupBox *displayGroup = new QGroupBox("화면 설정");
    displayGroup->setStyleSheet("QGroupBox { font-weight: bold; font-size: 16px; color: #2d3748; margin-top: 10px; } QGroupBox::title { padding: 0 10px; font-size: 16px; }");
    QVBoxLayout *displayLayout = new QVBoxLayout(displayGroup);
    
    QCheckBox *largeTextCheck = new QCheckBox("큰 글씨 사용");
    largeTextCheck->setStyleSheet("font-size: 14px; padding: 5px;");
    displayLayout->addWidget(largeTextCheck);
    
    QCheckBox *darkModeCheck = new QCheckBox("다크 모드");
    darkModeCheck->setStyleSheet("font-size: 14px; padding: 5px;");
    displayLayout->addWidget(darkModeCheck);
    
    settingsTabLayout->addWidget(displayGroup);
    settingsTabLayout->addStretch();
    
    m_tabWidget->addTab(settingsTab, "⚙️ 설정");
    
    mainLayout->addWidget(m_tabWidget);
}

void TestMainWindow::onDetailsClicked()
{
    QMessageBox::information(this, "상세보기", "부동산 상세 정보를 표시합니다.\n\n이 기능은 실제 애플리케이션에서 구현됩니다.");
}

void TestMainWindow::onMapClicked()
{
    // 지도 탭으로 전환
    m_tabWidget->setCurrentIndex(1);
    QMessageBox::information(this, "지도보기", "지도 탭으로 전환되었습니다.\n\n실제 위치에서 부동산을 확인할 수 있습니다.");
}

void TestMainWindow::onTabChanged(int index)
{
    if (index == 0) {
        // 목록 보기 탭
        qDebug() << "목록 보기 탭으로 전환";
    } else if (index == 1) {
        // 지도 보기 탭
        qDebug() << "지도 보기 탭으로 전환";
    }
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    TestMainWindow window;
    window.show();
    
    return app.exec();
}

#include "test_app.moc"