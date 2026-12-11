#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickWindow>
#include <QQuickItem>
#include <QQuickStyle>
#include <QCommandLineParser>
#include <QDir>
#include <QImage>
#include <QTest>
#include <QDebug>
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QCryptographicHash>
#include <QSet>
#include <QHash>
#include <QVariantList>
#include "../qtquick_p2/motion_policy.h"

int main(int argc, char **argv) {
 QGuiApplication app(argc, argv);
 QQuickStyle::setStyle("Basic");
 QCommandLineParser parser;
 parser.addHelpOption();
 parser.addOption({"smoke","Run isolated component checks"});
 parser.addOption({"size","Logical window size","size","1500x860"});
 parser.addOption({"motion","Smoke-only motion preference","mode","reduced"});
 parser.addOption({"output","Smoke capture directory","path","captures"});
 parser.process(app);
 const bool smoke=parser.isSet("smoke");
 MotionPolicy motion;
 app.installNativeEventFilter(&motion);
 if(smoke) motion.setTestPreference(parser.value("motion")!="normal");
 QFile catalogue(":/reference/spikes/cobalt_d2/catalogue.json"), seed(":/reference/portfolio/vehicles.txt");
 if(!catalogue.open(QIODevice::ReadOnly)||!seed.open(QIODevice::ReadOnly))return 30;
 const auto rows=QJsonDocument::fromJson(catalogue.readAll()).array().toVariantList();
 QHash<QString,QStringList> pinned;
 for(const auto &line:QString::fromUtf8(seed.readAll()).split('\n',Qt::SkipEmptyParts)){
  auto f=line.trimmed().split('|'); if(f.size()!=7||pinned.contains(f[1]))return 31; pinned.insert(f[1],f);
 }
 QSet<QString> ids, assets;
 int available=0;
 for(const auto &row:rows){
  const auto v=row.toMap(); const auto id=v.value("vid").toString(); const auto f=pinned.value(id);
  if(f.size()!=7||ids.contains(id)||v.value("category").toString()!=f[0]||v.value("name").toString()!=f[2]+" "+f[3]||qRound64(v.value("rate").toDouble()*100)!=qRound64(f[4].toDouble()*100)||v.value("state").toString()!=(f[5]=="1"?"Rented":"Available")||v.value("spec").toInt()!=f[6].toInt())return 32;
  ids.insert(id); if(f[5]=="0")++available;
  const auto asset=v.value("asset").toString();
  if(v.value("photo").toString()!="qrc:/reference/"+asset||v.value("creator").toString().isEmpty()||v.value("licence").toString().isEmpty()||v.value("source").toString().isEmpty()||v.value("licenceUrl").toString().isEmpty())return 33;
  if(!assets.contains(asset)){
   QFile image(":/reference/"+asset);
   if(!image.open(QIODevice::ReadOnly)||QCryptographicHash::hash(image.readAll(),QCryptographicHash::Sha256).toHex()!=v.value("sha256").toString().toLatin1())return 34;
   assets.insert(asset);
  }
 }
 if(ids.size()!=131||pinned.size()!=131||assets.size()!=70||available!=130)return 35;
 qInfo()<<"D2_CATALOGUE_VERIFIED"<<ids.size()<<assets.size()<<available;
 QQmlApplicationEngine engine;
 engine.rootContext()->setContextProperty("catalogueRows", rows);
 engine.rootContext()->setContextProperty("motionPolicy",&motion);
 engine.loadFromModule("CobaltD2","Main");
 if(engine.rootObjects().isEmpty()) return 2;
 auto *window=qobject_cast<QQuickWindow*>(engine.rootObjects().first());
 if(!window) return 3;
 if(!smoke) return app.exec();
 const auto size=parser.value("size").split('x');
 if(size.size()!=2) return 4;
 window->resize(size[0].toInt(),size[1].toInt());
 window->show();
 auto check=[](bool ok,const char* message){if(!ok)qCritical()<<"D2_CHECK_FAILED"<<message;return ok;};
 auto item=[&](const char* name){return window->findChild<QQuickItem*>(name);};
 auto click=[&](QQuickItem* target){if(!target)return false;target->forceActiveFocus();QTest::keyClick(window,Qt::Key_Space);QTest::qWait(60);return true;};
 QDir out(parser.value("output"));if(!out.mkpath("."))return 22;
 const QString tag=parser.value("size")+"-"+parser.value("motion");
 auto capture=[&](const QString &stage){
  const auto path=out.filePath(stage+"-"+tag+".png");
  if(!window->grabWindow().save(path)){qWarning()<<"D2_CAPTURE_FAILED"<<path;return false;}
  QFile png(path);if(!png.open(QIODevice::ReadOnly))return false;
  qInfo().noquote()<<"D2_CAPTURE"<<stage+"-"+tag+".png"<<QCryptographicHash::hash(png.readAll(),QCryptographicHash::Sha256).toHex();
  return true;
 };
 window->requestActivate();
 if(!check(QTest::qWaitForWindowExposed(window,5000),"window exposed"))return 43;
 QTest::qWait(500);
 if(!capture("startup"))return 44;
 if(!check(window->property("reducedMotion").toBool()==motion.reducedMotion(),"motion mode")) return 5;
 if(!check(window->property("panelDuration").toInt()==(motion.reducedMotion()?0:240),"motion duration"))return 6;
 auto *rail=item("sidebar");
 if(!check(rail,"sidebar"))return 7;
 const auto initial=rail->width();
 if(!click(item("collapseButton")))return 8;
 QTest::qWait(300);
 if(!check(qAbs(rail->width()-76)<1,"collapsed width"))return 9;
 if(!capture("collapsed"))return 45;
 if(!click(item("collapseButton")))return 10;
 QTest::qWait(300);
 if(!check(qAbs(rail->width()-initial)<1,"expanded width"))return 11;
 // Rapid reversal must settle on requested state, not stale geometry.
 if(!click(item("collapseButton"))||!click(item("collapseButton")))return 12;
 QTest::qWait(300);
 if(!check(qAbs(rail->width()-initial)<1,"interruption"))return 13;
 if(!check(window->property("catalogueCount").toInt()==131,"catalogue count"))return 36;
 for(int i=1;i<11;++i){
  if(!click(item("nextPage"))||!check(window->property("cataloguePage").toInt()==i,"next page"))return 37;
 }
 if(!check(!item("nextPage")->isEnabled(),"last page"))return 38;
 for(int i=9;i>=0;--i){
  if(!click(item("previousPage"))||!check(window->property("cataloguePage").toInt()==i,"previous page"))return 39;
 }
 auto *rented=item("cardC002");
 if(!click(rented)||!check(window->property("selectedIndex").toInt()==1,"keyboard selection"))return 14;
 auto *review=item("reviewButton");
 if(!check(review&&!review->isEnabled(),"rented action disabled"))return 15;
 if(!click(item("cardC001"))||!check(review->isEnabled(),"available action"))return 16;
 // Reuse the same authoritative selection in the table presentation.
 window->setProperty("tableMode",true);QTest::qWait(100);
 auto *rentedRow=item("rowC002");
 if(!click(rentedRow)||!check(rentedRow->property("selectedState").toBool()&&!review->isEnabled(),"table rented selection"))return 46;
 if(!capture("table"))return 47;
 window->setProperty("tableMode",false);QTest::qWait(100);
 if(!check(item("cardC002")->property("selected").toBool(),"gallery table selection parity"))return 48;
 if(!click(item("cardC001"))||!check(review->isEnabled(),"available selection restored"))return 49;
 auto *refButton=item("referenceButton");
 if(!click(refButton))return 40;
 auto *modal=window->findChild<QObject*>("detailDialog");
 if(!check(modal&&modal->property("visible").toBool(),"reference dialog open"))return 41;
 if(!capture("reference"))return 50;
 QTest::keyClick(window,Qt::Key_Escape);QTest::qWait(100);
 if(!check(!modal->property("visible").toBool()&&refButton->hasActiveFocus(),"reference dialog focus return"))return 42;
 if(!click(review)||!check(window->property("workspace").toString()=="Booking","booking navigation"))return 17;
 auto *duration=item("durationField");
 auto *quote=item("quoteButton");
 if(!duration||!quote)return 18;
 duration->setProperty("text","0");
 QTest::qWait(50);
 if(!check(duration->property("invalid").toBool()&&!quote->isEnabled(),"invalid duration"))return 19;
 if(!capture("invalid"))return 51;
 duration->setProperty("text","3");
 QTest::qWait(50);
 if(!click(quote)||!check(window->property("bookingStage").toInt()==1,"quote stage"))return 20;
 if(!check(item("bookingStageHeading")&&item("bookingStageHeading")->hasActiveFocus(),"quote stage focus"))return 52;
 if(!capture("quote"))return 53;
 if(!click(quote)||!check(window->property("bookingStage").toInt()==0&&duration->property("text").toString()=="3","edit retention"))return 21;
 QTest::qWait(150);
 if(!capture("booking"))return 23;
 window->setProperty("workspace","Vehicles");
 QTest::qWait(250);
 if(!capture("fleet"))return 24;
 qInfo().noquote()<<"D2_NATIVE_PASS"<<tag<<"catalogue, pagination, sidebar reversal, gallery/table selection, reference focus, eligibility, duration, quote focus and edit";
 return 0;
}
