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
#include <QDate>
#include <QVariantMap>
#include <QJSValue>
#include <QCryptographicHash>
#include <QSet>
#include <QHash>
#include <QVariantList>
#include <cstdio>
#include <functional>

static int fail(int code) {
 std::fprintf(stderr,"D2_EXIT_CODE %d\n",code); std::fflush(stderr); return code;
}
static void logMessage(QtMsgType type,const QMessageLogContext &context,const QString &message) {
 const auto line=qFormatLogMessage(type,context,message).toLocal8Bit();
 std::fprintf(stderr,"%s\n",line.constData()); std::fflush(stderr);
}
#include "../qtquick_p2/motion_policy.h"

int main(int argc, char **argv) {
 qInstallMessageHandler(logMessage);
 std::fprintf(stderr,"D2_PROCESS_START\n");std::fflush(stderr);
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
 if(!catalogue.open(QIODevice::ReadOnly)||!seed.open(QIODevice::ReadOnly))return fail(30);
 const auto rows=QJsonDocument::fromJson(catalogue.readAll()).array().toVariantList();
 QHash<QString,QStringList> pinned;
 for(const auto &line:QString::fromUtf8(seed.readAll()).split('\n',Qt::SkipEmptyParts)){
  auto f=line.trimmed().split('|'); if(f.size()!=7||pinned.contains(f[1]))return fail(31); pinned.insert(f[1],f);
 }
 QSet<QString> ids, assets;
 int available=0;
 for(const auto &row:rows){
  const auto v=row.toMap(); const auto id=v.value("vid").toString(); const auto f=pinned.value(id);
  if(f.size()!=7||ids.contains(id)||v.value("category").toString()!=f[0]||v.value("name").toString()!=f[2]+" "+f[3]||qRound64(v.value("rate").toDouble()*100)!=qRound64(f[4].toDouble()*100)||v.value("state").toString()!=(f[5]=="1"?"Rented":"Available")||v.value("spec").toInt()!=f[6].toInt())return fail(32);
  ids.insert(id); if(f[5]=="0")++available;
  const auto asset=v.value("asset").toString();
  if(v.value("photo").toString()!="qrc:/reference/"+asset||v.value("creator").toString().isEmpty()||v.value("licence").toString().isEmpty()||v.value("source").toString().isEmpty()||v.value("licenceUrl").toString().isEmpty())return fail(33);
  if(!assets.contains(asset)){
   QFile image(":/reference/"+asset);
   if(!image.open(QIODevice::ReadOnly)||QCryptographicHash::hash(image.readAll(),QCryptographicHash::Sha256).toHex()!=v.value("sha256").toString().toLatin1())return fail(34);
   assets.insert(asset);
  }
 }
 if(ids.size()!=131||pinned.size()!=131||assets.size()!=70||available!=130)return fail(35);
 qInfo()<<"D2_CATALOGUE_VERIFIED"<<ids.size()<<assets.size()<<available;
 // Read the original fictional rental fixture, using an explicit display allowlist.
 QFile rentals(":/reference/demo/rentals.txt");
 if(!rentals.open(QIODevice::ReadOnly))return fail(72);
 QVariantList contracts;QSet<QString> rentalIds;
 const QDate comparisonDate(2026,11,13);
 for(const auto &line:QString::fromUtf8(rentals.readAll()).split('\n',Qt::SkipEmptyParts)){
  const auto f=line.trimmed().split('|');
  if(f.size()!=13||f[0]!="Rental"||rentalIds.contains(f[1])||!ids.contains(f[4]))return fail(73);
  const auto start=QDate::fromString(f[5],Qt::ISODate),due=QDate::fromString(f[6],Qt::ISODate);
  bool daysOk=false,rateOk=false,totalOk=false;
  const auto days=f[8].toInt(&daysOk); const auto rate=f[9].toDouble(&rateOk),total=f[10].toDouble(&totalOk);
  if(!start.isValid()||!due.isValid()||!daysOk||!rateOk||!totalOk||days<1||rate<=0||qRound64(rate*days*100)!=qRound64(total*100))return fail(74);
  const QString status=f[12]=="1"?"Archived":f[11]=="1"?"Returned":"Active";
  QString name;for(const auto &r:rows){const auto v=r.toMap();if(v.value("vid").toString()==f[4]){name=v.value("name").toString();break;}}
  const auto overdue=status=="Active"&&due<comparisonDate;
  const auto dueState=status!="Active"?"NotApplicable":overdue?"Overdue":due==comparisonDate?"DueToday":"NotDue";
  contracts.append(QVariantMap{{"rentalId",f[1]},{"vehicleId",f[4]},{"model",name},{"start",f[5]},{"due",f[6]},{"returned",f[7]},{"days",days},{"rate",rate},{"total",total},{"status",status},{"dueState",QString::fromLatin1(dueState)},{"daysOverdue",overdue?comparisonDate.daysTo(due)*-1:0}});
  rentalIds.insert(f[1]);
 }
 if(contracts.size()!=2||!rentalIds.contains("R001")||!rentalIds.contains("R002"))return fail(75);
 qInfo()<<"D2_RENTAL_FIXTURE_VERIFIED"<<contracts.size();
 QQmlApplicationEngine engine;
 engine.rootContext()->setContextProperty("contractRows",contracts);
 engine.rootContext()->setContextProperty("catalogueRows", rows);
 engine.rootContext()->setContextProperty("motionPolicy",&motion);
 engine.loadFromModule("CobaltD2","Main");
 if(engine.rootObjects().isEmpty()) return fail(2);
 auto *window=qobject_cast<QQuickWindow*>(engine.rootObjects().first());
 if(!window) return fail(3);
 if(!smoke) return app.exec();
 const auto size=parser.value("size").split('x');
 if(size.size()!=2) return fail(4);
 window->resize(size[0].toInt(),size[1].toInt());
 window->show();
 auto check=[](bool ok,const char* message){if(!ok)qCritical()<<"D2_CHECK_FAILED"<<message;return ok;};
 // Repeater delegates belong to the visual item tree; QObject ownership alone
 // does not guarantee discovery. Resolve each current delegate after pagination.
 std::function<QQuickItem*(QQuickItem*,const QString&)> visualFind;
 visualFind=[&](QQuickItem* parent,const QString &name)->QQuickItem*{
  if(!parent)return nullptr;
  if(parent->objectName()==name)return parent;
  for(auto *child:parent->childItems())if(auto *found=visualFind(child,name))return found;
  return nullptr;
 };
 auto item=[&](const char* name){
  auto *found=visualFind(window->contentItem(),QString::fromLatin1(name));
  if(!found)found=window->findChild<QQuickItem*>(name);
  if(!found)qCritical()<<"D2_ITEM_MISSING"<<name;
  return found;
 };
 auto click=[&](QQuickItem* target){
  if(!target){qCritical()<<"D2_CLICK_NULL";return false;}
  if(!target->isEnabled()||!target->isVisible()){qCritical()<<"D2_CLICK_UNAVAILABLE"<<target->objectName();return false;}
  target->forceActiveFocus();QTest::qWait(30);
  if(!target->hasActiveFocus()){qCritical()<<"D2_FOCUS_FAILED"<<target->objectName();return false;}
  QTest::keyClick(window,Qt::Key_Space);QTest::qWait(70);return true;
 };
 QDir out(parser.value("output"));if(!out.mkpath("."))return fail(22);
 const QString tag=parser.value("size")+"-"+parser.value("motion");
 auto capture=[&](const QString &stage){
  const auto path=out.filePath(stage+"-"+tag+".png");
  if(!window->grabWindow().save(path)){qWarning()<<"D2_CAPTURE_FAILED"<<path;return false;}
  QFile png(path);if(!png.open(QIODevice::ReadOnly))return false;
  qInfo().noquote()<<"D2_CAPTURE"<<stage+"-"+tag+".png"<<QCryptographicHash::hash(png.readAll(),QCryptographicHash::Sha256).toHex();
  return true;
 };
 window->requestActivate();
 if(!check(QTest::qWaitForWindowExposed(window,5000),"window exposed"))return fail(43);
 QTest::qWait(500);
 qInfo().noquote()<<"D2_VIEWPORT"<<tag<<window->width()<<window->height();
 if(!capture("startup"))return fail(44);
 if(!check(window->property("reducedMotion").toBool()==motion.reducedMotion(),"motion mode")) return fail(5);
 if(!check(window->property("panelDuration").toInt()==(motion.reducedMotion()?0:240),"motion duration"))return fail(6);
 auto *rail=item("sidebar");
 if(!check(rail,"sidebar"))return fail(7);
 const auto initial=rail->width();
 if(!click(item("collapseButton")))return fail(8);
 QTest::qWait(300);
 if(!check(qAbs(rail->width()-76)<1,"collapsed width"))return fail(9);
 if(!capture("collapsed"))return fail(45);
 if(!click(item("collapseButton")))return fail(10);
 QTest::qWait(300);
 if(!check(qAbs(rail->width()-initial)<1,"expanded width"))return fail(11);
 // Rapid reversal must settle on requested state, not stale geometry.
 if(!click(item("collapseButton"))||!click(item("collapseButton")))return fail(12);
 QTest::qWait(300);
 if(!check(qAbs(rail->width()-initial)<1,"interruption"))return fail(13);
 if(!check(window->property("catalogueCount").toInt()==131,"catalogue count"))return fail(36);
 qInfo()<<"D2_STAGE sidebar passed";
 for(int i=1;i<11;++i){
  if(!click(item("nextPage"))||!check(window->property("cataloguePage").toInt()==i,"next page"))return fail(37);
 }
 if(!check(item("nextPage")&&!item("nextPage")->isEnabled(),"last page"))return fail(38);
 for(int i=9;i>=0;--i){
  if(!click(item("previousPage"))||!check(window->property("cataloguePage").toInt()==i,"previous page"))return fail(39);
 }
 qInfo()<<"D2_STAGE pagination passed";
 auto *viewport=item("workspaceScroll");
 const auto lastId=rows.at(11).toMap().value("vid").toString();
 auto *lastCard=item(qPrintable("card"+lastId));
 if(!check(viewport&&lastCard,"focus reveal targets"))return fail(118);
 lastCard->forceActiveFocus();QTest::qWait(120);
 const auto top=lastCard->mapToItem(viewport,QPointF(0,0)).y();
 const auto bottom=lastCard->mapToItem(viewport,QPointF(0,lastCard->height())).y();
 if(!check(lastCard->hasActiveFocus()&&top>=-2&&bottom<=viewport->height()+2,"focused lower card revealed in viewport"))return fail(119);
 if(!capture("keyboard-reveal"))return fail(120);
 auto *rented=item("cardC002");
 if(!click(rented)||!check(window->property("selectedIndex").toInt()==1,"keyboard selection"))return fail(14);
 auto *review=item("reviewButton");
 if(!check(review&&!review->isEnabled(),"rented action disabled"))return fail(15);
 if(!click(item("cardC001"))||!check(review->isEnabled(),"available action"))return fail(16);
 qInfo()<<"D2_STAGE gallery selection passed";
 // Reuse the same authoritative selection in the table presentation.
 window->setProperty("tableMode",true);QTest::qWait(100);
 auto *rentedRow=item("rowC002");
 if(!click(rentedRow)||!check(rentedRow->property("selectedState").toBool()&&!review->isEnabled(),"table rented selection"))return fail(46);
 if(!capture("table"))return fail(47);
 window->setProperty("tableMode",false);QTest::qWait(100);
 auto *selectedCard=item("cardC002");
 if(!check(selectedCard&&selectedCard->property("selected").toBool(),"gallery table selection parity"))return fail(48);
 if(!click(item("cardC001"))||!check(review->isEnabled(),"available selection restored"))return fail(49);
 qInfo()<<"D2_STAGE gallery/table parity passed";
 auto *search=item("fleetSearch");
 if(!search)return fail(54);
 // Set the actual input text through the RimField alias; exercise reactive selection.
 search->setProperty("text","M001");QTest::qWait(150);
 if(!check(window->property("filteredCount").toInt()==1&&window->property("selectedId").toString()=="M001","search and canonical selection"))return fail(55);
 if(!capture("search-motorcycle"))return fail(56);
 search->setProperty("text","NO_MATCH_999");QTest::qWait(150);
 if(!check(window->property("filteredCount").toInt()==0&&window->property("selectedId").toString().isEmpty()&&!review->isEnabled(),"empty selection and disabled action"))return fail(57);
 if(!capture("empty"))return fail(58);
 if(!click(item("resetFilters"))||!check(window->property("filteredCount").toInt()==131,"reset search"))return fail(59);
 window->setProperty("availabilityFilter","Rented");QTest::qWait(150);
 if(!check(window->property("filteredCount").toInt()==1&&window->property("selectedId").toString()=="C002"&&!review->isEnabled(),"rented filter"))return fail(60);
 window->setProperty("availabilityFilter","All");QTest::qWait(150);
 window->setProperty("categoryFilter","Motorcycle");QTest::qWait(150);
 int expectedMotorcycles=0;for(const auto &r:rows)if(r.toMap().value("category").toString()=="Motorcycle")++expectedMotorcycles;
 if(!check(window->property("filteredCount").toInt()==expectedMotorcycles,"motorcycle filter"))return fail(71);
 window->setProperty("categoryFilter","All");QTest::qWait(100);
 window->setProperty("sortMode","Rate descending");QTest::qWait(150);
 const auto sortedValue=window->property("filteredCars");
 const auto sorted=sortedValue.canConvert<QJSValue>() ? sortedValue.value<QJSValue>().toVariant().toList() : sortedValue.toList();
 if(!check(sorted.size()==131,"sorted length"))return fail(61);
 for(int i=1;i<sorted.size();i++)if(!check(sorted[i-1].toMap().value("rate").toDouble()>=sorted[i].toMap().value("rate").toDouble(),"descending rate"))return fail(62);
 if(!click(item("resetFilters")))return fail(63);
 search->setProperty("text","C001");QTest::qWait(150);
 search->setProperty("text","");QTest::qWait(150);
 if(!check(window->property("selectedId").toString()=="C001"&&window->property("cataloguePage").toInt()==0&&review->isEnabled(),"restore selected vehicle"))return fail(64);
 qInfo()<<"D2_STAGE search filters empty and sort passed";
 auto *refButton=item("referenceButton");
 if(!click(refButton))return fail(40);
 auto *modal=window->findChild<QObject*>("detailDialog");
 if(!check(modal&&modal->property("visible").toBool(),"reference dialog open"))return fail(41);
 if(!capture("reference"))return fail(50);
 QTest::keyClick(window,Qt::Key_Escape);QTest::qWait(100);
 if(!check(!modal->property("visible").toBool()&&refButton->hasActiveFocus(),"reference dialog focus return"))return fail(42);
 if(!click(review)||!check(window->property("workspace").toString()=="Booking","booking navigation"))return fail(17);
 auto *duration=item("durationField");
 auto *quote=item("quoteButton");
 if(!duration||!quote)return fail(18);
 duration->setProperty("text","0");
 QTest::qWait(50);
 if(!check(duration->property("invalid").toBool()&&!quote->isEnabled(),"invalid duration"))return fail(19);
 if(!capture("invalid"))return fail(51);
 duration->setProperty("text","3");
 QTest::qWait(50);
 if(!click(quote)||!check(window->property("bookingStage").toInt()==1,"quote stage"))return fail(20);
 if(!check(item("bookingStageHeading")&&item("bookingStageHeading")->hasActiveFocus(),"quote stage focus"))return fail(52);
 if(!capture("quote"))return fail(53);
 if(!check(window->property("expectedReturn").toString()=="2026-11-16","expected return pinned date"))return fail(93);
 if(!click(item("confirmReview"))||!check(modal->property("message").toString().contains("No record changed"),"confirmation specimen no write"))return fail(94);
 if(!capture("confirm-review"))return fail(95);
 QTest::keyClick(window,Qt::Key_Escape);QTest::qWait(120);
 if(!click(item("staleReview"))||!check(window->property("quoteStale").toBool()&&!window->property("quoteConfirmable").toBool()&&!item("receiptAction")->isEnabled(),"stale quote blocks receipt"))return fail(96);
 if(!capture("stale-quote"))return fail(97);
 if(!click(item("cancelQuote"))||!check(window->property("bookingStage").toInt()==0&&!window->property("quoteStale").toBool(),"cancel stale review"))return fail(98);
 if(!click(quote)||!check(window->property("quoteConfirmable").toBool(),"fresh review"))return fail(99);
 auto *failedAction=item("failedAction");
 if(!click(failedAction)||!check(modal->property("visible").toBool(),"failed rehearsal opens"))return fail(65);
 if(!capture("failed-write"))return fail(66);
 QTest::keyClick(window,Qt::Key_Escape);QTest::qWait(100);
 if(!check(failedAction->hasActiveFocus()&&!modal->property("visible").toBool(),"failed rehearsal focus return"))return fail(67);
 if(!click(item("receiptAction"))||!check(modal->property("message").toString().contains("Not issued"),"receipt not issued"))return fail(68);
 if(!capture("receipt"))return fail(69);
 QTest::keyClick(window,Qt::Key_Escape);QTest::qWait(100);
 if(!check(window->property("bookingStage").toInt()==1&&window->property("catalogueCount").toInt()==131,"no record change after rehearsal"))return fail(70);
 if(!click(quote)||!check(window->property("bookingStage").toInt()==0&&duration->property("text").toString()=="3","edit retention"))return fail(21);
 QTest::qWait(150);
 if(!capture("booking"))return fail(23);
 window->setProperty("workspace","Vehicles");
 QTest::qWait(250);
 if(!capture("fleet"))return fail(24);
 // Actual sidebar keyboard activation and read-only operational specimens.
 if(!click(item("navOverview"))||!check(window->property("workspace").toString()=="Overview","overview navigation"))return fail(76);
 if(!capture("overview"))return fail(77);
 if(!click(item("navRentals")))return fail(78);
 auto *ledger=item("rentalRegister");
 if(!check(ledger&&ledger->property("visibleCount").toInt()==2,"rental fixture visible"))return fail(79);
 if(!click(item("contractR001"))||!check(ledger->property("selectedId").toString()=="R001","active contract selection"))return fail(80);
 if(!capture("rentals-active"))return fail(81);
 if(!click(item("existingReceipt")))return fail(112);
 if(!check(modal->property("visible").toBool()&&modal->property("message").toString().contains("R001")&&modal->property("message").toString().contains("C002")&&modal->property("message").toString().contains("Booked contract total:")&&modal->property("message").toString().contains("No new rental"),"existing receipt uses pinned contract"))return fail(113);
 if(!capture("existing-contract-receipt"))return fail(114);
 auto *dialogClose=window->findChild<QQuickItem*>("detailClose");
 if(!check(dialogClose&&dialogClose->hasActiveFocus(),"dialog initial close focus"))return fail(117);
 QTest::keyClick(window,Qt::Key_Space);QTest::qWait(120);
 if(!check(!modal->property("visible").toBool()&&item("existingReceipt")->hasActiveFocus(),"receipt focus return"))return fail(115);
 if(!click(item("returnReview"))||!check(modal->property("visible").toBool()&&modal->property("message").toString().contains("No record changed"),"return review no write"))return fail(82);
 if(!capture("return-review"))return fail(83);
 QTest::keyClick(window,Qt::Key_Escape);QTest::qWait(120);
 if(!check(item("returnReview")->hasActiveFocus(),"return focus"))return fail(84);
 ledger->setProperty("statusFilter","History");QTest::qWait(120);
 if(!check(ledger->property("visibleCount").toInt()==1&&ledger->property("selectedId").toString().isEmpty(),"history excludes active and clears hidden selection"))return fail(85);
 if(!click(item("contractR002"))||!check(ledger->property("selectedId").toString()=="R002"&&!item("returnReview")->isEnabled(),"returned guard"))return fail(86);
 if(!capture("rentals-history"))return fail(87);
 auto *rentalSearch=item("rentalSearch");if(!rentalSearch)return fail(88);
 rentalSearch->setProperty("text","Toyota");QTest::qWait(120);
 if(!check(ledger->property("visibleCount").toInt()==0&&ledger->property("selectedId").toString().isEmpty(),"ID-only search excludes model text"))return fail(89);
 rentalSearch->setProperty("text","C001");QTest::qWait(120);
 if(!check(ledger->property("visibleCount").toInt()==1,"vehicle ID search"))return fail(90);
 if(!click(item("contractR002"))||!click(item("archiveReview"))||!check(modal->property("message").toString().contains("No record changed"),"archive review no write"))return fail(91);
 QTest::keyClick(window,Qt::Key_Escape);QTest::qWait(120);
 if(!check(!item("deleteReview")->isEnabled(),"delete requires archive"))return fail(92);
 qInfo()<<"D2_STAGE overview and rental register passed";
 if(!click(item("navSQLite Lab")))return fail(100);
 if(!check(!item("newRentalGlobal")->isVisible(),"global rental action hidden in isolated lab"))return fail(116);
 auto *lab=item("labStates");
 if(!check(lab&&lab->property("stage").toString()=="READY"&&lab->property("availableCount").toInt()==1&&lab->property("activeCount").toInt()==0,"lab initial specimen"))return fail(101);
 if(!capture("lab-ready"))return fail(102);
 const QStringList stages{"QUOTED","ACTIVE","RETURNED","ARCHIVED","RETIRED"};
 for(int i=0;i<stages.size();i++){
  if(!click(item("labNext"))||!check(lab->property("stage").toString()==stages[i],"lab specimen navigation"))return fail(103);
  if(!check(lab->property("activeCount").toInt()==(i==1?1:0)&&lab->property("historyCount").toInt()==(i>=2?1:0)&&lab->property("availableCount").toInt()==((i==1||i==4)?0:1)&&lab->property("bookedValue").toDouble()==(i==1?1350:0),"lab specimen contract"))return fail(104);
  if(i==1&&!capture("lab-active"))return fail(105);
 }
 if(!check(!item("labNext")->isEnabled(),"lab final specimen"))return fail(106);
 if(!capture("lab-retired"))return fail(107);
 if(!click(item("labUnavailable"))||!check(lab->property("availableCount").toInt()==-1&&lab->property("bookedValue").toDouble()==-1,"lab unavailable hides values"))return fail(108);
 if(!capture("lab-unavailable"))return fail(109);
 if(!click(item("labUnavailable"))||!check(lab->property("stage").toString()=="RETIRED","restore specimen not transaction"))return fail(110);
 if(!check(window->property("catalogueCount").toInt()==131,"main fixture unchanged"))return fail(111);
 qInfo()<<"D2_STAGE booking review and lab specimens passed";
 qInfo().noquote()<<"D2_NATIVE_PASS"<<tag<<"catalogue, pagination, sidebar reversal, gallery/table selection, search/filter/sort/empty, reference focus, eligibility, duration, quote, failed write and receipt rehearsal";
 return 0;
}
