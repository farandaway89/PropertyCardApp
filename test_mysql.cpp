#include <QApplication>
#include <QSqlDatabase>
#include <QSqlError>
#include <QDebug>
#include <QSqlQuery>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    qDebug() << "=== MySQL 연결 테스트 시작 ===";
    
    // 사용 가능한 드라이버 확인
    qDebug() << "사용 가능한 드라이버:" << QSqlDatabase::drivers();
    
    // MySQL 드라이버 확인
    if (!QSqlDatabase::isDriverAvailable("QMYSQL")) {
        qDebug() << "❌ MySQL 드라이버를 사용할 수 없습니다.";
        return 1;
    }
    qDebug() << "✅ MySQL 드라이버 사용 가능";
    
    // 데이터베이스 연결
    QSqlDatabase db = QSqlDatabase::addDatabase("QMYSQL", "test_connection");
    db.setHostName("localhost");
    db.setDatabaseName("property_db");
    db.setUserName("root");
    db.setPassword("1234");
    db.setPort(3306);
    
    qDebug() << "연결 설정:";
    qDebug() << "  Host:" << db.hostName();
    qDebug() << "  Database:" << db.databaseName();
    qDebug() << "  User:" << db.userName();
    qDebug() << "  Port:" << db.port();
    
    if (!db.open()) {
        qDebug() << "❌ 데이터베이스 연결 실패:";
        qDebug() << "  Error:" << db.lastError().text();
        qDebug() << "  Error Type:" << db.lastError().type();
        qDebug() << "  Error Number:" << db.lastError().number();
        return 1;
    }
    
    qDebug() << "✅ 데이터베이스 연결 성공!";
    
    // 간단한 쿼리 테스트
    QSqlQuery query(db);
    if (query.exec("SELECT COUNT(*) FROM properties")) {
        if (query.next()) {
            qDebug() << "✅ 쿼리 테스트 성공. properties 테이블 레코드 수:" << query.value(0).toInt();
        }
    } else {
        qDebug() << "❌ 쿼리 테스트 실패:" << query.lastError().text();
    }
    
    db.close();
    qDebug() << "=== MySQL 연결 테스트 완료 ===";
    
    return 0;
}