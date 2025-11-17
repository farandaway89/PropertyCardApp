# Qt 모듈 설정
QT += core widgets sql network webenginewidgets

# C++ 표준 설정
CONFIG += c++17

# 컴파일러 최적화
CONFIG += release

# 애플리케이션 정보
TARGET = ModernPropertyApp
TEMPLATE = app

# 소스 파일들
SOURCES += main.cpp \
           final_app.cpp \
           ModernPropertyCard.cpp \
           DatabaseManager.cpp \
           MortgageCalculator.cpp \
           OpenStreetMapWidget.cpp \
           PropertyDetailDialog.cpp

# 헤더 파일들
HEADERS += final_app.h \
           ModernPropertyCard.h \
           DatabaseManager.h \
           MortgageCalculator.h \
           OpenStreetMapWidget.h \
           PropertyDetailDialog.h

# Windows 전용 설정
win32 {
    LIBS += -L"C:/Program Files/MySQL/MySQL Server 8.0/lib" -lmysql
    INCLUDEPATH += "C:/Program Files/MySQL/MySQL Server 8.0/include"
}

# Linux/Unix 전용 설정
unix:!macx {
    CONFIG += link_pkgconfig
    PKGCONFIG += mysqlclient
}

# macOS 전용 설정
macx {
    LIBS += -L/usr/local/mysql/lib -lmysqlclient
    INCLUDEPATH += /usr/local/mysql/include
}

