#ifndef CSVSAVER_H
#define CSVSAVER_H

#include "call.h"

#include <QString>

class CSVSaver
{
    CSVSaver();
public:
    static bool saveToFile(const QString &path, const std::vector<Call> &data);
};

#endif // CSVSAVER_H
