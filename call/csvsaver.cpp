#include "csvsaver.h"

#include <QFile>
#include <QTextStream>

CSVSaver::CSVSaver() {}

bool CSVSaver::saveToFile(const QString &path, const std::vector<Call> &data)
{
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return false;

    QTextStream out(&file);
    for (const auto &call : data) {
        out << call.getDuration() << ";"
            << call.getDateTime().toString(Qt::ISODate) << ";"
            << call.getNumberA() << ";"
            << call.getNumberB() << ";"
            << (call.getCompleted() ? "true" : "false") << "\n";
    }
    file.close();
    return true;
}
