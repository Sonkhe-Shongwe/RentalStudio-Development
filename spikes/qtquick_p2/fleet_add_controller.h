#pragma once
#include <QObject>
#include <QString>
#include <functional>
#include "src/application/rental_admin_commands.h"
class RentalSystem;
class ApplicationRepository;
class FleetPhotoStore;
class FleetAddController final : public QObject {
 Q_OBJECT
 Q_PROPERTY(QString lastMessage READ lastMessage NOTIFY messageChanged)
 Q_PROPERTY(bool canAdd READ canAdd CONSTANT)
public:
 FleetAddController(RentalSystem &system,bool disposable,std::function<void(const QString &)> afterCommit,QObject *parent=nullptr);
 FleetAddController(ApplicationRepository &repository,bool enabled,std::function<void(const QString &)> afterCommit,QObject *parent=nullptr);
 Q_PROPERTY(bool persistentWorkspace READ persistentWorkspace CONSTANT)
 bool persistentWorkspace() const { return m_sqlMode; }
 void setPhotoStore(FleetPhotoStore *photos) { m_photos=photos; }
 QString lastMessage() const { return m_message; }
 bool canAdd() const { return m_disposable; }
 Q_INVOKABLE bool addVehicle(const QString &kind,const QString &brand,const QString &model,double dailyRate,int extra);
 Q_INVOKABLE bool addVehicleText(const QString &kind,const QString &brand,const QString &model,const QString &dailyRate,int extra);
signals:
 void messageChanged();
private:
 FleetPhotoStore *m_photos=nullptr; // borrowed; owner outlives this controller
 FleetWriteService m_writer;
 bool m_disposable=false;
 bool m_sqlMode=false;
 bool commit(const FleetAddRequest &request);
 std::function<void(const QString &)> m_afterCommit;
 QString m_message;
};

// P6: preliminary adapter; gated pending UI integration and CI.
