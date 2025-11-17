#include <QApplication>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <iostream>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    // MySQL 드라이버 확인
    if (!QSqlDatabase::isDriverAvailable("QMYSQL")) {
        qDebug() << "MySQL driver not available";
        return 1;
    }
    
    // 데이터베이스 연결
    QSqlDatabase db = QSqlDatabase::addDatabase("QMYSQL");
    db.setHostName("localhost");
    db.setDatabaseName("property_db");
    db.setUserName("root");
    db.setPassword("1234");
    
    if (!db.open()) {
        qDebug() << "Database connection failed:" << db.lastError().text();
        return 1;
    }
    
    qDebug() << "Database connected successfully";
    
    // 데이터 조회
    QSqlQuery query(db);
    if (query.exec("SELECT COUNT(*) FROM properties")) {
        if (query.next()) {
            int count = query.value(0).toInt();
            qDebug() << "Total properties in database:" << count;
        }
    } else {
        qDebug() << "Query failed:" << query.lastError().text();
    }
    
    // 샘플 데이터 조회
    if (query.exec("SELECT address, price, property_type FROM properties LIMIT 5")) {
        while (query.next()) {
            QString address = query.value(0).toString();
            double price = query.value(1).toDouble();
            QString type = query.value(2).toString();
            qDebug() << address << "-" << price << "-" << type;
        }
    }
    
    db.close();
    return 0;
}