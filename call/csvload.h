#ifndef CSVLOAD_H
#define CSVLOAD_H

#include "call.h"
class CSVLoad
{
    CSVLoad();
public:
    static std::vector<Call> load(const QString &path);
};

#endif // CSVLOAD_H
