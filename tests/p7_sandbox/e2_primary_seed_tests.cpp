#include "src/application/e2/fictional_workspace.h"
#include <QCoreApplication>
#include <QDebug>
using p7fiction::Repository;
using p7fiction::Status;
namespace {
bool check(bool b,const char *message){if(!b)qCritical()<<"E2 FAIL:"<<message;return b;}
QByteArray read(const QString &path){QFile f(path);return f.open(QIODevice::ReadOnly)?f.readAll():QByteArray();}
bool seed(){
    QTemporaryDir root;QString reason;
    const auto v=read(":/e2seed/portfolio/vehicles.txt"),r=read(":/e2seed/demo/rentals.txt");
    if(!check(root.isValid()&&e2::SeedWorkspace::create(root.path(),&reason),"publish actual bundled seed")){
        qCritical()<<reason;return false;
    }
    const auto path=e2::SeedWorkspace::location(root.path());
    const QByteArray before=read(QDir(path).filePath("fictional.sqlite"));
    {
        Repository db(path);
        auto rows=db.fleetRows();
        if(!check(db.ready()&&rows&&rows->vehicles.size()==131&&rows->rentals.size()==2&&
                  db.next("C")==122&&db.next("M")==11&&db.next("R")==3&&
                  db.rental("R001")&&db.rental("R001")->totalCents==140000&&
                  db.rental("R002")&&db.rental("R002")->status=="RETURNED"&&
                  !db.quote("C002",1,QDate(2026,12,12)),"reopened seed counts, IDs, history and occupancy"))return false;
    }
    return check(!e2::SeedWorkspace::create(root.path(),&reason)&&
                 before==read(QDir(path).filePath("fictional.sqlite"))&&
                 v==read(":/e2seed/portfolio/vehicles.txt")&&r==read(":/e2seed/demo/rentals.txt"),
                 "duplicate creation refused; database and original resources unchanged");
}
bool refusal(){
    const auto v=read(":/e2seed/portfolio/vehicles.txt"),r=read(":/e2seed/demo/rentals.txt");
    if(!check(e2::parseSeed(v,r).has_value(),"actual seed parse"))return false;
    auto wrong=r;wrong.replace("|1400.00|","|1400.01|");
    auto orphan=r;orphan.replace("|C002|","|C999|");
    auto flags=v;flags.replace("700.00|1|","700.00|0|");
    auto badDate=r;badDate.replace("2026-10-30","2026-02-30");
    auto dup=v+v.left(v.indexOf('\n')+1);
    auto dupRental=r+r.left(r.indexOf('\n')+1);
    auto activeDuplicate=r;activeDuplicate.replace("R002|Demo Customer B|0000000000|C001","R002|Demo Customer B|0000000000|C002");
    activeDuplicate.replace("|2026-10-22|2|450.00|900.00|1|0","||2|450.00|900.00|0|0");
    return check(!e2::parseSeed(v,wrong)&&!e2::parseSeed(v,orphan)&&
                 !e2::parseSeed(flags,r)&&!e2::parseSeed(v,badDate)&&
                 !e2::parseSeed(dup,r)&&!e2::parseSeed(v,dupRental)&&
                 !e2::parseSeed(v,activeDuplicate),"reject malformed fictional seed");
}
bool commands(){
    QTemporaryDir root;
    if(!check(root.isValid()&&e2::SeedWorkspace::create(root.path()),"initialize real seed"))return false;
    const auto path=e2::SeedWorkspace::location(root.path());
    {
        Repository db(path);
        const QDate today(2026,12,12);
        if(!check(db.removeUnreferenced("C001")==Status::Unavailable&&
                  db.removeUnreferenced("C002")==Status::Unavailable,
                  "returned and active history guard removal"))return false;
        db.failNextCommitForTest();
        if(!check(db.removeUnreferenced("C003")==Status::Failed&&db.count("vehicles")==131,
                  "failed remove rolls back"))return false;
        if(!check(db.removeUnreferenced("c003")==Status::Ok&&db.count("vehicles")==130&&
                  db.next("C")==122,"unreferenced remove keeps ID counter"))return false;
        QString id;
        if(!check(db.vehicle("Car","Fictional","Test","123.45",4,&id)==Status::Ok&&id=="C122",
                  "next issued ID not reused"))return false;
        const auto quote=db.quote(id,3,today);
        if(!check(quote&&quote->totalCents==37035,"exact cents booking"))return false;
        const auto booked=db.book(*quote,today);
        if(!check(booked.status==Status::Ok&&booked.id=="R003"&&
                  db.book(*quote,today).status==Status::Unavailable&&
                  db.returnRental(booked.id,today,today)==Status::Ok&&
                  db.archive(booked.id)==Status::Ok&&
                  db.removeUnreferenced(id)==Status::Unavailable,"SQL lifecycle and history"))return false;
    }
    Repository reopened(path);
    return check(reopened.ready()&&reopened.next("C")==123&&reopened.next("R")==4&&
                 reopened.rental("R003")&&reopened.rental("R003")->status=="ARCHIVED"&&
                 reopened.rental("R003")->totalCents==37035,"independent restart");
}
}
int main(int argc,char **argv){
    QCoreApplication app(argc,argv);
    const auto args=app.arguments();
    if(args.size()!=2)return 2;
    const auto mode=args[1];
    const bool ok=mode=="seed"?seed():mode=="refusal"?refusal():mode=="commands"?commands():false;
    if(ok)qInfo()<<"E2 PRIMARY SEED PASS"<<mode;
    return ok?0:1;
}
