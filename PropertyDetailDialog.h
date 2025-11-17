#ifndef PROPERTYDETAILDIALOG_H
#define PROPERTYDETAILDIALOG_H

#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QScrollArea>
#include <QFrame>
#include <QTextEdit>
#include <QGroupBox>
#include <QGridLayout>
#include "ModernPropertyCard.h"

class PropertyDetailDialog : public QDialog
{
    Q_OBJECT

public:
    explicit PropertyDetailDialog(const Property& property, QWidget *parent = nullptr);

private:
    void setupUI();
    void setupPropertyInfo();
    void setupAmenities();
    void setupLocationInfo();
    
    Property m_property;
    
    // UI 요소들
    QLabel *m_imageLabel;
    QLabel *m_titleLabel;
    QLabel *m_priceLabel;
    QLabel *m_addressLabel;
    QTextEdit *m_descriptionEdit;
    QGroupBox *m_basicInfoGroup;
    QGroupBox *m_amenitiesGroup;
    QGroupBox *m_locationGroup;
    QPushButton *m_closeButton;
    QPushButton *m_mapButton;
    QPushButton *m_favoriteButton;
};

#endif // PROPERTYDETAILDIALOG_H