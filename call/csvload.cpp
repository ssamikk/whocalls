#include "csvload.h"

#include <QFile>
#include <QTextStream>

CSVLoad::CSVLoad() {}

std::vector<Call> CSVLoad::load(const QString &path)
{
    std::vector<Call> data;
    QFile file(path);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        while (!in.atEnd()) {
            QString line = in.readLine();
            if (line.trimmed().isEmpty()) continue;

            QStringList fields = line.split(";");
            if (fields.size() < 5) continue;

            Call call;
            call.setDuration(fields[0].toULong());
            call.setDateTime(QDateTime::fromString(fields[1], Qt::ISODate));
            call.setNumberA(fields[2]);
            call.setNumberB(fields[3]);
            call.setCompleted(fields[4].trimmed() == "1" || fields[4].toLower() == "true");
            data.push_back(std::move(call));
        }
    }
    return data;
}
