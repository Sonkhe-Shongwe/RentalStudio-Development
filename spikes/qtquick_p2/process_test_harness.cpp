#include "process_test_harness.h"
#include <QByteArray>
#include <QCommandLineParser>
#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDate>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QProcess>
#include <QStringList>
#include <QTemporaryDir>
#include <algorithm>

static bool readFile(const QString &path, QByteArray *bytes) {
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) return false;
    *bytes = f.readAll();
    return f.error() == QFile::NoError;
}

std::optional<int> prepareP6ProcessTests(
    const QCommandLineParser &parser,
    const QString &vehicles, const QString &rentals,
    const QByteArray &beforeVehicles, const QByteArray &beforeRentals,
    const QByteArray &vehicleHash, const QByteArray &rentalHash,
    bool p6JourneyParent, bool p6JourneyChild, bool p6JourneySeed,
    bool p6JourneyFinish, bool p6Parent, bool p6Child, bool p6Seed, bool p6Update) {
    // A disposable parent owns the entire cross-process fixture lifetime;
    // child processes may only use that exact synthetic test working folder.
    const QByteArray p6Marker=QByteArray("RENTAL_STUDIO_P6_PROCESS_TEST_ONLY_V1\\n")+
                              vehicleHash+"\\n"+rentalHash+"\\n";

    // P6-M is a separate allowlisted integration journey, never a general
    // data-directory option and never a mutation of committed fake fixtures.
    const QByteArray journeyMarker=QByteArray(
        "RENTAL_STUDIO_P6_INTEGRATED_TEST_ONLY_V1\n")+
        vehicleHash+"\n"+rentalHash+"\n";
    if(p6JourneyParent) {
        QTemporaryDir run(QDir(QDir::tempPath()).filePath(
            QStringLiteral("rental-studio-p6-integrated-XXXXXX")));
        if(!run.isValid() ||
           !QFile::copy(vehicles,run.filePath("vehicles.txt")) ||
           !QFile::copy(rentals,run.filePath("rentals.txt"))) {
            qCritical()<<"P6-M parent could not isolate fictional source";
            return 471;
        }
        QFile token(run.filePath("p6-integrated.marker"));
        if(!token.open(QIODevice::WriteOnly) ||
           token.write(journeyMarker)!=journeyMarker.size())return 472;
        token.close();
        const QStringList stages={
            QStringLiteral("--p6-integrated-child-seed"),
            QStringLiteral("--p6-integrated-child-finish"),
            QStringLiteral("--p6-integrated-child-verify")};
        for(const QString &stage:stages) {
            QProcess child;
            child.setProgram(QCoreApplication::applicationFilePath());
            child.setWorkingDirectory(run.path());
            QStringList args{stage};
            if(parser.isSet("compact"))args<<"--compact";
            child.setArguments(args);
            child.start();
            if(!child.waitForStarted(10000) ||
               !child.waitForFinished(45000) ||
               child.exitStatus()!=QProcess::NormalExit ||
               child.exitCode()!=0) {
                if(child.state()!=QProcess::NotRunning) {
                    child.kill();child.waitForFinished(3000);
                }
                qCritical()<<"P6-M independent native stage FAILED"<<stage
                           <<child.errorString()<<child.readAllStandardError()
                           <<child.readAllStandardOutput();
                return 473;
            }
            qInfo()<<"P6-M separate native stage PASS"<<stage
                   <<child.readAllStandardOutput()<<child.readAllStandardError();
        }
        QByteArray unchangedV,unchangedR;
        if(!readFile(vehicles,&unchangedV)||unchangedV!=beforeVehicles ||
           !readFile(rentals,&unchangedR)||unchangedR!=beforeRentals)
            return 474;
        qInfo()<<"P6-M real three-process synthetic lifecycle integration PASS"
               <<(parser.isSet("compact")?"1280x720":"1500x860");
        return 0;
    }
    if(p6JourneyChild) {
        // Never load any child-provided records before validating the exact
        // synthetic workspace marker, names and stage-specific record allowlist.
        const QDir root(QDir::currentPath());
        const QFileInfo folder(root.absolutePath());
        const QStringList names=root.entryList(
            QDir::AllEntries|QDir::Hidden|QDir::NoDotAndDotDot,QDir::Name);
        const QFileInfo mark(root.filePath("p6-integrated.marker"));
        const QFileInfo fv(root.filePath("vehicles.txt"));
        const QFileInfo fr(root.filePath("rentals.txt"));
        QByteArray marker,vbytes,rbytes;
        if(!folder.fileName().startsWith("rental-studio-p6-integrated-") ||
           !folder.isDir()||folder.isSymLink() ||
           names!=QStringList({"p6-integrated.marker","rentals.txt","vehicles.txt"}) ||
           !mark.isFile()||mark.isSymLink()||
           !fv.isFile()||fv.isSymLink()||
           !fr.isFile()||fr.isSymLink()||
           !readFile(mark.filePath(),&marker)||marker!=journeyMarker||
           !readFile(fv.filePath(),&vbytes)||
           !readFile(fr.filePath(),&rbytes)||
           vbytes.size()>8192||rbytes.size()>8192) {
            qCritical()<<"P6-M child rejected unsafe or non-fictional workspace";
            return 475;
        }
        const auto lines=[](QByteArray bytes) {
            QString s=QString::fromUtf8(bytes);
            s.replace(QStringLiteral("\r\n"),QStringLiteral("\n"));
            return s.split(QLatin1Char('\n'),Qt::SkipEmptyParts);
        };
        QStringList expectedV=lines(beforeVehicles);
        QStringList expectedR=lines(beforeRentals);
        if(p6JourneySeed) {
            if(vbytes!=beforeVehicles||rbytes!=beforeRentals) {
                qCritical()<<"P6-M seed not exact protected demo copy";
                return 476;
            }
        } else if(p6JourneyFinish) {
            // The new record must contain only the exact fictional contact
            // approved by this CI-only test. Verify its complete serialized
            // form before RentalSystem can load it, including domain dates.
            const QString today=QDate::currentDate().toString(Qt::ISODate);
            const QString due=QDate::currentDate().addDays(2).toString(Qt::ISODate);
            // Booking persists the new rental record; vehicle occupancy
            // is reconstructed from the rental ledger at process startup.
            // The Fleet inventory file keeps its original available flag.
            expectedV<<"Car|C004|Demo Motors|Orion|420.00|0|4";
            expectedR<<QStringLiteral("Rental|R003|Fictional Journey|0000000000|C004|%1|%2||2|420.00|840.00|0|0")
                        .arg(today,due);
            const QStringList actualV=lines(vbytes);
            const QStringList actualR=lines(rbytes);
            if(actualV!=expectedV || actualR!=expectedR) {
                // No arbitrary fixture text or contacts are printed. The
                // hashes pinpoint which exact allowlist field differs.
                const auto diagnose=[](const QStringList &actual,
                                       const QStringList &expected,
                                       const char *kind) {
                    qCritical()<<"P6-M allowlist" <<kind
                               <<"rows"<<actual.size()<<expected.size();
                    const int count=std::max(actual.size(),expected.size());
                    for(int i=0;i<count;++i) {
                        const QByteArray a=i<actual.size()?actual.at(i).toUtf8():QByteArray{};
                        const QByteArray e=i<expected.size()?expected.at(i).toUtf8():QByteArray{};
                        if(a!=e)
                            qCritical()<<"P6-M row mismatch"<<kind<<i
                                       <<"lengths"<<a.size()<<e.size()
                                       <<"sha12"<<QCryptographicHash::hash(
                                           a,QCryptographicHash::Sha256).toHex().left(12)
                                       <<QCryptographicHash::hash(
                                           e,QCryptographicHash::Sha256).toHex().left(12);
                    }
                };
                diagnose(actualV,expectedV,"fleet");
                diagnose(actualR,expectedR,"rentals");
                return 477;
            }
        } else {
            if(lines(vbytes)!=expectedV||lines(rbytes)!=expectedR) {
                qCritical()<<"P6-M final state differs from original fictional seed";
                return 478;
            }
        }
    }
    if(p6Parent) {
        QTemporaryDir run(QDir(QDir::tempPath()).filePath(
            QStringLiteral("rental-studio-p6-restart-XXXXXX")));
        if(!run.isValid() ||
           !QFile::copy(vehicles,run.filePath("vehicles.txt")) ||
           !QFile::copy(rentals,run.filePath("rentals.txt"))) {
            qCritical()<<"P6 restart parent could not isolate verified fictional sources";
            return 437;
        }
        QFile token(run.filePath("p6.marker"));
        if(!token.open(QIODevice::WriteOnly) ||
           token.write(p6Marker)!=p6Marker.size())return 438;
        token.close();
        const QStringList stages={
            QStringLiteral("--p6-restart-child-seed"),
            QStringLiteral("--p6-restart-child-update"),
            QStringLiteral("--p6-restart-child-final")};
        for(const QString &stage: stages) {
            QProcess child;
            child.setProgram(QCoreApplication::applicationFilePath());
            child.setWorkingDirectory(run.path());
            QStringList args={stage};
            if(parser.isSet("compact"))args<<"--compact";
            child.setArguments(args);
            child.start();
            if(!child.waitForStarted(10000) ||
               !child.waitForFinished(45000) ||
               child.exitStatus()!=QProcess::NormalExit ||
               child.exitCode()!=0) {
                if(child.state()!=QProcess::NotRunning) {
                    child.kill(); child.waitForFinished(3000);
                }
                qCritical()<<"P6 separate native process failed"<<stage
                           <<child.errorString()<<child.readAllStandardError()
                           <<child.readAllStandardOutput();
                return 439;
            }
            qInfo()<<"P6 separate process passed"<<stage
                   <<child.readAllStandardOutput()<<child.readAllStandardError();
        }
        QByteArray unchangedV,unchangedR;
        if(!readFile(vehicles,&unchangedV)||unchangedV!=beforeVehicles ||
           !readFile(rentals,&unchangedR)||unchangedR!=beforeRentals) {
            qCritical()<<"P6 original SHA-protected fixtures changed";
            return 440;
        }
        qInfo()<<"P6 three real native executable launches, restart parity PASS"
               <<(parser.isSet("compact")?"1280x720":"1500x860");
        return 0; // QTemporaryDir cleans the unique temporary test fixture.
    }
    if(p6Child) {
        const QDir root(QDir::currentPath());
        const QFileInfo folder(root.absolutePath());
        const QStringList names=root.entryList(QDir::AllEntries|QDir::Hidden|
                                          QDir::NoDotAndDotDot,QDir::Name);
        QFileInfo markerFile(root.filePath("p6.marker"));
        QFileInfo vehiclesFile(root.filePath("vehicles.txt"));
        QFileInfo rentalsFile(root.filePath("rentals.txt"));
        QByteArray actualMarker,childV,childR;
        if(!folder.fileName().startsWith("rental-studio-p6-restart-") ||
           !folder.isDir() || folder.isSymLink() ||
           names!=QStringList({"p6.marker","rentals.txt","vehicles.txt"}) ||
           !markerFile.isFile() || markerFile.isSymLink() ||
           !vehiclesFile.isFile() || vehiclesFile.isSymLink() ||
           !rentalsFile.isFile() || rentalsFile.isSymLink() ||
           !readFile(markerFile.filePath(),&actualMarker) ||
           actualMarker!=p6Marker ||
           !readFile(vehiclesFile.filePath(),&childV) ||
           !readFile(rentalsFile.filePath(),&childR) ||
           childV.size()>8192 || childR.size()>8192) {
            qCritical()<<"P6 test child refused foreign/unsafe working directory";
            return 441;
        }
        // Only this one exact fictional scenario is permitted. Never use a
        // command-line data path or the P5 fixed persistent session.
        if(p6Seed && (childV!=beforeVehicles || childR!=beforeRentals))
            return 442;
        if(!p6Seed) {
            // Exact stage allowlists, not substring checks. A foreign record
            // with real contact details must never reach RentalSystem.
            const auto lines=[](QByteArray bytes) {
                QString content=QString::fromUtf8(bytes);
                content.replace(QStringLiteral("\r\n"),QStringLiteral("\n"));
                return content.split(QLatin1Char('\n'),Qt::SkipEmptyParts);
            };
            const QStringList actualV=lines(childV);
            const QStringList actualR=lines(childR);
            QStringList expectedV=lines(beforeVehicles);
            QStringList expectedR=lines(beforeRentals);
            expectedV<<"Car|C004|Demo Motors|Orion|420.00|0|4"
                     <<"Motorcycle|M003|Demo Moto|Nova|300.00|0|450";
            if(p6Update) {
                if(expectedR.size()!=2 || !expectedR.at(1).endsWith("|1|0"))
                    return 443;
                expectedR[1].chop(1);
                expectedR[1]+="1"; // Original fictional R002 now archived.
            } else {
                expectedV.removeAll("Car|C001|Toyota|Corolla|450.00|0|4");
                expectedV.removeAll("Car|C003|Hyundai|i20|400.00|0|4");
                expectedR.removeLast(); // Only R001 remains after exact delete.
            }
            if(actualV!=expectedV || actualR!=expectedR) {
                qCritical()<<"P6 synthetic allowlist mismatch"
                           <<"vehicles"<<actualV.size()<<expectedV.size()
                           <<"match"<<(actualV==expectedV)
                           <<"rentals"<<actualR.size()<<expectedR.size()
                           <<"match"<<(actualR==expectedR);
                // Only hashes and row positions, never arbitrary file content
                // from a possibly tampered test working directory.
                for(int i=0;i<actualV.size()&&i<expectedV.size();++i) {
                    if(actualV.at(i)!=expectedV.at(i)) {
                        qCritical()<<"P6 different Fleet row"<<i
                           <<"len"<<actualV.at(i).size()<<expectedV.at(i).size()
                           <<"actual-sha"<<QCryptographicHash::hash(
                              actualV.at(i).toUtf8(),QCryptographicHash::Sha256).toHex().left(12)
                           <<"expected-sha"<<QCryptographicHash::hash(
                              expectedV.at(i).toUtf8(),QCryptographicHash::Sha256).toHex().left(12);
                    }
                }
                for(int i=0;i<actualR.size()&&i<expectedR.size();++i) {
                    if(actualR.at(i)!=expectedR.at(i)) {
                        qCritical()<<"P6 different rental row"<<i
                           <<"len"<<actualR.at(i).size()<<expectedR.at(i).size()
                           <<"actual-sha"<<QCryptographicHash::hash(
                              actualR.at(i).toUtf8(),QCryptographicHash::Sha256).toHex().left(12)
                           <<"expected-sha"<<QCryptographicHash::hash(
                              expectedR.at(i).toUtf8(),QCryptographicHash::Sha256).toHex().left(12);
                    }
                }
                return 443;
            }
        }
    }
    return std::nullopt;
}
