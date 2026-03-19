#ifndef CALL_H
#define CALL_H

#include <QDateTime>

class Call
{
public:
    Call();
    unsigned long getDuration() const;
    void setDuration(unsigned long newDuration);

    QDateTime getDateTime() const;
    void setDateTime(const QDateTime &newDateTime);

    QString getNumberA() const;
    void setNumberA(const QString &newNumberA);

    QString getNumberB() const;
    void setNumberB(const QString &newNumberB);

    bool getCompleted() const;
    void setCompleted(bool newCompleted);

    bool getSelected() const;
    void setSelected(bool newSelected);

private:
    unsigned long duration; //- время вызова

    QDateTime dateTime; //- дата вызова

    QString numberA; //- номер А

    QString numberB; //- номер Б

    bool completed; //- завершён ли вызов

    bool selected = false;
};

#endif // CALL_H
