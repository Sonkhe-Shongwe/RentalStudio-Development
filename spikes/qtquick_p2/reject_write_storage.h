#ifndef RENTAL_STUDIO_REJECT_WRITE_STORAGE_H
#define RENTAL_STUDIO_REJECT_WRITE_STORAGE_H
#include <QFile>
#include "rentalsystem.h"

// Native QML negative-path test only: the real domain still validates the
// quote and performs normal rollback when its injected durable writer fails.
class P5RejectWriteStorage final : public RentalStorage {
public:
    std::optional<QByteArray> read(const QString &path) const override {
        QFile file(path);
        if(!file.open(QIODevice::ReadOnly)) return std::nullopt;
        const QByteArray bytes=file.readAll();
        if(file.error()!=QFile::NoError) return std::nullopt;
        return bytes;
    }
    bool writeAtomic(const QString &, const QByteArray &) override {
        return false;
    }
};

#endif
